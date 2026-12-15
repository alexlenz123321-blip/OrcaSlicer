#include "LocalPluginsDialog.hpp"
#include "I18N.hpp"
#include "slic3r/plugin/PluginFsUtils.hpp"
#include <wx/button.h>
#include <wx/filedlg.h>
#include <wx/listbox.h>
#include <wx/msgdlg.h>
#include <wx/sizer.h>
#include <wx/stattext.h>
#include <wx/textctrl.h>
#include <wx/utils.h>

namespace Slic3r::GUI {
namespace {
wxString from_utf8(const std::string& text) { return wxString::FromUTF8(text.c_str()); }
boost::filesystem::path path_from_wx(const wxString& value)
{
#ifdef _WIN32
    return boost::filesystem::path(value.ToStdWstring());
#else
    return boost::filesystem::path(value.ToStdString(wxConvUTF8));
#endif
}
wxString metadata(const PluginDescriptor& entry)
{
    wxString text = _L("Name: ") + from_utf8(entry.name) + "\n" +
                    _L("Version: ") + from_utf8(entry.version) + "\n" +
                    _L("Author: ") + from_utf8(entry.author) + "\n\n" +
                    from_utf8(entry.description) + "\n\n";
    text += _L("Declared dependencies:") + "\n";
    if (entry.dependencies.empty())
        text += _L("None declared.") + "\n";
    for (const auto& requirement : entry.dependencies)
        text += "  " + from_utf8(requirement) + "\n";
    if (entry.has_error())
        text += "\n" + _L("Package error: ") + from_utf8(entry.error);
    return text;
}
}

LocalPluginsDialog::LocalPluginsDialog(wxWindow* parent)
    : wxDialog(parent, wxID_ANY, _L("Orca plugin packages (experimental)"),
               wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER),
      m_root(get_orca_plugins_dir())
{
    auto* layout = new wxBoxSizer(wxVERTICAL);
    auto* note = new wxStaticText(this, wxID_ANY,
        _L("Import local OrcaSlicer packages (.py / .whl). Packages remain disabled until the native runtime and permission checks are ported. No Python code or dependencies are executed."));
    note->Wrap(FromDIP(620));
    layout->Add(note, 0, wxEXPAND | wxALL, FromDIP(12));

    auto* panes = new wxBoxSizer(wxHORIZONTAL);
    m_list = new wxListBox(this, wxID_ANY);
    m_details = new wxTextCtrl(this, wxID_ANY, wxEmptyString, wxDefaultPosition,
                               wxDefaultSize, wxTE_MULTILINE | wxTE_READONLY);
    panes->Add(m_list, 1, wxEXPAND | wxRIGHT, FromDIP(8));
    panes->Add(m_details, 2, wxEXPAND);
    layout->Add(panes, 1, wxEXPAND | wxLEFT | wxRIGHT, FromDIP(12));

    auto* actions = new wxBoxSizer(wxHORIZONTAL);
    auto* add = new wxButton(this, wxID_ANY, _L("Import package"));
    m_remove = new wxButton(this, wxID_ANY, _L("Remove"));
    auto* open = new wxButton(this, wxID_ANY, _L("Open plugin folder"));
    auto* refresh = new wxButton(this, wxID_ANY, _L("Refresh"));
    auto* close = new wxButton(this, wxID_CLOSE, _L("Close"));
    for (auto* button : {add, m_remove, open, refresh})
        actions->Add(button, 0, wxRIGHT, FromDIP(6));
    actions->AddStretchSpacer();
    actions->Add(close, 0);
    layout->Add(actions, 0, wxEXPAND | wxALL, FromDIP(12));

    SetSizer(layout);
    SetMinSize(FromDIP(wxSize(690, 440)));
    SetSize(FromDIP(wxSize(780, 500)));
    CentreOnParent();

    m_list->Bind(wxEVT_LISTBOX, [this](wxCommandEvent&) { show_selection(); });
    add->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) { import_package(); });
    m_remove->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) { remove_package(); });
    refresh->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) { reload(); });
    open->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) {
        if (!wxLaunchDefaultApplication(wxString(m_root.wstring()), 0))
            wxMessageBox(_L("Cannot open the local plugin folder."), GetTitle(), wxOK | wxICON_ERROR, this);
    });
    close->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) { EndModal(wxID_CLOSE); });
    reload();
}

void LocalPluginsDialog::reload()
{
    std::string error;
    m_packages = local_plugin_store::list(m_root, error);
    m_list->Clear();
    for (const auto& entry : m_packages) {
        const auto label = !entry.name.empty() ? from_utf8(entry.name) : wxString(boost::filesystem::path(entry.plugin_root).filename().wstring());
        m_list->Append(label + (entry.has_error() ? _L(" (invalid)") : _L(" (inactive)")));
    }
    if (!m_packages.empty())
        m_list->SetSelection(0);
    show_selection();
    if (!error.empty())
        wxMessageBox(from_utf8(error), GetTitle(), wxOK | wxICON_ERROR, this);
}

void LocalPluginsDialog::show_selection()
{
    const int row = m_list->GetSelection();
    const bool selected = row >= 0 && static_cast<size_t>(row) < m_packages.size();
    m_remove->Enable(selected);
    m_details->ChangeValue(selected ? metadata(m_packages[static_cast<size_t>(row)]) :
                               _L("No local plugin package selected."));
}

void LocalPluginsDialog::import_package()
{
    wxFileDialog picker(this, _L("Select an Orca plugin package"), wxEmptyString, wxEmptyString,
                        _L("Orca plugin packages (*.py;*.whl)|*.py;*.whl"), wxFD_OPEN | wxFD_FILE_MUST_EXIST);
    if (picker.ShowModal() != wxID_OK)
        return;
    PluginDescriptor entry;
    std::string error;
    const auto source = path_from_wx(picker.GetPath());
    if (!local_plugin_store::inspect(source, entry, error)) {
        wxMessageBox(from_utf8(error), GetTitle(), wxOK | wxICON_ERROR, this);
        return;
    }
    if (wxMessageBox(metadata(entry) + "\n\n" + _L("Import this package in disabled state?"),
                     GetTitle(), wxYES_NO | wxNO_DEFAULT | wxICON_QUESTION, this) != wxYES)
        return;
    if (!local_plugin_store::install_disabled(m_root, source, entry, error)) {
        wxMessageBox(from_utf8(error), GetTitle(), wxOK | wxICON_ERROR, this);
        return;
    }
    reload();
}

void LocalPluginsDialog::remove_package()
{
    const int row = m_list->GetSelection();
    if (row < 0 || static_cast<size_t>(row) >= m_packages.size())
        return;
    const auto& entry = m_packages[static_cast<size_t>(row)];
    if (wxMessageBox(_L("Remove the selected local plugin package and its stored files?"), GetTitle(),
                     wxYES_NO | wxNO_DEFAULT | wxICON_WARNING, this) != wxYES)
        return;
    std::string error;
    if (!local_plugin_store::remove(m_root, boost::filesystem::path(entry.plugin_root), error))
        wxMessageBox(from_utf8(error), GetTitle(), wxOK | wxICON_ERROR, this);
    reload();
}
}

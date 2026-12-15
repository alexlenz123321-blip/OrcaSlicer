#pragma once
#include <wx/dialog.h>
#include "slic3r/plugin/LocalPluginStore.hpp"

class wxListBox;
class wxTextCtrl;
class wxButton;

namespace Slic3r::GUI {
class LocalPluginsDialog : public wxDialog {
public:
    explicit LocalPluginsDialog(wxWindow* parent);
private:
    void reload();
    void show_selection();
    void import_package();
    void remove_package();
    boost::filesystem::path m_root;
    std::vector<PluginDescriptor> m_packages;
    wxListBox* m_list = nullptr;
    wxTextCtrl* m_details = nullptr;
    wxButton* m_remove = nullptr;
};
}

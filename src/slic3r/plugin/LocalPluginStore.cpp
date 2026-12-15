#include "LocalPluginStore.hpp"
#include "PluginFsUtils.hpp"
#include "PluginPathContainment.hpp"
#include <boost/filesystem.hpp>
#include <boost/algorithm/string.hpp>
#include <mutex>
#include <cstdint>
#include <utility>
#include <stdexcept>

namespace Slic3r::local_plugin_store {
namespace fs = boost::filesystem;
namespace {
std::mutex store_mutex;
constexpr std::uintmax_t max_script_size = 16 * 1024 * 1024;
constexpr std::uintmax_t max_wheel_size = 128 * 1024 * 1024;

bool portable_id(const std::string& id)
{
    if (!is_valid_plugin_id(id) || id.size() > 160 || id.back() == '.' ||
        is_ignored_plugin_directory(fs::path(boost::to_lower_copy(id))))
        return false;
    const auto first = boost::to_upper_copy(id.substr(0, id.find('.')));
    if (first == "CON" || first == "PRN" || first == "AUX" || first == "NUL")
        return false;
    if (first.size() == 4 && (first.rfind("COM", 0) == 0 || first.rfind("LPT", 0) == 0) &&
        first[3] >= '0' && first[3] <= '9')
        return false;
    return true;
}

bool ensure_root(const fs::path& root, std::string& error)
{
    if (root.empty() || !root.is_absolute()) {
        error = "Plugin directory must be an absolute path.";
        return false;
    }
    fs::create_directories(root);
    if (!fs::is_directory(fs::symlink_status(root)) || fs::is_symlink(fs::symlink_status(root)) ||
        fs::canonical(root) != fs::canonical(root.parent_path()) / root.filename()) {
        error = "Plugin directory must be a regular directory, not a link.";
        return false;
    }
    return true;
}

struct StagingDirectory
{
    fs::path path;
    ~StagingDirectory()
    {
        if (!path.empty()) {
            boost::system::error_code ec;
            fs::remove_all(path, ec);
        }
    }
};
}

bool inspect(const fs::path& file, PluginDescriptor& descriptor, std::string& error)
{
    descriptor = {};
    error.clear();
    try {
        if (!fs::is_regular_file(fs::symlink_status(file))) {
            error = "Select a regular plugin file, not a symlink.";
            return false;
        }
        const auto extension = file.extension().string();
        if (extension != ".py" && extension != ".whl") {
            error = "Only OrcaSlicer .py and .whl packages are accepted.";
            return false;
        }
        const auto size = fs::file_size(file);
        if (!size || size > (extension == ".py" ? max_script_size : max_wheel_size)) {
            error = "Plugin package is empty or exceeds the size limit.";
            return false;
        }
        const auto key = make_local_plugin_key(file.stem().string());
        if (!portable_id(key)) {
            error = "Plugin filename is not a valid portable package identifier.";
            return false;
        }
        if (!(extension == ".whl" ? read_wheel_plugin_metadata(file, descriptor, error) :
                                   read_python_plugin_metadata(file, descriptor, error)))
            return false;
        // Match upstream's local-install policy: .py packages need the identity
        // metadata that an actual plugin can later register under.
        if (descriptor.name.empty() || descriptor.version.empty()) {
            error = "Plugin metadata must specify a name and a version.";
            return false;
        }
        descriptor.plugin_key = key;
        descriptor.entry_path = file.string();
        descriptor.set_metadata_valid(true);
        descriptor.enabled = false;
        return true;
    } catch (const std::exception& ex) {
        error = ex.what();
        return false;
    }
}

bool install_disabled(const fs::path& root, const fs::path& file, PluginDescriptor& descriptor, std::string& error)
{
    std::lock_guard<std::mutex> lock(store_mutex);
    StagingDirectory staging;
    try {
        if (!ensure_root(root, error) || !inspect(file, descriptor, error))
            return false;
        const fs::path destination = root / descriptor.plugin_key;
        boost::system::error_code ec;
        const auto status = fs::symlink_status(destination, ec);
        if ((ec && ec != boost::system::errc::no_such_file_or_directory) || fs::exists(status) || fs::is_symlink(status)) {
            error = "A package with this identifier is already present. Existing files are not overwritten.";
            return false;
        }
        const auto stage = root / fs::unique_path(".stage-%%%%-%%%%-%%%%-%%%%");
        if (!fs::create_directory(stage)) {
            error = "Could not create private staging directory.";
            return false;
        }
        staging.path = stage;
        const fs::path staged_file = staging.path / file.filename();
        fs::copy_file(file, staged_file);
        PluginDescriptor staged_descriptor;
        if (!inspect(staged_file, staged_descriptor, error))
            return false;
        if (staged_descriptor.plugin_key != descriptor.plugin_key) {
            error = "Package identifier changed during import.";
            return false;
        }
        PluginInstallState state;
        seed_install_metadata(state, staged_descriptor);
        state.enabled = false;  // hard gate: native runtime is not yet ported.
        {
            std::lock_guard<std::mutex> state_lock(install_state_mutex());
            if (!write_install_state(staging.path, state)) {
                error = "Could not write disabled install state.";
                return false;
            }
        }
        // Refuse existing destination again, including dangling links.
        ec.clear();
        const auto final_status = fs::symlink_status(destination, ec);
        if ((ec && ec != boost::system::errc::no_such_file_or_directory) || fs::exists(final_status) || fs::is_symlink(final_status)) {
            error = "An existing package appeared during import.";
            return false;
        }
        fs::rename(staging.path, destination);
        staging.path.clear();
        descriptor = std::move(staged_descriptor);
        descriptor.plugin_root = destination.string();
        descriptor.entry_path = (destination / file.filename()).string();
        descriptor.install_state_valid = true;
        descriptor.enabled = false;
        return true;
    } catch (const std::exception& ex) {
        error = ex.what();
        return false;
    }
}

bool remove(const fs::path& root, const fs::path& folder, std::string& error)
{
    std::lock_guard<std::mutex> lock(store_mutex);
    error.clear();
    try {
        if (!ensure_root(root, error))
            return false;
        // Only a named direct child, never the root, a special directory, or an alias.
        if (!portable_id(folder.filename().string()) ||
            fs::canonical(folder.parent_path()) != fs::canonical(root) ||
            !fs::is_directory(fs::symlink_status(folder)) ||
            fs::canonical(folder) != fs::canonical(root) / folder.filename()) {
            error = "Refusing to remove a folder outside the local plugin directory.";
            return false;
        }
        // Move out of the visible catalog before deletion. A failure leaves a
        // quarantined directory, not a half-deleted install that might later load.
        const auto quarantine = root / fs::unique_path(".removed-%%%%-%%%%-%%%%-%%%%");
        fs::rename(folder, quarantine);
        if (!delete_plugin_root(quarantine, folder.filename().string(), error)) {
            error += " Remaining files are in " + quarantine.string();
            return false;
        }
        return true;
    } catch (const std::exception& ex) {
        error = ex.what();
        return false;
    }
}

std::vector<PluginDescriptor> list(const fs::path& root, std::string& error)
{
    std::lock_guard<std::mutex> lock(store_mutex);
    error.clear();
    std::vector<PluginDescriptor> result;
    try {
        if (!ensure_root(root, error))
            return result;
        // Do not invoke the generic discovery routine on symlinked directories.
        for (fs::directory_iterator it(root), end; it != end; ++it) {
            const auto directory = it->path();
            if (!fs::is_directory(fs::symlink_status(directory)) ||
                !portable_id(directory.filename().string()) ||
                !is_inside_allowed_root(directory, root) ||
                fs::canonical(directory) != fs::canonical(root) / directory.filename())
                continue;
            PluginDescriptor entry;
            std::string entry_error;
            const fs::path file = find_installed_plugin_entry(directory, entry_error);
            if (file.empty() || !inspect(file, entry, entry_error))
                entry.set_error(entry_error);
            entry.plugin_root = directory.string();
            entry.enabled = false; // displayed as inactive even for migrated packages
            result.push_back(std::move(entry));
        }
    } catch (const std::exception& ex) {
        error = ex.what();
    }
    return result;
}
}

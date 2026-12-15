#pragma once

#include "PluginDescriptor.hpp"
#include <boost/filesystem/path.hpp>
#include <string>
#include <vector>

namespace Slic3r::local_plugin_store {
// Phase one of the Orca 2.5.4 backport: package management only. Never imports,
// executes, enables, extracts, or installs dependencies of any plugin.
bool inspect(const boost::filesystem::path& file, PluginDescriptor& descriptor, std::string& error);
bool install_disabled(const boost::filesystem::path& root, const boost::filesystem::path& file,
                      PluginDescriptor& descriptor, std::string& error);
bool remove(const boost::filesystem::path& root, const boost::filesystem::path& folder, std::string& error);
std::vector<PluginDescriptor> list(const boost::filesystem::path& root, std::string& error);
}

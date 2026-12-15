#include <catch2/catch_test_macros.hpp>
#include "slic3r/plugin/LocalPluginStore.hpp"
#include "slic3r/plugin/PluginFsUtils.hpp"
#include <boost/filesystem.hpp>
#include <boost/nowide/fstream.hpp>

namespace fs = boost::filesystem;
using namespace Slic3r;
namespace {
struct TempDirectory {
    fs::path path = fs::temp_directory_path() / fs::unique_path("orca-local-plugin-%%%%-%%%%-%%%%");
    TempDirectory() { fs::create_directory(path); }
    ~TempDirectory() { boost::system::error_code ec; fs::remove_all(path, ec); }
};
void write(const fs::path& path, const char* content)
{
    boost::nowide::ofstream out(path.string());
    out << content;
    REQUIRE(out.good());
}
}
TEST_CASE("Local plugin import stays disabled, never executes and preserves existing packages", "[local_plugin]")
{
    TempDirectory temp;
    const auto source = temp.path / "example.py";
    const auto root = temp.path / "orca_plugins";
    write(source, R"(# /// script
# dependencies = ["example>=1"]
# [tool.orcaslicer.plugin]
# name = "Example"
# version = "1.0"
# author = "Test"
# description = "Test package"
# ///
raise RuntimeError("must never execute")
)");
    PluginDescriptor entry;
    std::string error;
    REQUIRE(local_plugin_store::inspect(source, entry, error));
    REQUIRE(entry.name == "Example");
    REQUIRE(local_plugin_store::install_disabled(root, source, entry, error));
    REQUIRE_FALSE(entry.enabled);
    const auto folder = fs::path(entry.plugin_root);
    PluginInstallState state;
    REQUIRE(read_install_state(folder, state));
    REQUIRE_FALSE(state.enabled);
    REQUIRE_FALSE(state.permissions.full_access);
    REQUIRE(state.permissions.fs_read.empty());
    REQUIRE(state.capabilities.empty());
    REQUIRE_FALSE(local_plugin_store::install_disabled(root, source, entry, error));
    REQUIRE(local_plugin_store::list(root, error).size() == 1);
    REQUIRE_FALSE(local_plugin_store::remove(root, temp.path, error));
    REQUIRE(local_plugin_store::remove(root, folder, error));
    REQUIRE_FALSE(fs::exists(folder));
}

TEST_CASE("Local plugin package rejects missing identity metadata", "[local_plugin]")
{
    TempDirectory temp;
    const auto source = temp.path / "invalid.py";
    write(source, "print('not a plugin')\n");
    PluginDescriptor entry;
    std::string error;
    REQUIRE_FALSE(local_plugin_store::inspect(source, entry, error));
}

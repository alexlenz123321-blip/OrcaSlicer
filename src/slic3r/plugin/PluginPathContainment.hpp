#pragma once
#include <boost/filesystem/path.hpp>

namespace Slic3r {
// Extracted from OrcaSlicer's PluginAuditManager path checking. Used by the
// package store independently from the not-yet-ported Python audit hook.
bool is_inside_allowed_root(const boost::filesystem::path& candidate,
                            const boost::filesystem::path& allowed_root);
}

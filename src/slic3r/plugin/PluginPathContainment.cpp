#include "PluginPathContainment.hpp"
#include <boost/filesystem/operations.hpp>
#include <boost/filesystem/file_status.hpp>
#include <boost/algorithm/string/predicate.hpp>

namespace Slic3r {
namespace {
boost::filesystem::path canonical_for_comparison(const boost::filesystem::path& path)
{
    namespace fs = boost::filesystem;

    boost::system::error_code ec;
    fs::path canon = fs::weakly_canonical(path, ec);
    if (ec) {
        // Fall back to lexically_normal + absolute
        canon = fs::absolute(path, ec).lexically_normal();
        if (ec)
            canon = path;
    }
    return canon;
}

// True when the final component of `path` is a symlink whose target does not exist.
//
// weakly_canonical() leaves such a link in its lexical tail: it stats the prefix and stops at the
// first non-existing component, and exists() follows the link and reports false for a dangling
// one. A target such as <tree>/link would therefore compare as if it lived inside the tree even
// though a write through it lands at the link's target, which the grant does not describe.
//
// A link whose target exists is not dangling: symlink_status() reports the link itself (it does
// not follow it) while exists() follows it and succeeds. The canonical form of such a candidate is
// already resolved to the target, so this check does not fire for it. An intermediate dangling
// component is not reported here and needs no special case: the open cannot follow it either, so
// nothing is created.
bool ends_in_dangling_symlink(const boost::filesystem::path& path)
{
    namespace fs = boost::filesystem;

    boost::system::error_code ec;
    const fs::file_status status = fs::symlink_status(path, ec);
    // symlink_status does not follow the link, so a missing target still reports symlink; a path
    // that does not exist at all reports an error instead.
    if (ec || !fs::is_symlink(status))
        return false;

    // exists() follows the link: false means the target is missing.
    return !fs::exists(path, ec);
}

bool same_path_component(const boost::filesystem::path& lhs, const boost::filesystem::path& rhs)
{
#ifdef _WIN32
    return boost::algorithm::iequals(lhs.native(), rhs.native());
#else
    return lhs == rhs;
#endif
}

// Component-wise containment: the whole of canonical_root must be a prefix of
// canonical_candidate, and the remaining components must not traverse upward. Both arguments are
// expected to come from canonical_for_comparison(). On a match, suffix receives the candidate's
// components below the root (empty when the two paths are equal).
bool suffix_inside_root(const boost::filesystem::path& canonical_candidate,
                        const boost::filesystem::path& canonical_root,
                        boost::filesystem::path&       suffix)
{
    suffix.clear();

    auto cand_it  = canonical_candidate.begin();
    auto cand_end = canonical_candidate.end();
    auto root_it  = canonical_root.begin();
    auto root_end = canonical_root.end();

    // Consume matching components
    while (root_it != root_end && cand_it != cand_end && same_path_component(*root_it, *cand_it)) {
        ++root_it;
        ++cand_it;
    }

    // If we didn't consume the entire root, candidate is not inside it.
    if (root_it != root_end)
        return false;

    // The remaining path components must not traverse upward.
    for (auto it = cand_it; it != cand_end; ++it) {
        if (*it == "..")
            return false;
    }

    for (; cand_it != cand_end; ++cand_it)
        suffix /= *cand_it;
    return true;
}

} // namespace

bool is_inside_allowed_root(const boost::filesystem::path& candidate, const boost::filesystem::path& allowed_root)
{
    const boost::filesystem::path canonical_candidate = canonical_for_comparison(candidate);

    // Fail closed on a dangling final symlink instead of comparing the path it is spelled as: the
    // grant describes the link, not the destination a write through it would create. The test is
    // applied to the canonical form, which leaves a dangling link unresolved as its final
    // component, so a trailing separator does not hide it either.
    if (ends_in_dangling_symlink(canonical_candidate))
        return false;

    boost::filesystem::path suffix;
    return suffix_inside_root(canonical_candidate, canonical_for_comparison(allowed_root), suffix);
}

} // namespace Slic3r

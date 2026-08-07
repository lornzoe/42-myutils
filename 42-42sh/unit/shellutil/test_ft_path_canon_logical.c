/* SUBJECT: ft_path_canon_logical */
/* LIBFT_42SH.md §4.4 — resolve "." and ".." TEXTUALLY, without touching the
 * filesystem, per POSIX §2.5.3 PWD handling and `cd -L`.
 *
 * realpath() is the obvious candidate and the wrong one: it resolves
 * symlinks, which is `cd -P`. If /a/b is a symlink to /x, then
 * `cd /a/b && cd ..` lands in /a under -L and in / under -P. That difference
 * IS the feature B5 asks for, and no libc call does the lexical half.
 *
 * Contract these tests assume, stated so it's a decision and not a guess:
 *   - the result never has a trailing slash, except for "/" itself
 *   - runs of slashes collapse to one
 *   - "." components are dropped
 *   - ".." cancels the preceding component, EXCEPT at the root ("/.." is "/",
 *     per POSIX, since the root is its own parent) and except when the path
 *     is relative and there is no preceding component to cancel, in which
 *     case the ".." is kept
 *   - the result is malloc'd */

#include "ft_test.h"
#include "api/shellutil_api.h"

static void	check(const char *in, const char *want)
{
	char	*got;

	got = ft_path_canon_logical(in);
	if (got == NULL)
	{
		FT_TEST_FAILF("ft_path_canon_logical(\"%s\") returned NULL", in);
		return ;
	}
	if (strcmp(got, want) != 0)
		FT_TEST_FAILF("ft_path_canon_logical(\"%s\"): want \"%s\", got \"%s\"",
			in, want, got);
	free(got);
}

TEST(an_already_canonical_path_is_unchanged)
{
	check("/", "/");
	check("/usr", "/usr");
	check("/usr/local/bin", "/usr/local/bin");
}

TEST(dot_components_are_dropped)
{
	check("/usr/./bin", "/usr/bin");
	check("/./usr", "/usr");
	check("/usr/bin/.", "/usr/bin");
	check("/././.", "/");
}

TEST(dotdot_cancels_the_previous_component)
{
	check("/usr/local/../bin", "/usr/bin");
	check("/usr/bin/..", "/usr");
	check("/a/b/c/../../d", "/a/d");
}

/* The rule that makes this lexical rather than filesystem-based: ".." is
 * applied to the *textual* previous component, so a symlinked path walks
 * back to where the user thinks they came from. */
TEST(dotdot_after_a_symlink_shaped_path_stays_lexical)
{
	check("/a/link/..", "/a");
	check("/home/user/projects/../projects/42sh", "/home/user/projects/42sh");
}

/* POSIX: the root directory is its own parent. */
TEST(dotdot_at_the_root_stays_at_the_root)
{
	check("/..", "/");
	check("/../..", "/");
	check("/../usr", "/usr");
	check("/a/../..", "/");
}

TEST(repeated_slashes_collapse)
{
	check("/usr//bin", "/usr/bin");
	check("/usr///local////bin", "/usr/local/bin");
	check("/a//./b//../c", "/a/c");
}

TEST(trailing_slashes_are_removed)
{
	check("/usr/bin/", "/usr/bin");
	check("/usr/bin///", "/usr/bin");
	check("/usr/bin/../", "/usr");
}

TEST(a_path_that_collapses_to_the_root_is_the_root)
{
	check("/a/..", "/");
	check("/a/b/../..", "/");
	check("/a/./b/../../", "/");
}

TEST(relative_paths_stay_relative)
{
	check("a/b", "a/b");
	check("a/./b", "a/b");
	check("a/b/../c", "a/c");
	check("./a", "a");
}

/* A leading ".." in a relative path has nothing to cancel, so it survives —
 * dropping it would turn "../sibling" into "sibling". */
TEST(leading_dotdot_in_a_relative_path_is_preserved)
{
	check("../a", "../a");
	check("../../a", "../../a");
	check("../a/../b", "../b");
	check("a/../../b", "../b");
}

TEST(a_component_that_merely_starts_with_dots_is_ordinary)
{
	check("/a/...", "/a/...");
	check("/a/..b/c", "/a/..b/c");
	check("/a/.hidden", "/a/.hidden");
}

TEST(the_result_is_a_fresh_allocation)
{
	char	*got;

	got = ft_path_canon_logical("/tmp");
	ASSERT_NOT_NULL(got);
	got[1] = 'T';
	ASSERT_STR("/Tmp", got);
	free(got);
}

int	main(void)
{
	RUN(an_already_canonical_path_is_unchanged);
	RUN(dot_components_are_dropped);
	RUN(dotdot_cancels_the_previous_component);
	RUN(dotdot_after_a_symlink_shaped_path_stays_lexical);
	RUN(dotdot_at_the_root_stays_at_the_root);
	RUN(repeated_slashes_collapse);
	RUN(trailing_slashes_are_removed);
	RUN(a_path_that_collapses_to_the_root_is_the_root);
	RUN(relative_paths_stay_relative);
	RUN(leading_dotdot_in_a_relative_path_is_preserved);
	RUN(a_component_that_merely_starts_with_dots_is_ordinary);
	RUN(the_result_is_a_fresh_allocation);
	return (ft_test_summary());
}

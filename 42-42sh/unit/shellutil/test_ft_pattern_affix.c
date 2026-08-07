/* SUBJECT: ft_pattern_match_prefix ft_pattern_match_suffix */
/* LIBFT_42SH.md §4.1 — the length-reporting variants behind B4's
 * ${p#pat} ${p##pat} ${p%pat} ${p%%pat}. fnmatch has no "how many characters
 * matched" mode at all, which is why these have to be hand-written even if
 * you were willing to use libc for plain matching.
 *
 * Contract under test:
 *   prefix(pat, s, longest) -> bytes matched from the FRONT of s
 *   suffix(pat, s, longest) -> bytes matched at the END of s (i.e. how many
 *                              to strip)
 *   longest = 0 -> the # / % form; longest = 1 -> the ## / %% form
 *   0 means "matched nothing", which is also the correct no-op for these
 *   operators, so no separate error value is needed.
 *
 * Every expectation below was cross-checked against dash's own ${} output. */

#include "ft_test.h"
#include "api/shellutil_api.h"

#define SHORTEST 0
#define LONGEST  1

/* The canonical example: stripping a path down to its basename/dirname. */
TEST(prefix_on_a_path)
{
	const char	*p = "/usr/local/bin/gcc";

	/* the # form strips "/" and leaves "usr/local/bin/gcc" */
	ASSERT_SIZE(1, ft_pattern_match_prefix("*/", p, SHORTEST));
	/* the ## form strips "/usr/local/bin/" and leaves "gcc" */
	ASSERT_SIZE(15, ft_pattern_match_prefix("*/", p, LONGEST));
}

TEST(suffix_on_a_path)
{
	const char	*p = "/usr/local/bin/gcc";

	/* the % form strips "/gcc" and leaves "/usr/local/bin" */
	ASSERT_SIZE(4, ft_pattern_match_suffix("/*", p, SHORTEST));
	/* the %% form strips the whole string */
	ASSERT_SIZE(18, ft_pattern_match_suffix("/*", p, LONGEST));
}

TEST(prefix_and_suffix_on_a_dotted_name)
{
	const char	*q = "a.b.c";

	ASSERT_SIZE(2, ft_pattern_match_prefix("*.", q, SHORTEST));
	ASSERT_SIZE(4, ft_pattern_match_prefix("*.", q, LONGEST));
	ASSERT_SIZE(2, ft_pattern_match_suffix(".*", q, SHORTEST));
	ASSERT_SIZE(4, ft_pattern_match_suffix(".*", q, LONGEST));
}

TEST(a_literal_pattern_matches_a_fixed_length)
{
	ASSERT_SIZE(3, ft_pattern_match_prefix("foo", "foobar", SHORTEST));
	ASSERT_SIZE(3, ft_pattern_match_prefix("foo", "foobar", LONGEST));
	ASSERT_SIZE(3, ft_pattern_match_suffix("bar", "foobar", SHORTEST));
	ASSERT_SIZE(3, ft_pattern_match_suffix("bar", "foobar", LONGEST));
}

TEST(a_non_matching_pattern_strips_nothing)
{
	ASSERT_SIZE(0, ft_pattern_match_prefix("xyz", "foobar", SHORTEST));
	ASSERT_SIZE(0, ft_pattern_match_prefix("xyz", "foobar", LONGEST));
	ASSERT_SIZE(0, ft_pattern_match_suffix("xyz", "foobar", SHORTEST));
	ASSERT_SIZE(0, ft_pattern_match_suffix("xyz", "foobar", LONGEST));
}

/* A pattern must match at the anchored end, not anywhere: `${p#bar}` on
 * "foobar" strips nothing even though "bar" appears in the string. */
TEST(matching_is_anchored)
{
	ASSERT_SIZE(0, ft_pattern_match_prefix("bar", "foobar", SHORTEST));
	ASSERT_SIZE(0, ft_pattern_match_suffix("foo", "foobar", SHORTEST));
}

/* With r=abc, the # form of a bare star leaves "abc" and the ## form leaves
 * "" — the star matches the empty prefix in one and the whole string in the
 * other. Same story mirrored for % and %%. */
TEST(a_bare_star_spans_the_two_forms)
{
	ASSERT_SIZE(0, ft_pattern_match_prefix("*", "abc", SHORTEST));
	ASSERT_SIZE(3, ft_pattern_match_prefix("*", "abc", LONGEST));
	ASSERT_SIZE(0, ft_pattern_match_suffix("*", "abc", SHORTEST));
	ASSERT_SIZE(3, ft_pattern_match_suffix("*", "abc", LONGEST));
}

TEST(an_empty_pattern_strips_nothing)
{
	ASSERT_SIZE(0, ft_pattern_match_prefix("", "abc", SHORTEST));
	ASSERT_SIZE(0, ft_pattern_match_prefix("", "abc", LONGEST));
	ASSERT_SIZE(0, ft_pattern_match_suffix("", "abc", SHORTEST));
	ASSERT_SIZE(0, ft_pattern_match_suffix("", "abc", LONGEST));
}

TEST(an_empty_subject_matches_only_an_empty_capable_pattern)
{
	ASSERT_SIZE(0, ft_pattern_match_prefix("*", "", SHORTEST));
	ASSERT_SIZE(0, ft_pattern_match_prefix("*", "", LONGEST));
	ASSERT_SIZE(0, ft_pattern_match_prefix("a", "", SHORTEST));
	ASSERT_SIZE(0, ft_pattern_match_suffix("a", "", LONGEST));
}

TEST(question_marks_consume_exactly_their_count)
{
	ASSERT_SIZE(1, ft_pattern_match_prefix("?", "abcd", SHORTEST));
	ASSERT_SIZE(1, ft_pattern_match_prefix("?", "abcd", LONGEST));
	ASSERT_SIZE(3, ft_pattern_match_prefix("???", "abcd", SHORTEST));
	ASSERT_SIZE(1, ft_pattern_match_suffix("?", "abcd", SHORTEST));
	ASSERT_SIZE(2, ft_pattern_match_suffix("??", "abcd", LONGEST));
	ASSERT_SIZE(0, ft_pattern_match_prefix("?????", "abcd", SHORTEST));
}

TEST(bracket_expressions_work_in_both_directions)
{
	ASSERT_SIZE(1, ft_pattern_match_prefix("[abc]", "cxyz", SHORTEST));
	ASSERT_SIZE(0, ft_pattern_match_prefix("[abc]", "xyz", SHORTEST));
	ASSERT_SIZE(1, ft_pattern_match_suffix("[0-9]", "file7", SHORTEST));
	ASSERT_SIZE(0, ft_pattern_match_suffix("[0-9]", "filex", SHORTEST));
}

/* Whole-string match: ${p#abc} on "abc" gives "". */
TEST(a_pattern_matching_the_whole_string_reports_its_full_length)
{
	ASSERT_SIZE(3, ft_pattern_match_prefix("abc", "abc", SHORTEST));
	ASSERT_SIZE(3, ft_pattern_match_suffix("abc", "abc", SHORTEST));
	ASSERT_SIZE(3, ft_pattern_match_prefix("a*c", "abc", LONGEST));
	ASSERT_SIZE(3, ft_pattern_match_suffix("a*c", "abc", LONGEST));
}

/* Repeated separators are where shortest-vs-longest actually differs, and
 * where an implementation that only ever does one of the two gets caught. */
TEST(shortest_and_longest_differ_on_repeated_separators)
{
	const char	*s = "aXbXcXd";

	ASSERT_SIZE(2, ft_pattern_match_prefix("*X", s, SHORTEST));
	ASSERT_SIZE(6, ft_pattern_match_prefix("*X", s, LONGEST));
	ASSERT_SIZE(2, ft_pattern_match_suffix("X*", s, SHORTEST));
	ASSERT_SIZE(6, ft_pattern_match_suffix("X*", s, LONGEST));
}

/* The idiom every Makefile-ish script uses: swapping a file extension. */
TEST(extension_stripping_idiom)
{
	ASSERT_SIZE(2, ft_pattern_match_suffix(".c", "main.c", SHORTEST));
	ASSERT_SIZE(2, ft_pattern_match_suffix(".*", "main.c", SHORTEST));
	ASSERT_SIZE(2, ft_pattern_match_suffix(".*", "main.c", LONGEST));
	ASSERT_SIZE(6, ft_pattern_match_suffix(".*", "a.b.c.d", LONGEST));
	ASSERT_SIZE(2, ft_pattern_match_suffix(".*", "a.b.c.d", SHORTEST));
}

int	main(void)
{
	RUN(prefix_on_a_path);
	RUN(suffix_on_a_path);
	RUN(prefix_and_suffix_on_a_dotted_name);
	RUN(a_literal_pattern_matches_a_fixed_length);
	RUN(a_non_matching_pattern_strips_nothing);
	RUN(matching_is_anchored);
	RUN(a_bare_star_spans_the_two_forms);
	RUN(an_empty_pattern_strips_nothing);
	RUN(an_empty_subject_matches_only_an_empty_capable_pattern);
	RUN(question_marks_consume_exactly_their_count);
	RUN(bracket_expressions_work_in_both_directions);
	RUN(a_pattern_matching_the_whole_string_reports_its_full_length);
	RUN(shortest_and_longest_differ_on_repeated_separators);
	RUN(extension_stripping_idiom);
	return (ft_test_summary());
}

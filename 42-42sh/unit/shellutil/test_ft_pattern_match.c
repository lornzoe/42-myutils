/* SUBJECT: ft_pattern_match */
/* LIBFT_42SH.md §4.1 / 42SH_TODO A4 + F5 — POSIX §2.14 Pattern Matching
 * Notation. The single highest-leverage function in the plan: A4 globbing,
 * F5 `case`, and B4's ${p#pat}/${p%pat} modifiers all run through it.
 *
 * The rules being tested, from POSIX §2.13.1:
 *   *          matches any string, including the empty string
 *   ?          matches any single character
 *   [...]      bracket expression: set, ranges, [!...]/[^...] negation,
 *              character classes [[:alpha:]]
 *   backslash  quotes the next character, removing any special meaning
 *
 * Deliberately NOT tested here (they belong to the glob *caller*, not the
 * matcher, per POSIX §2.13.3): the rules that a leading '.' is not matched
 * by a leading '*' or '?', and that '/' is not matched by a wildcard. Those
 * are enforced when walking directories, and A4_globbing.t covers them at
 * the shell level. If you chose to fold them into the matcher instead, this
 * file will tell you loudly. */

#include "ft_test.h"
#include "api/shellutil_api.h"

/* These deliberately do not return on failure: each test is a small table of
 * related cases and seeing all the failures at once is far more useful than
 * seeing the first one. */
#define MATCH(p, s) do {                                                      \
		ft_test_assertions++;                                                 \
		if (ft_pattern_match((p), (s)) == 0)                                  \
			FT_TEST_FAILF("expected \"%s\" to match \"%s\"", (p), (s));       \
	} while (0)

#define NOMATCH(p, s) do {                                                    \
		ft_test_assertions++;                                                 \
		if (ft_pattern_match((p), (s)) != 0)                                  \
			FT_TEST_FAILF("expected \"%s\" NOT to match \"%s\"", (p), (s));   \
	} while (0)

TEST(literal_patterns_compare_exactly)
{
	MATCH("abc", "abc");
	NOMATCH("abc", "abcd");
	NOMATCH("abc", "ab");
	NOMATCH("abc", "");
	MATCH("", "");
	NOMATCH("", "a");
}

TEST(star_matches_any_string_including_empty)
{
	MATCH("*", "");
	MATCH("*", "anything at all");
	MATCH("a*", "a");
	MATCH("a*", "abc");
	MATCH("*c", "c");
	MATCH("*c", "abc");
	MATCH("a*c", "ac");
	MATCH("a*c", "abc");
	MATCH("a*c", "abbbbbc");
	NOMATCH("a*c", "ab");
	NOMATCH("a*c", "bc");
}

TEST(several_stars_backtrack_correctly)
{
	MATCH("*a*b*", "xxaxxbxx");
	MATCH("*a*b*", "ab");
	NOMATCH("*a*b*", "ba");
	MATCH("**", "abc");
	MATCH("*.*", "file.txt");
	NOMATCH("*.c", "file.txt");
	MATCH("*.c", "main.c");
	MATCH("*.c", ".c");
}

/* The naive greedy matcher fails this one: the first * must give bytes back
 * so the trailing literal can line up. */
TEST(star_backtracking_on_a_repeated_tail)
{
	MATCH("*abc", "abcabc");
	MATCH("*abc", "xxabcxxabc");
	NOMATCH("*abc", "abcx");
	MATCH("a*a*a", "aaaa");
	MATCH("*a*a*a*a*", "aaaa");
}

TEST(question_matches_exactly_one_character)
{
	MATCH("?", "a");
	NOMATCH("?", "");
	NOMATCH("?", "ab");
	MATCH("a?c", "abc");
	NOMATCH("a?c", "ac");
	NOMATCH("a?c", "abbc");
	MATCH("???", "xyz");
	MATCH("file.???", "file.txt");
}

TEST(bracket_expressions_match_a_set)
{
	MATCH("[abc]", "a");
	MATCH("[abc]", "b");
	MATCH("[abc]", "c");
	NOMATCH("[abc]", "d");
	NOMATCH("[abc]", "ab");
	MATCH("file[123].txt", "file2.txt");
	NOMATCH("file[123].txt", "file4.txt");
}

TEST(bracket_ranges_work)
{
	MATCH("[a-z]", "m");
	NOMATCH("[a-z]", "M");
	MATCH("[A-Z]", "M");
	MATCH("[0-9]", "5");
	NOMATCH("[0-9]", "x");
	MATCH("[a-cx-z]", "b");
	MATCH("[a-cx-z]", "y");
	NOMATCH("[a-cx-z]", "m");
}

TEST(bracket_negation_works_with_both_spellings)
{
	MATCH("[!abc]", "d");
	NOMATCH("[!abc]", "a");
	MATCH("[^abc]", "d");
	NOMATCH("[^abc]", "a");
	MATCH("[!a-z]", "A");
	NOMATCH("[!a-z]", "q");
	NOMATCH("[!abc]", "");
}

/* POSIX §2.13.1: a ']' immediately after the '[' or after the '!' is a
 * literal ']', not the terminator. A '-' first or last is a literal '-'. */
TEST(bracket_special_position_rules)
{
	MATCH("[]]", "]");
	MATCH("[!]]", "a");
	NOMATCH("[!]]", "]");
	MATCH("[-a]", "-");
	MATCH("[-a]", "a");
	MATCH("[a-]", "-");
	MATCH("[a-]", "a");
}

TEST(character_classes_work)
{
	MATCH("[[:alpha:]]", "x");
	NOMATCH("[[:alpha:]]", "1");
	MATCH("[[:digit:]]", "7");
	NOMATCH("[[:digit:]]", "x");
	MATCH("[[:space:]]", " ");
	MATCH("[[:upper:]]", "Q");
	NOMATCH("[[:upper:]]", "q");
	MATCH("[[:alnum:]_]", "_");
	MATCH("[[:alnum:]_]", "9");
	NOMATCH("[[:alnum:]_]", "-");
}

/* An unterminated '[' is a literal '[' per POSIX — `ls [` must not be a
 * syntax error, and `case x in [) ...` is a real thing people type. */
TEST(an_unterminated_bracket_is_a_literal_bracket)
{
	MATCH("[abc", "[abc");
	MATCH("a[", "a[");
	NOMATCH("[abc", "a");
}

TEST(an_empty_bracket_pair_is_literal)
{
	MATCH("[]", "[]");
}

TEST(backslash_removes_the_special_meaning_of_the_next_character)
{
	MATCH("\\*", "*");
	NOMATCH("\\*", "abc");
	MATCH("\\?", "?");
	NOMATCH("\\?", "a");
	MATCH("\\[abc\\]", "[abc]");
	MATCH("a\\*b", "a*b");
	NOMATCH("a\\*b", "axb");
	MATCH("\\\\", "\\");
}

TEST(backslash_before_an_ordinary_character_is_that_character)
{
	MATCH("\\a", "a");
	MATCH("a\\bc", "abc");
}

TEST(backslash_inside_a_bracket_expression_escapes)
{
	MATCH("[\\]]", "]");
	MATCH("[a\\-c]", "-");
	NOMATCH("[a\\-c]", "b");
}

TEST(combinations_of_every_metacharacter)
{
	MATCH("*.[ch]", "main.c");
	MATCH("*.[ch]", "libft.h");
	NOMATCH("*.[ch]", "main.o");
	MATCH("test_?*.c", "test_a.c");
	MATCH("[a-z]*[0-9]", "abc123");
	NOMATCH("[a-z]*[0-9]", "123abc");
	MATCH("[[:upper:]][[:lower:]]*", "Hello");
	NOMATCH("[[:upper:]][[:lower:]]*", "hello");
}

/* Realistic case-statement patterns, since F5 reuses this matcher directly. */
TEST(case_statement_shaped_patterns)
{
	MATCH("y", "y");
	MATCH("[Yy]", "Y");
	MATCH("[Yy][Ee][Ss]", "yEs");
	MATCH("-*", "--verbose");
	NOMATCH("-*", "file");
	MATCH("/*", "/etc/passwd");
	NOMATCH("/*", "etc/passwd");
}

/* Pathological input for a backtracking matcher. If this hangs, the
 * implementation is exponential and the runner's timeout will catch it —
 * which is a real risk: `case $x in *a*a*a*a*a*a*b)` is legal shell. */
TEST(pathological_star_pattern_completes_quickly)
{
	NOMATCH("*a*a*a*a*a*a*a*a*b", "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	MATCH("*a*a*a*a*a*a*a*a*b", "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaab");
}

TEST(long_inputs_are_handled)
{
	char	big[4097];

	memset(big, 'x', 4096);
	big[4096] = '\0';
	MATCH("*", big);
	MATCH("x*x", big);
	NOMATCH("*y*", big);
}

int	main(void)
{
	RUN(literal_patterns_compare_exactly);
	RUN(star_matches_any_string_including_empty);
	RUN(several_stars_backtrack_correctly);
	RUN(star_backtracking_on_a_repeated_tail);
	RUN(question_matches_exactly_one_character);
	RUN(bracket_expressions_match_a_set);
	RUN(bracket_ranges_work);
	RUN(bracket_negation_works_with_both_spellings);
	RUN(bracket_special_position_rules);
	RUN(character_classes_work);
	RUN(an_unterminated_bracket_is_a_literal_bracket);
	RUN(an_empty_bracket_pair_is_literal);
	RUN(backslash_removes_the_special_meaning_of_the_next_character);
	RUN(backslash_before_an_ordinary_character_is_that_character);
	RUN(backslash_inside_a_bracket_expression_escapes);
	RUN(combinations_of_every_metacharacter);
	RUN(case_statement_shaped_patterns);
	RUN(pathological_star_pattern_completes_quickly);
	RUN(long_inputs_are_handled);
	return (ft_test_summary());
}

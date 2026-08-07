/* SUBJECT: ft_strchr_unquoted */
/* LIBFT_42SH.md §4.2 — strchr that skips quoted spans and backslash-escaped
 * characters. Every "is there a | / ; / = here" question the tokenizer asks
 * is really this question; plain strchr is quote-blind by construction and
 * `echo "a;b"` splitting on the ';' is the single most common way a
 * hand-rolled shell goes subtly wrong. */

#include "ft_test.h"
#include "api/shellutil_api.h"

TEST(finds_an_unquoted_character)
{
	const char	*s = "echo a; echo b";

	ASSERT_PTR(s + 6, ft_strchr_unquoted(s, ';'));
}

TEST(returns_null_when_absent)
{
	ASSERT_NULL(ft_strchr_unquoted("echo hello", ';'));
	ASSERT_NULL(ft_strchr_unquoted("", ';'));
}

/* The headline case. */
TEST(a_character_inside_double_quotes_is_invisible)
{
	ASSERT_NULL(ft_strchr_unquoted("echo \"a;b\"", ';'));
	ASSERT_NULL(ft_strchr_unquoted("echo \"a|b\"", '|'));
}

TEST(a_character_inside_single_quotes_is_invisible)
{
	ASSERT_NULL(ft_strchr_unquoted("echo 'a;b'", ';'));
	ASSERT_NULL(ft_strchr_unquoted("grep 'a>b' file", '>'));
}

TEST(a_backslash_escaped_character_is_invisible)
{
	ASSERT_NULL(ft_strchr_unquoted("echo a\\;b", ';'));
	ASSERT_NULL(ft_strchr_unquoted("echo a\\|b", '|'));
}

/* An escaped backslash is a literal backslash — it does not escape whatever
 * comes next. `echo a\\;b` really is two commands. */
TEST(an_escaped_backslash_does_not_escape_the_next_character)
{
	const char	*s = "a\\\\;b";

	ASSERT_PTR(s + 3, ft_strchr_unquoted(s, ';'));
}

TEST(finds_the_first_occurrence_after_a_quoted_one)
{
	const char	*s = "'a;b';c";

	ASSERT_PTR(s + 5, ft_strchr_unquoted(s, ';'));
}

TEST(finds_an_occurrence_before_a_quoted_one)
{
	const char	*s = "a;'b;c'";

	ASSERT_PTR(s + 1, ft_strchr_unquoted(s, ';'));
}

/* B2's use: find the '=' that makes a word an assignment, without being
 * fooled by an '=' in the value. */
TEST(finds_the_assignment_equals)
{
	const char	*s = "VAR=\"a=b\"";

	ASSERT_PTR(s + 3, ft_strchr_unquoted(s, '='));
}

/* Quote characters themselves are findable only where they aren't opening a
 * span — a double quote inside single quotes is ordinary text. */
TEST(quote_characters_nested_in_the_other_kind_are_ordinary)
{
	const char	*s = "'a\"b'";

	ASSERT_NULL(ft_strchr_unquoted(s, '"'));
}

TEST(adjacent_quoted_spans_are_both_skipped)
{
	ASSERT_NULL(ft_strchr_unquoted("'a;'\"b;\"'c;'", ';'));
}

TEST(a_character_after_several_quoted_spans_is_found)
{
	const char	*s = "'a'\"b\"c;d";

	ASSERT_PTR(s + 7, ft_strchr_unquoted(s, ';'));
}

/* An unterminated quote means the rest of the string is inside it, so there
 * is nothing unquoted left to find. (The tokenizer detects the unterminated
 * quote separately, via ft_skip_quoted returning NULL.) */
TEST(an_unterminated_quote_swallows_the_remainder)
{
	ASSERT_NULL(ft_strchr_unquoted("a 'unterminated ; b", ';'));
	ASSERT_NULL(ft_strchr_unquoted("a \"unterminated ; b", ';'));
}

TEST(the_search_character_may_be_a_metacharacter_or_not)
{
	const char	*s = "one two";

	ASSERT_PTR(s + 3, ft_strchr_unquoted(s, ' '));
	ASSERT_PTR(s + 0, ft_strchr_unquoted(s, 'o'));
}

int	main(void)
{
	RUN(finds_an_unquoted_character);
	RUN(returns_null_when_absent);
	RUN(a_character_inside_double_quotes_is_invisible);
	RUN(a_character_inside_single_quotes_is_invisible);
	RUN(a_backslash_escaped_character_is_invisible);
	RUN(an_escaped_backslash_does_not_escape_the_next_character);
	RUN(finds_the_first_occurrence_after_a_quoted_one);
	RUN(finds_an_occurrence_before_a_quoted_one);
	RUN(finds_the_assignment_equals);
	RUN(quote_characters_nested_in_the_other_kind_are_ordinary);
	RUN(adjacent_quoted_spans_are_both_skipped);
	RUN(a_character_after_several_quoted_spans_is_found);
	RUN(an_unterminated_quote_swallows_the_remainder);
	RUN(the_search_character_may_be_a_metacharacter_or_not);
	return (ft_test_summary());
}

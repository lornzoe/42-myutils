/* SUBJECT: ft_quote_remove */
/* LIBFT_42SH.md §4.2 / POSIX §2.6.7 — quote removal, the last expansion
 * step: strip the quote characters that were themselves unquoted, leaving
 * what they were protecting.
 *
 * The three POSIX rules being encoded (§2.2.1-§2.2.3):
 *   \c        outside quotes, the backslash is removed and c is literal
 *   '...'     everything inside is literal, backslash included
 *   "..."     backslash keeps its meaning ONLY before  $ ` " \  and newline;
 *             before anything else it stays a literal backslash
 *
 * That third rule is the one that catches people: `echo "a\b"` prints a\b,
 * but `echo "a\\b"` prints a\b too, and `echo "a\$b"` prints a$b. */

#include "ft_test.h"
#include "api/shellutil_api.h"

static void	check(const char *in, const char *want)
{
	char	*got;

	got = ft_quote_remove(in);
	if (got == NULL)
	{
		FT_TEST_FAILF("ft_quote_remove(\"%s\") returned NULL", in);
		return ;
	}
	if (strcmp(got, want) != 0)
		FT_TEST_FAILF("ft_quote_remove(\"%s\"): want \"%s\", got \"%s\"",
			in, want, got);
	free(got);
}

TEST(unquoted_text_is_unchanged)
{
	check("hello", "hello");
	check("", "");
	check("a b c", "a b c");
}

TEST(single_quotes_are_removed)
{
	check("'hello'", "hello");
	check("'a b'", "a b");
	check("a'b'c", "abc");
	check("''", "");
	check("'a''b'", "ab");
}

TEST(double_quotes_are_removed)
{
	check("\"hello\"", "hello");
	check("\"a b\"", "a b");
	check("a\"b\"c", "abc");
	check("\"\"", "");
}

TEST(quotes_of_the_other_kind_survive_inside)
{
	check("'say \"hi\"'", "say \"hi\"");
	check("\"it's\"", "it's");
}

TEST(everything_inside_single_quotes_is_literal)
{
	check("'a\\b'", "a\\b");
	check("'$HOME'", "$HOME");
	check("'a;b|c'", "a;b|c");
	check("'\\'", "\\");
}

/* Outside quotes, backslash removes the special meaning of the next
 * character and is itself removed. */
TEST(unquoted_backslash_escapes_are_unwrapped)
{
	check("\\$HOME", "$HOME");
	check("a\\ b", "a b");
	check("\\'", "'");
	check("\\\"", "\"");
	check("\\\\", "\\");
	check("\\a", "a");
}

/* Inside double quotes the backslash is special only before $ ` " \ and
 * newline. */
TEST(double_quoted_backslash_is_special_only_before_certain_characters)
{
	check("\"\\$HOME\"", "$HOME");
	check("\"\\\"\"", "\"");
	check("\"\\\\\"", "\\");
	check("\"\\`\"", "`");
}

TEST(double_quoted_backslash_before_anything_else_stays)
{
	check("\"a\\b\"", "a\\b");
	check("\"\\n\"", "\\n");
	check("\"\\'\"", "\\'");
}

/* Concatenated words: `a"b"'c'd` is one word, abcd. */
TEST(adjacent_quoting_styles_concatenate)
{
	check("a\"b\"'c'd", "abcd");
	check("\"a\"'b'\"c\"", "abc");
	check("''\"\"", "");
}

/* Quote removal happens AFTER expansion, so by the time this runs a `$` in
 * the string is a literal dollar that survived — it must not be touched. */
TEST(dollar_signs_and_metacharacters_are_left_alone)
{
	check("$", "$");
	check("100%", "100%");
	check("a=b", "a=b");
	check("\"$\"", "$");
}

TEST(realistic_words)
{
	check("\"/tmp/my dir\"/file", "/tmp/my dir/file");
	check("-name='*.c'", "-name=*.c");
	check("\"multi word value\"", "multi word value");
	check("echo\\ hi", "echo hi");
}

TEST(the_result_is_a_fresh_allocation)
{
	char	*got;

	got = ft_quote_remove("plain");
	ASSERT_NOT_NULL(got);
	got[0] = 'P';
	ASSERT_STR("Plain", got);
	free(got);
}

int	main(void)
{
	RUN(unquoted_text_is_unchanged);
	RUN(single_quotes_are_removed);
	RUN(double_quotes_are_removed);
	RUN(quotes_of_the_other_kind_survive_inside);
	RUN(everything_inside_single_quotes_is_literal);
	RUN(unquoted_backslash_escapes_are_unwrapped);
	RUN(double_quoted_backslash_is_special_only_before_certain_characters);
	RUN(double_quoted_backslash_before_anything_else_stays);
	RUN(adjacent_quoting_styles_concatenate);
	RUN(dollar_signs_and_metacharacters_are_left_alone);
	RUN(realistic_words);
	RUN(the_result_is_a_fresh_allocation);
	return (ft_test_summary());
}

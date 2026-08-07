/* SUBJECT: ft_skip_quoted */
/* LIBFT_42SH.md §4.2 — s points AT an opening quote; returns the character
 * after the matching close, honouring backslash escapes inside "..." and not
 * inside '...' (POSIX §2.2.2/§2.2.3). NULL on an unterminated quote, which
 * is how the tokenizer learns it needs more input. */

#include "ft_test.h"
#include "api/shellutil_api.h"

TEST(skips_a_single_quoted_span)
{
	const char	*s = "'abc'def";

	ASSERT_PTR(s + 5, ft_skip_quoted(s));
	ASSERT_STR("def", ft_skip_quoted(s));
}

TEST(skips_a_double_quoted_span)
{
	const char	*s = "\"abc\"def";

	ASSERT_PTR(s + 5, ft_skip_quoted(s));
	ASSERT_STR("def", ft_skip_quoted(s));
}

TEST(skips_empty_quotes)
{
	const char	*sq = "''rest";
	const char	*dq = "\"\"rest";

	ASSERT_STR("rest", ft_skip_quoted(sq));
	ASSERT_STR("rest", ft_skip_quoted(dq));
}

TEST(a_span_ending_the_string_returns_the_terminator)
{
	const char	*s = "'abc'";
	const char	*got;

	got = ft_skip_quoted(s);
	ASSERT_PTR(s + 5, got);
	ASSERT_STR("", got);
}

/* Inside single quotes every character is literal, including a double quote
 * and a backslash. */
TEST(single_quotes_have_no_escapes)
{
	/* 'a"b' rest  — the inner double quote is just a character */
	ASSERT_STR("rest", ft_skip_quoted("'a\"b'rest"));
	/* 'a\' rest   — the backslash is literal, so the quote after it closes */
	ASSERT_STR("rest", ft_skip_quoted("'a\\'rest"));
}

/* Inside double quotes a backslash escapes the following character, so an
 * escaped double quote does NOT close the span. This is the case that
 * separates a correct tokenizer from one that splits `echo "say \"hi\""`
 * in the wrong place. */
TEST(double_quotes_honour_backslash_escapes)
{
	/* "a\"b" rest */
	ASSERT_STR("rest", ft_skip_quoted("\"a\\\"b\"rest"));
	/* "\\" rest — an escaped backslash, then the real closing quote */
	ASSERT_STR("rest", ft_skip_quoted("\"\\\\\"rest"));
}

TEST(a_single_quote_inside_double_quotes_is_ordinary)
{
	ASSERT_STR("rest", ft_skip_quoted("\"it's\"rest"));
}

TEST(a_double_quote_inside_single_quotes_is_ordinary)
{
	ASSERT_STR("rest", ft_skip_quoted("'say \"hi\"'rest"));
}

TEST(unterminated_quotes_return_null)
{
	ASSERT_NULL(ft_skip_quoted("'abc"));
	ASSERT_NULL(ft_skip_quoted("\"abc"));
	ASSERT_NULL(ft_skip_quoted("'"));
	ASSERT_NULL(ft_skip_quoted("\""));
}

/* "abc\" — the trailing quote is escaped, so the span is still open. */
TEST(a_trailing_escaped_quote_leaves_the_span_open)
{
	ASSERT_NULL(ft_skip_quoted("\"abc\\\""));
}

/* A backslash at the very end of the input inside double quotes: there is
 * nothing to escape and nothing to close with. */
TEST(a_dangling_backslash_inside_double_quotes_is_unterminated)
{
	ASSERT_NULL(ft_skip_quoted("\"abc\\"));
}

TEST(embedded_metacharacters_are_skipped_over)
{
	ASSERT_STR("|cat", ft_skip_quoted("'a;b|c>d<e&f'|cat"));
	ASSERT_STR(";", ft_skip_quoted("\"$HOME | ls\";"));
}

TEST(a_long_quoted_span_is_handled)
{
	char	buf[1026];

	buf[0] = '\'';
	memset(buf + 1, 'x', 1023);
	buf[1024] = '\'';
	buf[1025] = '\0';
	ASSERT_PTR(buf + 1025, ft_skip_quoted(buf));
}

int	main(void)
{
	RUN(skips_a_single_quoted_span);
	RUN(skips_a_double_quoted_span);
	RUN(skips_empty_quotes);
	RUN(a_span_ending_the_string_returns_the_terminator);
	RUN(single_quotes_have_no_escapes);
	RUN(double_quotes_honour_backslash_escapes);
	RUN(a_single_quote_inside_double_quotes_is_ordinary);
	RUN(a_double_quote_inside_single_quotes_is_ordinary);
	RUN(unterminated_quotes_return_null);
	RUN(a_trailing_escaped_quote_leaves_the_span_open);
	RUN(a_dangling_backslash_inside_double_quotes_is_unterminated);
	RUN(embedded_metacharacters_are_skipped_over);
	RUN(a_long_quoted_span_is_handled);
	return (ft_test_summary());
}

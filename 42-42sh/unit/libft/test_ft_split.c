/* SUBJECT: ft_split */
/* LIBFT_42SH.md §2 — survives because no libc call splits into a
 * NULL-terminated char ** (strtok mutates its input and returns one token at
 * a time, which is the wrong shape for "give me argv").
 *
 * §7.1 flags it as O(n*k): ft_strlcpy walks the entire remaining string on
 * every call to satisfy strlcpy's return-value contract. Invisible on libft's
 * original test data, not invisible on PATH or a long pasted command line.
 * The complexity regression lives in test_perf_libft.c (--perf). */

#include "ft_test.h"
#include "api/libft_api.h"

TEST(splits_on_the_delimiter)
{
	char	**got;

	got = ft_split("a,b,c", ',');
	ASSERT_NOT_NULL(got);
	ASSERT_STRV(((const char *[]){"a", "b", "c", NULL}), got);
	ft_test_free_strv(got);
}

/* The PATH case, which is what this gets used for in E5. */
TEST(splits_a_path_variable)
{
	char	**got;

	got = ft_split("/usr/local/bin:/usr/bin:/bin", ':');
	ASSERT_NOT_NULL(got);
	ASSERT_STRV(((const char *[]){"/usr/local/bin", "/usr/bin", "/bin", NULL}), got);
	ft_test_free_strv(got);
}

TEST(collapses_consecutive_delimiters)
{
	char	**got;

	got = ft_split("a,,,b", ',');
	ASSERT_NOT_NULL(got);
	ASSERT_STRV(((const char *[]){"a", "b", NULL}), got);
	ft_test_free_strv(got);
}

TEST(ignores_leading_and_trailing_delimiters)
{
	char	**got;

	got = ft_split(",,a,b,,", ',');
	ASSERT_NOT_NULL(got);
	ASSERT_STRV(((const char *[]){"a", "b", NULL}), got);
	ft_test_free_strv(got);
}

TEST(a_string_without_the_delimiter_is_one_field)
{
	char	**got;

	got = ft_split("word", ' ');
	ASSERT_NOT_NULL(got);
	ASSERT_STRV(((const char *[]){"word", NULL}), got);
	ft_test_free_strv(got);
}

TEST(an_empty_string_yields_zero_fields)
{
	char	**got;

	got = ft_split("", ',');
	ASSERT_NOT_NULL(got);
	ASSERT_NULL(got[0]);
	ft_test_free_strv(got);
}

TEST(a_string_of_only_delimiters_yields_zero_fields)
{
	char	**got;

	got = ft_split(",,,,", ',');
	ASSERT_NOT_NULL(got);
	ASSERT_NULL(got[0]);
	ft_test_free_strv(got);
}

/* c == '\0' means "no delimiter", so the whole string is one field. */
TEST(a_nul_delimiter_yields_the_whole_string)
{
	char	**got;

	got = ft_split("a,b", '\0');
	ASSERT_NOT_NULL(got);
	ASSERT_STRV(((const char *[]){"a,b", NULL}), got);
	ft_test_free_strv(got);
}

TEST(handles_many_fields)
{
	char	buf[2001];
	char	**got;
	size_t	i;
	size_t	n;

	i = 0;
	while (i < 2000)
	{
		buf[i] = (i % 2) ? ':' : 'x';
		i++;
	}
	buf[2000] = '\0';
	got = ft_split(buf, ':');
	ASSERT_NOT_NULL(got);
	n = 0;
	while (got[n] != NULL)
		n++;
	ASSERT_SIZE(1000, n);
	ASSERT_STR("x", got[0]);
	ASSERT_STR("x", got[999]);
	ft_test_free_strv(got);
}

TEST(fields_are_independent_allocations)
{
	char	**got;

	got = ft_split("abc:def", ':');
	ASSERT_NOT_NULL(got);
	got[0][0] = 'Z';
	ASSERT_STR("Zbc", got[0]);
	ASSERT_STR("def", got[1]);
	ft_test_free_strv(got);
}

int	main(void)
{
	RUN(splits_on_the_delimiter);
	RUN(splits_a_path_variable);
	RUN(collapses_consecutive_delimiters);
	RUN(ignores_leading_and_trailing_delimiters);
	RUN(a_string_without_the_delimiter_is_one_field);
	RUN(an_empty_string_yields_zero_fields);
	RUN(a_string_of_only_delimiters_yields_zero_fields);
	RUN(a_nul_delimiter_yields_the_whole_string);
	RUN(handles_many_fields);
	RUN(fields_are_independent_allocations);
	return (ft_test_summary());
}

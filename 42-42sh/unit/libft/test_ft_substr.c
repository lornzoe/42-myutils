/* SUBJECT: ft_substr */
/* LIBFT_42SH.md §2 / §7.3 — the workhorse of the tokenizer, called once per
 * token per line. §7.3: the current implementation ends with
 * ft_strlcpy(dest, src, l + 1), which pays a full strlen(src), so pulling 3
 * bytes off the front of a 10 KB heredoc body walks all 10 KB. The
 * complexity regression is in test_perf_libft.c (--perf); the cases here are
 * the correctness half, including the out-of-range edges a tokenizer hits
 * constantly at end of input. */

#include "ft_test.h"
#include "api/libft_api.h"

TEST(extracts_from_the_middle)
{
	char	*got;

	got = ft_substr("hello world", 6, 5);
	ASSERT_STR("world", got);
	free(got);
}

TEST(extracts_a_prefix)
{
	char	*got;

	got = ft_substr("hello world", 0, 5);
	ASSERT_STR("hello", got);
	free(got);
}

TEST(len_longer_than_the_remainder_is_clamped)
{
	char	*got;

	got = ft_substr("abc", 1, 100);
	ASSERT_STR("bc", got);
	free(got);
}

/* End of input: the tokenizer asks for a token starting exactly at the
 * terminator. Must be an empty string, not NULL and not a read past the end. */
TEST(start_at_the_end_yields_an_empty_string)
{
	char	*got;

	got = ft_substr("abc", 3, 5);
	ASSERT_NOT_NULL(got);
	ASSERT_STR("", got);
	free(got);
}

TEST(start_past_the_end_yields_an_empty_string)
{
	char	*got;

	got = ft_substr("abc", 99, 5);
	ASSERT_NOT_NULL(got);
	ASSERT_STR("", got);
	free(got);
}

TEST(zero_length_yields_an_empty_string)
{
	char	*got;

	got = ft_substr("abc", 1, 0);
	ASSERT_NOT_NULL(got);
	ASSERT_STR("", got);
	free(got);
}

TEST(substr_of_an_empty_string_is_empty)
{
	char	*got;

	got = ft_substr("", 0, 10);
	ASSERT_NOT_NULL(got);
	ASSERT_STR("", got);
	free(got);
}

TEST(the_whole_string_round_trips)
{
	char	*got;

	got = ft_substr("unchanged", 0, 9);
	ASSERT_STR("unchanged", got);
	free(got);
}

TEST(result_is_an_independent_allocation)
{
	char	src[8];
	char	*got;

	memcpy(src, "abcdef", 7);
	got = ft_substr(src, 1, 3);
	ASSERT_STR("bcd", got);
	src[1] = 'Z';
	ASSERT_STR("bcd", got);
	free(got);
}

/* The pathological shape §7.3 describes: a tiny slice out of a big buffer.
 * Correctness only here — under valgrind this also catches an over-read. */
TEST(a_short_slice_of_a_long_buffer_is_exact)
{
	char	*big;
	char	*got;

	big = malloc(10001);
	ASSERT_NOT_NULL(big);
	memset(big, 'x', 10000);
	big[10000] = '\0';
	memcpy(big, "abc", 3);
	got = ft_substr(big, 0, 3);
	ASSERT_STR("abc", got);
	free(got);
	free(big);
}

int	main(void)
{
	RUN(extracts_from_the_middle);
	RUN(extracts_a_prefix);
	RUN(len_longer_than_the_remainder_is_clamped);
	RUN(start_at_the_end_yields_an_empty_string);
	RUN(start_past_the_end_yields_an_empty_string);
	RUN(zero_length_yields_an_empty_string);
	RUN(substr_of_an_empty_string_is_empty);
	RUN(the_whole_string_round_trips);
	RUN(result_is_an_independent_allocation);
	RUN(a_short_slice_of_a_long_buffer_is_exact);
	return (ft_test_summary());
}

/* SUBJECT: ft_strnstr */
/* LIBFT_42SH.md §2 — survives because strnstr is a BSD/Darwin extension that
 * glibc doesn't declare. Needed for E1's !word history search.
 *
 * §7.4 flags a latent bug in the current implementation: it calls
 * ft_strlen(big) unbounded and ignores `len` entirely, so a non-NUL-
 * terminated len-byte buffer overruns. reads_no_further_than_len below is
 * that regression test — run it under --valgrind, where the overrun becomes
 * an "invalid read" rather than silently working. */

#include "ft_test.h"
#include "api/libft_api.h"

TEST(finds_a_substring)
{
	const char	*hay = "the quick brown fox";
	char		*got;

	got = ft_strnstr(hay, "quick", 19);
	ASSERT_PTR(hay + 4, got);
}

TEST(finds_a_match_at_the_start)
{
	const char	*hay = "prefix-and-more";

	ASSERT_PTR(hay, ft_strnstr(hay, "prefix", 15));
}

TEST(finds_a_match_at_the_very_end_of_the_window)
{
	const char	*hay = "abcdef";

	ASSERT_PTR(hay + 3, ft_strnstr(hay, "def", 6));
}

TEST(returns_null_when_absent)
{
	ASSERT_NULL(ft_strnstr("abcdef", "xyz", 6));
	ASSERT_NULL(ft_strnstr("", "x", 1));
}

/* The classic libft edge case, and it is not academic here: an empty needle
 * is what `!` with no word after it hands to the history search. */
TEST(an_empty_needle_returns_the_haystack)
{
	const char	*hay = "anything";

	ASSERT_PTR(hay, ft_strnstr(hay, "", 8));
	ASSERT_PTR(hay, ft_strnstr(hay, "", 0));
}

/* A match that starts inside the window but runs past it is not a match. */
TEST(a_match_straddling_the_len_boundary_is_rejected)
{
	ASSERT_NULL(ft_strnstr("abcdef", "def", 5));
	ASSERT_NULL(ft_strnstr("abcdef", "cdef", 4));
}

TEST(len_zero_finds_nothing_but_the_empty_needle)
{
	ASSERT_NULL(ft_strnstr("abc", "a", 0));
}

TEST(a_needle_longer_than_the_haystack_is_not_found)
{
	ASSERT_NULL(ft_strnstr("ab", "abcdef", 2));
}

TEST(finds_the_first_of_several_matches)
{
	const char	*hay = "xx--xx--xx";

	ASSERT_PTR(hay, ft_strnstr(hay, "xx", 10));
	ASSERT_PTR(hay + 4, ft_strnstr(hay + 1, "xx", 9));
}

TEST(a_partial_prefix_before_the_real_match_does_not_confuse_it)
{
	const char	*hay = "aab aac aad";

	ASSERT_PTR(hay + 8, ft_strnstr(hay, "aad", 11));
}

/* §7.4's regression: the buffer is deliberately not NUL-terminated, and len
 * is the only thing keeping the scan in bounds. Under valgrind an unbounded
 * strlen(big) here is an invalid read; without valgrind it may pass by luck,
 * which is exactly why the suite has a --valgrind mode. */
TEST(reads_no_further_than_len)
{
	char	*buf;

	buf = malloc(8);
	ASSERT_NOT_NULL(buf);
	memcpy(buf, "abcdefgh", 8);
	ASSERT_NULL(ft_strnstr(buf, "zz", 8));
	ASSERT_PTR(buf + 2, ft_strnstr(buf, "cd", 8));
	free(buf);
}

int	main(void)
{
	RUN(finds_a_substring);
	RUN(finds_a_match_at_the_start);
	RUN(finds_a_match_at_the_very_end_of_the_window);
	RUN(returns_null_when_absent);
	RUN(an_empty_needle_returns_the_haystack);
	RUN(a_match_straddling_the_len_boundary_is_rejected);
	RUN(len_zero_finds_nothing_but_the_empty_needle);
	RUN(a_needle_longer_than_the_haystack_is_not_found);
	RUN(finds_the_first_of_several_matches);
	RUN(a_partial_prefix_before_the_real_match_does_not_confuse_it);
	RUN(reads_no_further_than_len);
	return (ft_test_summary());
}

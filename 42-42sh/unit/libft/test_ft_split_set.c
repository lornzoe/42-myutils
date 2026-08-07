/* SUBJECT: ft_split_set */
/* LIBFT_42SH.md §3.3 — split on a character *set*, collapsing runs and
 * ignoring leading/trailing separators. Feeds Stage B field splitting and
 * F4's `for` word list.
 *
 * NOTE on POSIX: §2.6.5 field splitting is not purely collapsing. IFS
 * whitespace collapses (what this function does), but each non-whitespace
 * IFS character delimits a field on its own, so `IFS=: ; set -- $a` on
 * "a::b" yields three fields, the middle one empty. That distinction is the
 * shell's job on top of this primitive — ft_split_set implements the
 * collapsing rule the spec here asks for, and the B-stage expander is
 * responsible for the non-whitespace case. The integration case
 * B2_assignment.t covers the shell-level behaviour. */

#include "ft_test.h"
#include "api/libft_api.h"

TEST(splits_on_any_character_in_the_set)
{
	char	**got;

	got = ft_split_set("a b\tc\nd", " \t\n");
	ASSERT_NOT_NULL(got);
	ASSERT_STRV(((const char *[]){"a", "b", "c", "d", NULL}), got);
	ft_test_free_strv(got);
}

TEST(collapses_runs_of_separators)
{
	char	**got;

	got = ft_split_set("a   \t  b", " \t");
	ASSERT_NOT_NULL(got);
	ASSERT_STRV(((const char *[]){"a", "b", NULL}), got);
	ft_test_free_strv(got);
}

TEST(skips_leading_and_trailing_separators)
{
	char	**got;

	got = ft_split_set("   a b   ", " ");
	ASSERT_NOT_NULL(got);
	ASSERT_STRV(((const char *[]){"a", "b", NULL}), got);
	ft_test_free_strv(got);
}

TEST(a_string_with_no_separators_is_one_field)
{
	char	**got;

	got = ft_split_set("/usr/local/bin", " \t\n");
	ASSERT_NOT_NULL(got);
	ASSERT_STRV(((const char *[]){"/usr/local/bin", NULL}), got);
	ft_test_free_strv(got);
}

TEST(an_empty_set_never_splits)
{
	char	**got;

	got = ft_split_set("a b c", "");
	ASSERT_NOT_NULL(got);
	ASSERT_STRV(((const char *[]){"a b c", NULL}), got);
	ft_test_free_strv(got);
}

TEST(an_empty_string_yields_zero_fields)
{
	char	**got;

	got = ft_split_set("", " ");
	ASSERT_NOT_NULL(got);
	ASSERT_NULL(got[0]);
	ft_test_free_strv(got);
}

/* `x=" " ; cmd $x` must expand to zero arguments, not one empty one. */
TEST(a_string_of_only_separators_yields_zero_fields)
{
	char	**got;

	got = ft_split_set(" \t\n  ", " \t\n");
	ASSERT_NOT_NULL(got);
	ASSERT_NULL(got[0]);
	ft_test_free_strv(got);
}

TEST(single_character_set_behaves_like_ft_split)
{
	char	**got;

	got = ft_split_set("/usr/bin:/bin:/sbin", ":");
	ASSERT_NOT_NULL(got);
	ASSERT_STRV(((const char *[]){"/usr/bin", "/bin", "/sbin", NULL}), got);
	ft_test_free_strv(got);
}

TEST(result_is_null_terminated)
{
	char	**got;
	size_t	n;

	got = ft_split_set("a b c", " ");
	ASSERT_NOT_NULL(got);
	n = 0;
	while (got[n] != NULL)
		n++;
	ASSERT_SIZE(3, n);
	ft_test_free_strv(got);
}

TEST(fields_are_independent_copies)
{
	char	**got;

	got = ft_split_set("abc def", " ");
	ASSERT_NOT_NULL(got);
	got[0][0] = 'X';
	ASSERT_STR("Xbc", got[0]);
	ASSERT_STR("def", got[1]);
	ft_test_free_strv(got);
}

int	main(void)
{
	RUN(splits_on_any_character_in_the_set);
	RUN(collapses_runs_of_separators);
	RUN(skips_leading_and_trailing_separators);
	RUN(a_string_with_no_separators_is_one_field);
	RUN(an_empty_set_never_splits);
	RUN(an_empty_string_yields_zero_fields);
	RUN(a_string_of_only_separators_yields_zero_fields);
	RUN(single_character_set_behaves_like_ft_split);
	RUN(result_is_null_terminated);
	RUN(fields_are_independent_copies);
	return (ft_test_summary());
}

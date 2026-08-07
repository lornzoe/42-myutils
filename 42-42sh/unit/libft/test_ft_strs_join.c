/* SUBJECT: ft_strs_join */
/* LIBFT_42SH.md §3.5 — inverse of ft_split. F6 rebuilds "$*" with it, and
 * any PATH-like reassembly goes through it. */

#include "ft_test.h"
#include "api/libft_api.h"

TEST(joins_with_the_separator_between_elements)
{
	char	*v[4];
	char	*got;

	v[0] = "a";
	v[1] = "b";
	v[2] = "c";
	v[3] = NULL;
	got = ft_strs_join(v, ":");
	ASSERT_STR("a:b:c", got);
	free(got);
}

/* No trailing separator — "$*" with IFS=' ' on three params is "a b c", not
 * "a b c ". */
TEST(does_not_append_a_trailing_separator)
{
	char	*v[3];
	char	*got;

	v[0] = "one";
	v[1] = "two";
	v[2] = NULL;
	got = ft_strs_join(v, " ");
	ASSERT_STR("one two", got);
	free(got);
}

TEST(a_single_element_is_returned_unchanged)
{
	char	*v[2];
	char	*got;

	v[0] = "solo";
	v[1] = NULL;
	got = ft_strs_join(v, "::");
	ASSERT_STR("solo", got);
	free(got);
}

TEST(an_empty_array_joins_to_an_empty_string)
{
	char	*v[1];
	char	*got;

	v[0] = NULL;
	got = ft_strs_join(v, ":");
	ASSERT_NOT_NULL(got);
	ASSERT_STR("", got);
	free(got);
}

/* IFS can legitimately be empty, in which case "$*" concatenates with no
 * separator at all. */
TEST(an_empty_separator_concatenates)
{
	char	*v[4];
	char	*got;

	v[0] = "a";
	v[1] = "b";
	v[2] = "c";
	v[3] = NULL;
	got = ft_strs_join(v, "");
	ASSERT_STR("abc", got);
	free(got);
}

TEST(empty_elements_are_preserved)
{
	char	*v[4];
	char	*got;

	v[0] = "a";
	v[1] = "";
	v[2] = "c";
	v[3] = NULL;
	got = ft_strs_join(v, ":");
	ASSERT_STR("a::c", got);
	free(got);
}

TEST(multi_character_separators_work)
{
	char	*v[3];
	char	*got;

	v[0] = "x";
	v[1] = "y";
	v[2] = NULL;
	got = ft_strs_join(v, " -> ");
	ASSERT_STR("x -> y", got);
	free(got);
}

TEST(result_is_an_independent_allocation)
{
	char	buf[4];
	char	*v[2];
	char	*got;

	memcpy(buf, "abc", 4);
	v[0] = buf;
	v[1] = NULL;
	got = ft_strs_join(v, ",");
	ASSERT_NOT_NULL(got);
	ASSERT(got != buf);
	buf[0] = 'z';
	ASSERT_STR("abc", got);
	free(got);
}

int	main(void)
{
	RUN(joins_with_the_separator_between_elements);
	RUN(does_not_append_a_trailing_separator);
	RUN(a_single_element_is_returned_unchanged);
	RUN(an_empty_array_joins_to_an_empty_string);
	RUN(an_empty_separator_concatenates);
	RUN(empty_elements_are_preserved);
	RUN(multi_character_separators_work);
	RUN(result_is_an_independent_allocation);
	return (ft_test_summary());
}

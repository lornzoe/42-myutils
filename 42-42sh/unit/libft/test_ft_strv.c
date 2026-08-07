/* SUBJECT: ft_strv_len ft_strv_dup */
/* LIBFT_42SH.md §8.2. Load-bearing for C2 (a subshell needs its own copy of
 * the environment so its mutations don't escape) and F6 (positional
 * parameters saved and restored around a call). */

#include "ft_test.h"
#include "api/libft_api.h"

TEST(len_counts_up_to_the_null_terminator)
{
	char	*v[4];

	v[0] = "a";
	v[1] = "b";
	v[2] = "c";
	v[3] = NULL;
	ASSERT_SIZE(3, ft_strv_len(v));
}

TEST(len_of_an_empty_vector_is_zero)
{
	char	*v[1];

	v[0] = NULL;
	ASSERT_SIZE(0, ft_strv_len(v));
}

TEST(len_of_null_is_zero)
{
	ASSERT_SIZE(0, ft_strv_len(NULL));
}

TEST(len_counts_empty_strings_as_elements)
{
	char	*v[3];

	v[0] = "";
	v[1] = "";
	v[2] = NULL;
	ASSERT_SIZE(2, ft_strv_len(v));
}

TEST(dup_produces_an_equal_vector)
{
	char	*v[4];
	char	**got;

	v[0] = "PATH=/bin";
	v[1] = "HOME=/root";
	v[2] = "";
	v[3] = NULL;
	got = ft_strv_dup(v);
	ASSERT_NOT_NULL(got);
	ASSERT_STRV(((const char *[]){"PATH=/bin", "HOME=/root", "", NULL}), got);
	ft_test_free_strv(got);
}

/* The point of the function: a subshell mutating its copy must not touch the
 * parent's environment. A shallow copy of the pointers passes ASSERT_STRV
 * and fails this. */
TEST(dup_is_deep_so_the_copy_can_be_mutated_independently)
{
	char	*original[2];
	char	buf[8];
	char	**got;

	memcpy(buf, "VAR=1", 6);
	original[0] = buf;
	original[1] = NULL;
	got = ft_strv_dup(original);
	ASSERT_NOT_NULL(got);
	ASSERT_MSG(got[0] != buf, "ft_strv_dup must copy the strings, not the pointers");
	got[0][4] = '9';
	ASSERT_STR("VAR=1", buf);
	ASSERT_STR("VAR=9", got[0]);
	ft_test_free_strv(got);
}

TEST(dup_result_is_null_terminated)
{
	char	*v[3];
	char	**got;

	v[0] = "a";
	v[1] = "b";
	v[2] = NULL;
	got = ft_strv_dup(v);
	ASSERT_NOT_NULL(got);
	ASSERT_NULL(got[2]);
	ft_test_free_strv(got);
}

TEST(dup_of_an_empty_vector_is_a_lone_null)
{
	char	*v[1];
	char	**got;

	v[0] = NULL;
	got = ft_strv_dup(v);
	ASSERT_NOT_NULL(got);
	ASSERT_NULL(got[0]);
	ft_test_free_strv(got);
}

TEST(dup_of_null_returns_null)
{
	ASSERT_NULL(ft_strv_dup(NULL));
}

TEST(dup_of_a_large_vector_keeps_every_element)
{
	char	*v[201];
	char	**got;
	size_t	i;
	char	bufs[200][16];

	i = 0;
	while (i < 200)
	{
		snprintf(bufs[i], sizeof(bufs[i]), "V%zu=%zu", i, i);
		v[i] = bufs[i];
		i++;
	}
	v[200] = NULL;
	got = ft_strv_dup(v);
	ASSERT_NOT_NULL(got);
	ASSERT_SIZE(200, ft_strv_len(got));
	i = 0;
	while (i < 200)
	{
		if (strcmp(got[i], bufs[i]) != 0)
		{
			ft_test_free_strv(got);
			ASSERT_MSG(0, "element mismatch in duplicated vector");
		}
		i++;
	}
	ft_test_free_strv(got);
}

int	main(void)
{
	RUN(len_counts_up_to_the_null_terminator);
	RUN(len_of_an_empty_vector_is_zero);
	RUN(len_of_null_is_zero);
	RUN(len_counts_empty_strings_as_elements);
	RUN(dup_produces_an_equal_vector);
	RUN(dup_is_deep_so_the_copy_can_be_mutated_independently);
	RUN(dup_result_is_null_terminated);
	RUN(dup_of_an_empty_vector_is_a_lone_null);
	RUN(dup_of_null_returns_null);
	RUN(dup_of_a_large_vector_keeps_every_element);
	return (ft_test_summary());
}

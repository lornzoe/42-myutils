/* SUBJECT: ft_free_array ft_free_arrayn */
/* LIBFT_42SH.md §4.9. Wave 0 — every allocation the plan makes needs a
 * matching free, and building this last means retrofitting cleanup into
 * everything already shipped. Only meaningful under --valgrind, which is
 * why the runner supports it. */

#include "ft_test.h"
#include "api/libft_api.h"

static char	*dup_word(const char *s)
{
	char	*p;

	p = malloc(strlen(s) + 1);
	if (p != NULL)
		memcpy(p, s, strlen(s) + 1);
	return (p);
}

static char	**make_argv(size_t n)
{
	char	**v;
	size_t	i;
	char	buf[16];

	v = malloc(sizeof(char *) * (n + 1));
	if (v == NULL)
		return (NULL);
	i = 0;
	while (i < n)
	{
		snprintf(buf, sizeof(buf), "arg%zu", i);
		v[i] = dup_word(buf);
		i++;
	}
	v[n] = NULL;
	return (v);
}

static int	g_deleted;

static void	counting_del(void *p)
{
	g_deleted++;
	free(p);
}

TEST(frees_a_normal_array)
{
	char	**v;

	v = make_argv(4);
	ASSERT_NOT_NULL(v);
	ft_free_array(v);
}

TEST(frees_an_empty_array)
{
	char	**v;

	v = make_argv(0);
	ASSERT_NOT_NULL(v);
	ft_free_array(v);
}

/* Called on the error paths of half the shell, where the array may never
 * have been allocated. A crash here is a crash at defence. */
TEST(free_of_null_is_a_noop)
{
	ft_free_array(NULL);
}

TEST(frees_a_large_array)
{
	char	**v;

	v = make_argv(1000);
	ASSERT_NOT_NULL(v);
	ft_free_array(v);
}

TEST(arrayn_frees_exactly_n_elements_with_the_deleter)
{
	void	**v;
	size_t	i;

	v = malloc(sizeof(void *) * 5);
	ASSERT_NOT_NULL(v);
	i = 0;
	while (i < 5)
		v[i++] = dup_word("x");
	g_deleted = 0;
	ft_free_arrayn(v, 5, counting_del);
	ASSERT_INT(5, g_deleted);
}

/* The n/del variant exists for arrays that are NOT NULL-terminated — glob
 * result buffers, the job table — so it must stop at n and not scan for a
 * terminator that isn't there. */
TEST(arrayn_stops_at_n_even_when_later_slots_hold_garbage)
{
	void	**v;
	size_t	i;

	v = malloc(sizeof(void *) * 4);
	ASSERT_NOT_NULL(v);
	i = 0;
	while (i < 2)
		v[i++] = dup_word("live");
	v[2] = (void *)0x1;
	v[3] = (void *)0x2;
	g_deleted = 0;
	ft_free_arrayn(v, 2, counting_del);
	ASSERT_INT(2, g_deleted);
}

TEST(arrayn_with_a_null_deleter_frees_only_the_outer_array)
{
	void	**v;
	int		stack_ints[2];

	v = malloc(sizeof(void *) * 2);
	ASSERT_NOT_NULL(v);
	v[0] = &stack_ints[0];
	v[1] = &stack_ints[1];
	ft_free_arrayn(v, 2, NULL);
}

TEST(arrayn_tolerates_null_slots)
{
	void	**v;

	v = malloc(sizeof(void *) * 3);
	ASSERT_NOT_NULL(v);
	v[0] = dup_word("a");
	v[1] = NULL;
	v[2] = dup_word("c");
	ft_free_arrayn(v, 3, free);
}

TEST(arrayn_of_null_is_a_noop)
{
	ft_free_arrayn(NULL, 7, free);
}

int	main(void)
{
	RUN(frees_a_normal_array);
	RUN(frees_an_empty_array);
	RUN(free_of_null_is_a_noop);
	RUN(frees_a_large_array);
	RUN(arrayn_frees_exactly_n_elements_with_the_deleter);
	RUN(arrayn_stops_at_n_even_when_later_slots_hold_garbage);
	RUN(arrayn_with_a_null_deleter_frees_only_the_outer_array);
	RUN(arrayn_tolerates_null_slots);
	RUN(arrayn_of_null_is_a_noop);
	return (ft_test_summary());
}

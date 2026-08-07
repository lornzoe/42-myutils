/* SUBJECT: t_vec ft_vec_new ft_vec_push ft_vec_get ft_vec_to_array ft_vec_free ft_vec_reserve */
/* LIBFT_42SH.md §3.2 — dynamic array. Backs A4 glob results, F4 `for` word
 * lists, F6 positional parameters, B2 assignment-prefix collection, and
 * (per §11 Wave 4) the D1 job table. */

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

TEST(new_starts_empty)
{
	t_vec	*v;

	v = ft_vec_new();
	ASSERT_NOT_NULL(v);
	ASSERT_SIZE(0, v->len);
	ft_vec_free(v, NULL);
}

TEST(push_then_get_round_trips_pointers)
{
	t_vec	*v;
	int		a;
	int		b;

	a = 1;
	b = 2;
	v = ft_vec_new();
	ASSERT_NOT_NULL(v);
	ASSERT_INT(0, ft_vec_push(v, &a));
	ASSERT_INT(0, ft_vec_push(v, &b));
	ASSERT_SIZE(2, v->len);
	ASSERT_PTR(&a, ft_vec_get(v, 0));
	ASSERT_PTR(&b, ft_vec_get(v, 1));
	ft_vec_free(v, NULL);
}

TEST(get_out_of_range_returns_null)
{
	t_vec	*v;
	int		a;

	a = 1;
	v = ft_vec_new();
	ASSERT_NOT_NULL(v);
	ft_vec_push(v, &a);
	ASSERT_NULL(ft_vec_get(v, 1));
	ASSERT_NULL(ft_vec_get(v, 99));
	ft_vec_free(v, NULL);
}

/* A NULL item is a legitimate payload — argv slots and unset job entries are
 * both "a hole in the vector", and ft_vec_push must not treat NULL as an
 * error sentinel. */
TEST(pushing_a_null_item_is_allowed)
{
	t_vec	*v;
	int		a;

	a = 1;
	v = ft_vec_new();
	ASSERT_NOT_NULL(v);
	ASSERT_INT(0, ft_vec_push(v, NULL));
	ASSERT_INT(0, ft_vec_push(v, &a));
	ASSERT_SIZE(2, v->len);
	ASSERT_NULL(ft_vec_get(v, 0));
	ASSERT_PTR(&a, ft_vec_get(v, 1));
	ft_vec_free(v, NULL);
}

TEST(growth_across_many_pushes_keeps_every_element)
{
	t_vec	*v;
	size_t	i;
	long	*slot;

	v = ft_vec_new();
	ASSERT_NOT_NULL(v);
	i = 0;
	while (i < 5000)
	{
		slot = malloc(sizeof(long));
		if (slot == NULL)
			break ;
		*slot = (long)i;
		if (ft_vec_push(v, slot) != 0)
		{
			free(slot);
			break ;
		}
		i++;
	}
	ASSERT_SIZE(5000, v->len);
	i = 0;
	while (i < 5000)
	{
		slot = ft_vec_get(v, i);
		if (slot == NULL || *slot != (long)i)
		{
			ft_vec_free(v, free);
			ASSERT_MSG(0, "element corrupted or lost during growth");
		}
		i++;
	}
	ft_vec_free(v, free);
}

/* §3.2: to_array returns a NULL-terminated void ** — the same handoff
 * convention ft_split uses — and frees only the wrapper, not the items. */
TEST(to_array_is_null_terminated_and_hands_over_the_items)
{
	t_vec	*v;
	char	**argv;

	v = ft_vec_new();
	ASSERT_NOT_NULL(v);
	ft_vec_push(v, dup_word("ls"));
	ft_vec_push(v, dup_word("-la"));
	argv = (char **)ft_vec_to_array(v);
	ASSERT_NOT_NULL(argv);
	ASSERT_STRV(((const char *[]){"ls", "-la", NULL}), argv);
	ft_test_free_strv(argv);
}

TEST(to_array_on_an_empty_vector_is_a_lone_null)
{
	t_vec	*v;
	void	**arr;

	v = ft_vec_new();
	ASSERT_NOT_NULL(v);
	arr = ft_vec_to_array(v);
	ASSERT_NOT_NULL(arr);
	ASSERT_NULL(arr[0]);
	free(arr);
}

TEST(free_with_a_deleter_releases_the_items)
{
	t_vec	*v;

	v = ft_vec_new();
	ASSERT_NOT_NULL(v);
	ft_vec_push(v, dup_word("one"));
	ft_vec_push(v, dup_word("two"));
	ft_vec_free(v, free);
}

TEST(free_with_a_deleter_tolerates_null_items)
{
	t_vec	*v;

	v = ft_vec_new();
	ASSERT_NOT_NULL(v);
	ft_vec_push(v, dup_word("one"));
	ft_vec_push(v, NULL);
	ft_vec_free(v, free);
}

TEST(free_of_null_is_safe)
{
	ft_vec_free(NULL, free);
}

TEST(reserve_preallocates_without_changing_length)
{
	t_vec	*v;
	int		a;

	a = 1;
	v = ft_vec_new();
	ASSERT_NOT_NULL(v);
	ASSERT_INT(0, ft_vec_reserve(v, 256));
	ASSERT_SIZE(0, v->len);
	ASSERT(v->cap >= 256);
	ASSERT_INT(0, ft_vec_push(v, &a));
	ASSERT_PTR(&a, ft_vec_get(v, 0));
	ft_vec_free(v, NULL);
}

int	main(void)
{
	RUN(new_starts_empty);
	RUN(push_then_get_round_trips_pointers);
	RUN(get_out_of_range_returns_null);
	RUN(pushing_a_null_item_is_allowed);
	RUN(growth_across_many_pushes_keeps_every_element);
	RUN(to_array_is_null_terminated_and_hands_over_the_items);
	RUN(to_array_on_an_empty_vector_is_a_lone_null);
	RUN(free_with_a_deleter_releases_the_items);
	RUN(free_with_a_deleter_tolerates_null_items);
	RUN(free_of_null_is_safe);
	RUN(reserve_preallocates_without_changing_length);
	return (ft_test_summary());
}

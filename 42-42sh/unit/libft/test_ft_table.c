/* SUBJECT: t_table t_table_entry ft_table_new ft_table_set ft_table_get ft_table_unset ft_table_free */
/* LIBFT_42SH.md §3.6 — string-keyed association array. One type, four
 * consumers: B1 shell variables, E4 aliases, E5 the PATH cache, F6 the
 * function table. A bug here shows up in all four. */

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
	t_table	*t;

	t = ft_table_new();
	ASSERT_NOT_NULL(t);
	ASSERT_SIZE(0, t->len);
	ASSERT_NULL(ft_table_get(t, "anything"));
	ft_table_free(t, NULL);
}

TEST(set_then_get_round_trips)
{
	t_table	*t;
	int		v;

	v = 7;
	t = ft_table_new();
	ASSERT_NOT_NULL(t);
	ASSERT_INT(0, ft_table_set(t, "HOME", &v));
	ASSERT_PTR(&v, ft_table_get(t, "HOME"));
	ft_table_free(t, NULL);
}

TEST(get_of_a_missing_key_is_null)
{
	t_table	*t;
	int		v;

	v = 7;
	t = ft_table_new();
	ASSERT_NOT_NULL(t);
	ft_table_set(t, "HOME", &v);
	ASSERT_NULL(ft_table_get(t, "HOM"));
	ASSERT_NULL(ft_table_get(t, "HOMES"));
	ASSERT_NULL(ft_table_get(t, ""));
	ft_table_free(t, NULL);
}

/* The lookup must be a whole-key comparison, not a prefix one. `$PATH` and
 * `$PATH_EXTRA` are different variables and a strncmp-with-the-wrong-length
 * here is the classic way to conflate them. */
TEST(lookup_matches_whole_keys_only)
{
	t_table	*t;
	int		a;
	int		b;

	a = 1;
	b = 2;
	t = ft_table_new();
	ASSERT_NOT_NULL(t);
	ft_table_set(t, "PATH", &a);
	ft_table_set(t, "PATH_EXTRA", &b);
	ASSERT_PTR(&a, ft_table_get(t, "PATH"));
	ASSERT_PTR(&b, ft_table_get(t, "PATH_EXTRA"));
	ft_table_free(t, NULL);
}

/* The table owns its keys. Call sites pass a slice of the command line that
 * is about to be freed or reused, so a stored `char *key` aliasing the
 * caller's buffer is a use-after-free waiting to happen. */
TEST(set_copies_the_key)
{
	t_table	*t;
	char	key[8];
	int		v;

	v = 3;
	memcpy(key, "FOO", 4);
	t = ft_table_new();
	ASSERT_NOT_NULL(t);
	ft_table_set(t, key, &v);
	memcpy(key, "BAR", 4);
	ASSERT_PTR(&v, ft_table_get(t, "FOO"));
	ASSERT_NULL(ft_table_get(t, "BAR"));
	ft_table_free(t, NULL);
}

TEST(set_on_an_existing_key_overwrites_rather_than_duplicates)
{
	t_table	*t;
	int		a;
	int		b;

	a = 1;
	b = 2;
	t = ft_table_new();
	ASSERT_NOT_NULL(t);
	ASSERT_INT(0, ft_table_set(t, "TERM", &a));
	ASSERT_INT(0, ft_table_set(t, "TERM", &b));
	ASSERT_SIZE(1, t->len);
	ASSERT_PTR(&b, ft_table_get(t, "TERM"));
	ft_table_free(t, NULL);
}

TEST(unset_removes_the_entry)
{
	t_table	*t;
	int		a;

	a = 1;
	t = ft_table_new();
	ASSERT_NOT_NULL(t);
	ft_table_set(t, "TMPDIR", &a);
	ft_table_unset(t, "TMPDIR");
	ASSERT_NULL(ft_table_get(t, "TMPDIR"));
	ASSERT_SIZE(0, t->len);
	ft_table_free(t, NULL);
}

/* `unset FOO` and `unalias FOO` both need to know whether anything was
 * actually removed, so the two outcomes must be distinguishable. Which value
 * means which is your choice; that they differ is not. */
TEST(unset_reports_whether_the_key_was_present)
{
	t_table	*t;
	int		a;
	int		present;
	int		absent;

	a = 1;
	t = ft_table_new();
	ASSERT_NOT_NULL(t);
	ft_table_set(t, "GONE", &a);
	present = ft_table_unset(t, "GONE");
	absent = ft_table_unset(t, "NEVER_THERE");
	ASSERT_MSG(present != absent,
		"ft_table_unset must distinguish removed-something from removed-nothing");
	ft_table_free(t, NULL);
}

TEST(unset_of_a_missing_key_leaves_the_table_intact)
{
	t_table	*t;
	int		a;

	a = 1;
	t = ft_table_new();
	ASSERT_NOT_NULL(t);
	ft_table_set(t, "KEEP", &a);
	ft_table_unset(t, "NOPE");
	ASSERT_SIZE(1, t->len);
	ASSERT_PTR(&a, ft_table_get(t, "KEEP"));
	ft_table_free(t, NULL);
}

/* Removing from the middle must not drop or duplicate neighbours — whether
 * you compact by shifting or by swapping with the last entry. */
TEST(unset_from_the_middle_keeps_every_other_entry_reachable)
{
	t_table	*t;
	int		vals[6];
	size_t	i;
	char	key[8];

	t = ft_table_new();
	ASSERT_NOT_NULL(t);
	i = 0;
	while (i < 6)
	{
		vals[i] = (int)i;
		snprintf(key, sizeof(key), "K%zu", i);
		ft_table_set(t, key, &vals[i]);
		i++;
	}
	ft_table_unset(t, "K2");
	ft_table_unset(t, "K3");
	ASSERT_SIZE(4, t->len);
	ASSERT_PTR(&vals[0], ft_table_get(t, "K0"));
	ASSERT_PTR(&vals[1], ft_table_get(t, "K1"));
	ASSERT_NULL(ft_table_get(t, "K2"));
	ASSERT_NULL(ft_table_get(t, "K3"));
	ASSERT_PTR(&vals[4], ft_table_get(t, "K4"));
	ASSERT_PTR(&vals[5], ft_table_get(t, "K5"));
	ft_table_free(t, NULL);
}

TEST(reinsertion_after_unset_works)
{
	t_table	*t;
	int		a;
	int		b;

	a = 1;
	b = 2;
	t = ft_table_new();
	ASSERT_NOT_NULL(t);
	ft_table_set(t, "X", &a);
	ft_table_unset(t, "X");
	ASSERT_INT(0, ft_table_set(t, "X", &b));
	ASSERT_PTR(&b, ft_table_get(t, "X"));
	ASSERT_SIZE(1, t->len);
	ft_table_free(t, NULL);
}

TEST(many_entries_survive_growth)
{
	t_table	*t;
	size_t	i;
	char	key[16];
	long	*slot;

	t = ft_table_new();
	ASSERT_NOT_NULL(t);
	i = 0;
	while (i < 500)
	{
		slot = malloc(sizeof(long));
		if (slot == NULL)
			break ;
		*slot = (long)i;
		snprintf(key, sizeof(key), "VAR_%zu", i);
		if (ft_table_set(t, key, slot) != 0)
		{
			free(slot);
			break ;
		}
		i++;
	}
	ASSERT_SIZE(500, t->len);
	i = 0;
	while (i < 500)
	{
		snprintf(key, sizeof(key), "VAR_%zu", i);
		slot = ft_table_get(t, key);
		if (slot == NULL || *slot != (long)i)
		{
			ft_table_free(t, free);
			ASSERT_MSG(0, "entry lost or corrupted during table growth");
		}
		i++;
	}
	ft_table_free(t, free);
}

TEST(free_with_a_deleter_releases_values)
{
	t_table	*t;

	t = ft_table_new();
	ASSERT_NOT_NULL(t);
	ft_table_set(t, "A", dup_word("alpha"));
	ft_table_set(t, "B", dup_word("beta"));
	ft_table_free(t, free);
}

TEST(free_of_null_is_safe)
{
	ft_table_free(NULL, free);
}

int	main(void)
{
	RUN(new_starts_empty);
	RUN(set_then_get_round_trips);
	RUN(get_of_a_missing_key_is_null);
	RUN(lookup_matches_whole_keys_only);
	RUN(set_copies_the_key);
	RUN(set_on_an_existing_key_overwrites_rather_than_duplicates);
	RUN(unset_removes_the_entry);
	RUN(unset_reports_whether_the_key_was_present);
	RUN(unset_of_a_missing_key_leaves_the_table_intact);
	RUN(unset_from_the_middle_keeps_every_other_entry_reachable);
	RUN(reinsertion_after_unset_works);
	RUN(many_entries_survive_growth);
	RUN(free_with_a_deleter_releases_values);
	RUN(free_of_null_is_safe);
	return (ft_test_summary());
}

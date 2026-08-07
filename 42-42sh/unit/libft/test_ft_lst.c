/* SUBJECT: t_list ft_lstnew ft_lstadd_front ft_lstadd_back ft_lstsize ft_lstlast ft_lstdelone ft_lstclear ft_lstiter ft_lstmap */
/* LIBFT_42SH.md §2 — C has no built-in linked list, and list shape beats
 * array shape for history entries and (if you don't want array-with-holes)
 * the D1 job list. */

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

TEST(new_holds_the_content_and_terminates_the_list)
{
	t_list	*n;
	int		v;

	v = 5;
	n = ft_lstnew(&v);
	ASSERT_NOT_NULL(n);
	ASSERT_PTR(&v, n->content);
	ASSERT_NULL(n->next);
	free(n);
}

TEST(new_accepts_null_content)
{
	t_list	*n;

	n = ft_lstnew(NULL);
	ASSERT_NOT_NULL(n);
	ASSERT_NULL(n->content);
	free(n);
}

TEST(add_front_prepends)
{
	t_list	*lst;
	int		a;
	int		b;

	a = 1;
	b = 2;
	lst = NULL;
	ft_lstadd_front(&lst, ft_lstnew(&a));
	ft_lstadd_front(&lst, ft_lstnew(&b));
	ASSERT_NOT_NULL(lst);
	ASSERT_PTR(&b, lst->content);
	ASSERT_PTR(&a, lst->next->content);
	ASSERT_INT(2, ft_lstsize(lst));
	ft_lstclear(&lst, NULL);
}

TEST(add_back_appends)
{
	t_list	*lst;
	int		a;
	int		b;

	a = 1;
	b = 2;
	lst = NULL;
	ft_lstadd_back(&lst, ft_lstnew(&a));
	ft_lstadd_back(&lst, ft_lstnew(&b));
	ASSERT_NOT_NULL(lst);
	ASSERT_PTR(&a, lst->content);
	ASSERT_PTR(&b, lst->next->content);
	ASSERT_NULL(lst->next->next);
	ft_lstclear(&lst, NULL);
}

TEST(add_back_onto_an_empty_list_sets_the_head)
{
	t_list	*lst;
	int		a;

	a = 1;
	lst = NULL;
	ft_lstadd_back(&lst, ft_lstnew(&a));
	ASSERT_NOT_NULL(lst);
	ASSERT_PTR(&a, lst->content);
	ft_lstclear(&lst, NULL);
}

TEST(size_of_an_empty_list_is_zero)
{
	ASSERT_INT(0, ft_lstsize(NULL));
}

TEST(last_of_an_empty_list_is_null)
{
	ASSERT_NULL(ft_lstlast(NULL));
}

TEST(last_returns_the_tail)
{
	t_list	*lst;
	int		a;
	int		b;
	int		c;

	a = 1;
	b = 2;
	c = 3;
	lst = NULL;
	ft_lstadd_back(&lst, ft_lstnew(&a));
	ft_lstadd_back(&lst, ft_lstnew(&b));
	ft_lstadd_back(&lst, ft_lstnew(&c));
	ASSERT_PTR(&c, ft_lstlast(lst)->content);
	ASSERT_INT(3, ft_lstsize(lst));
	ft_lstclear(&lst, NULL);
}

/* delone frees the node and its content but must NOT follow ->next: the
 * caller has already relinked around it. */
TEST(delone_frees_one_node_without_touching_the_rest)
{
	t_list	*lst;
	t_list	*victim;

	lst = ft_lstnew(dup_word("head"));
	ASSERT_NOT_NULL(lst);
	victim = ft_lstnew(dup_word("victim"));
	ASSERT_NOT_NULL(victim);
	lst->next = victim;
	victim->next = ft_lstnew(dup_word("tail"));
	lst->next = victim->next;
	victim->next = NULL;
	ft_lstdelone(victim, free);
	ASSERT_INT(2, ft_lstsize(lst));
	ASSERT_STR("tail", (char *)lst->next->content);
	ft_lstclear(&lst, free);
}

TEST(clear_empties_the_list_and_nulls_the_head)
{
	t_list	*lst;

	lst = NULL;
	ft_lstadd_back(&lst, ft_lstnew(dup_word("a")));
	ft_lstadd_back(&lst, ft_lstnew(dup_word("b")));
	ft_lstadd_back(&lst, ft_lstnew(dup_word("c")));
	ft_lstclear(&lst, free);
	ASSERT_NULL(lst);
	ASSERT_INT(0, ft_lstsize(lst));
}

TEST(clear_of_an_empty_list_is_safe)
{
	t_list	*lst;

	lst = NULL;
	ft_lstclear(&lst, free);
	ASSERT_NULL(lst);
}

static int	g_iter_count;

static void	count_visit(void *content)
{
	(void)content;
	g_iter_count++;
}

static void	append_bang(void *content)
{
	char	*s;

	s = content;
	s[strlen(s) - 1] = '!';
}

TEST(iter_visits_every_node)
{
	t_list	*lst;

	lst = NULL;
	ft_lstadd_back(&lst, ft_lstnew(dup_word("a")));
	ft_lstadd_back(&lst, ft_lstnew(dup_word("b")));
	g_iter_count = 0;
	ft_lstiter(lst, count_visit);
	ASSERT_INT(2, g_iter_count);
	ft_lstclear(&lst, free);
}

TEST(iter_can_modify_content_in_place)
{
	t_list	*lst;

	lst = ft_lstnew(dup_word("ab"));
	ASSERT_NOT_NULL(lst);
	ft_lstiter(lst, append_bang);
	ASSERT_STR("a!", (char *)lst->content);
	ft_lstclear(&lst, free);
}

TEST(iter_on_an_empty_list_is_safe)
{
	g_iter_count = 0;
	ft_lstiter(NULL, count_visit);
	ASSERT_INT(0, g_iter_count);
}

static void	*to_upper_copy(void *content)
{
	char	*src;
	char	*out;
	size_t	i;

	src = content;
	out = dup_word(src);
	if (out == NULL)
		return (NULL);
	i = 0;
	while (out[i] != '\0')
	{
		if (out[i] >= 'a' && out[i] <= 'z')
			out[i] = (char)(out[i] - 32);
		i++;
	}
	return (out);
}

TEST(map_builds_a_new_list_leaving_the_original_alone)
{
	t_list	*lst;
	t_list	*mapped;

	lst = NULL;
	ft_lstadd_back(&lst, ft_lstnew(dup_word("ab")));
	ft_lstadd_back(&lst, ft_lstnew(dup_word("cd")));
	mapped = ft_lstmap(lst, to_upper_copy, free);
	ASSERT_NOT_NULL(mapped);
	ASSERT_INT(2, ft_lstsize(mapped));
	ASSERT_STR("AB", (char *)mapped->content);
	ASSERT_STR("CD", (char *)mapped->next->content);
	ASSERT_STR("ab", (char *)lst->content);
	ft_lstclear(&mapped, free);
	ft_lstclear(&lst, free);
}

TEST(map_of_an_empty_list_is_null)
{
	ASSERT_NULL(ft_lstmap(NULL, to_upper_copy, free));
}

int	main(void)
{
	RUN(new_holds_the_content_and_terminates_the_list);
	RUN(new_accepts_null_content);
	RUN(add_front_prepends);
	RUN(add_back_appends);
	RUN(add_back_onto_an_empty_list_sets_the_head);
	RUN(size_of_an_empty_list_is_zero);
	RUN(last_of_an_empty_list_is_null);
	RUN(last_returns_the_tail);
	RUN(delone_frees_one_node_without_touching_the_rest);
	RUN(clear_empties_the_list_and_nulls_the_head);
	RUN(clear_of_an_empty_list_is_safe);
	RUN(iter_visits_every_node);
	RUN(iter_can_modify_content_in_place);
	RUN(iter_on_an_empty_list_is_safe);
	RUN(map_builds_a_new_list_leaving_the_original_alone);
	RUN(map_of_an_empty_list_is_null);
	return (ft_test_summary());
}

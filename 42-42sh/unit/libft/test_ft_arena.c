/* SUBJECT: t_arena ft_arena_new ft_arena_alloc ft_arena_strdup ft_arena_reset ft_arena_free */
/* LIBFT_42SH.md §8.1 — bump allocator for per-line data. The REPL's
 * allocation lifetime is perfect for this: every token, AST node and
 * intermediate expansion string dies when the line finishes, so
 * ft_arena_reset() at the top of the loop reclaims everything whether the
 * line parsed cleanly, hit a syntax error, or bailed mid-expansion.
 *
 * The caveat the spec is emphatic about — arena is for per-line temporaries
 * ONLY; shell variables, aliases, functions, the job table and history stay
 * on the regular heap — is a design rule, not something a unit test can
 * check. Run the integration suite under valgrind for that half. */

#include "ft_test.h"
#include "api/libft_api.h"

#include <stdint.h>

TEST(alloc_returns_usable_distinct_memory)
{
	t_arena	*a;
	char	*p;
	char	*q;

	a = ft_arena_new(1024);
	ASSERT_NOT_NULL(a);
	p = ft_arena_alloc(a, 16);
	q = ft_arena_alloc(a, 16);
	ASSERT_NOT_NULL(p);
	ASSERT_NOT_NULL(q);
	ASSERT(p != q);
	memset(p, 'a', 16);
	memset(q, 'b', 16);
	ASSERT_INT('a', p[0]);
	ASSERT_INT('a', p[15]);
	ASSERT_INT('b', q[0]);
	ft_arena_free(a);
}

/* Allocations must be aligned enough for any type — the AST nodes going in
 * here contain pointers, and an unaligned struct write is a SIGBUS on
 * anything stricter than x86. */
TEST(allocations_are_suitably_aligned)
{
	t_arena	*a;
	size_t	i;
	void	*p;

	a = ft_arena_new(1024);
	ASSERT_NOT_NULL(a);
	i = 0;
	while (i < 16)
	{
		ft_arena_alloc(a, 1);
		p = ft_arena_alloc(a, sizeof(void *));
		if (p == NULL || ((uintptr_t)p % sizeof(void *)) != 0)
		{
			ft_arena_free(a);
			ASSERT_MSG(0, "arena allocation is not pointer-aligned");
		}
		i++;
	}
	ft_arena_free(a);
}

TEST(earlier_allocations_stay_valid_after_later_ones)
{
	t_arena	*a;
	char	*first;
	size_t	i;

	a = ft_arena_new(64);
	ASSERT_NOT_NULL(a);
	first = ft_arena_alloc(a, 8);
	ASSERT_NOT_NULL(first);
	memcpy(first, "keepme", 7);
	i = 0;
	while (i < 500)
	{
		ASSERT_NOT_NULL(ft_arena_alloc(a, 32));
		i++;
	}
	ASSERT_STR("keepme", first);
	ft_arena_free(a);
}

/* A single allocation larger than block_size must still work — a heredoc
 * body or a pasted command line will blow past any default block size. */
TEST(an_allocation_larger_than_the_block_size_succeeds)
{
	t_arena	*a;
	char	*p;

	a = ft_arena_new(64);
	ASSERT_NOT_NULL(a);
	p = ft_arena_alloc(a, 100000);
	ASSERT_NOT_NULL(p);
	memset(p, 'z', 100000);
	ASSERT_INT('z', p[99999]);
	ft_arena_free(a);
}

TEST(zero_sized_allocation_does_not_crash)
{
	t_arena	*a;

	a = ft_arena_new(1024);
	ASSERT_NOT_NULL(a);
	ft_arena_alloc(a, 0);
	ASSERT_NOT_NULL(ft_arena_alloc(a, 8));
	ft_arena_free(a);
}

TEST(strdup_copies_into_the_arena)
{
	t_arena	*a;
	char	src[8];
	char	*got;

	memcpy(src, "hello", 6);
	a = ft_arena_new(1024);
	ASSERT_NOT_NULL(a);
	got = ft_arena_strdup(a, src);
	ASSERT_NOT_NULL(got);
	ASSERT_STR("hello", got);
	ASSERT_MSG(got != src, "ft_arena_strdup must copy, not alias");
	src[0] = 'X';
	ASSERT_STR("hello", got);
	ft_arena_free(a);
}

TEST(strdup_of_an_empty_string_works)
{
	t_arena	*a;
	char	*got;

	a = ft_arena_new(1024);
	ASSERT_NOT_NULL(a);
	got = ft_arena_strdup(a, "");
	ASSERT_NOT_NULL(got);
	ASSERT_STR("", got);
	ft_arena_free(a);
}

/* reset rewinds; it must not free the blocks back to the system, or the
 * per-line loop pays a malloc storm on every line. New allocations after a
 * reset must still be handed out. */
TEST(reset_makes_the_arena_reusable)
{
	t_arena	*a;
	char	*p;
	size_t	i;

	a = ft_arena_new(256);
	ASSERT_NOT_NULL(a);
	i = 0;
	while (i < 100)
	{
		p = ft_arena_alloc(a, 64);
		ASSERT_NOT_NULL(p);
		memset(p, 'x', 64);
		i++;
	}
	ft_arena_reset(a);
	i = 0;
	while (i < 100)
	{
		p = ft_arena_alloc(a, 64);
		if (p == NULL)
		{
			ft_arena_free(a);
			ASSERT_MSG(0, "allocation failed after reset");
		}
		memset(p, 'y', 64);
		i++;
	}
	ft_arena_free(a);
}

/* The REPL shape: reset once per line, thousands of lines, no growth. Run
 * this under --valgrind; a reset that leaks blocks shows up here. */
TEST(many_reset_cycles_do_not_leak)
{
	t_arena	*a;
	size_t	line;
	size_t	i;

	a = ft_arena_new(4096);
	ASSERT_NOT_NULL(a);
	line = 0;
	while (line < 200)
	{
		i = 0;
		while (i < 50)
		{
			ASSERT_NOT_NULL(ft_arena_alloc(a, 40));
			ASSERT_NOT_NULL(ft_arena_strdup(a, "some token text"));
			i++;
		}
		ft_arena_reset(a);
		line++;
	}
	ft_arena_free(a);
}

TEST(reset_on_a_fresh_arena_is_safe)
{
	t_arena	*a;

	a = ft_arena_new(1024);
	ASSERT_NOT_NULL(a);
	ft_arena_reset(a);
	ft_arena_reset(a);
	ASSERT_NOT_NULL(ft_arena_alloc(a, 8));
	ft_arena_free(a);
}

TEST(free_of_null_is_safe)
{
	ft_arena_free(NULL);
}

int	main(void)
{
	RUN(alloc_returns_usable_distinct_memory);
	RUN(allocations_are_suitably_aligned);
	RUN(earlier_allocations_stay_valid_after_later_ones);
	RUN(an_allocation_larger_than_the_block_size_succeeds);
	RUN(zero_sized_allocation_does_not_crash);
	RUN(strdup_copies_into_the_arena);
	RUN(strdup_of_an_empty_string_works);
	RUN(reset_makes_the_arena_reusable);
	RUN(many_reset_cycles_do_not_leak);
	RUN(reset_on_a_fresh_arena_is_safe);
	RUN(free_of_null_is_safe);
	return (ft_test_summary());
}

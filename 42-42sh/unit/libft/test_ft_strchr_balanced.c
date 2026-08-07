/* SUBJECT: ft_strchr_balanced */
/* LIBFT_42SH.md §3.4 — find the closing delimiter that matches an already
 * consumed opening one, skipping nested pairs. `s` points just PAST the
 * opening delimiter. strchr breaks the moment expansions nest, which is the
 * whole reason this exists: ${foo:-$(echo ${bar})}. */

#include "ft_test.h"
#include "api/libft_api.h"

TEST(finds_the_close_when_nothing_nests)
{
	const char	*s = "foo}rest";
	char		*got;

	got = ft_strchr_balanced(s, '{', '}');
	ASSERT_PTR(s + 3, got);
	ASSERT_INT('}', *got);
}

TEST(an_immediate_close_is_found_at_offset_zero)
{
	const char	*s = "}tail";
	char		*got;

	got = ft_strchr_balanced(s, '{', '}');
	ASSERT_PTR(s, got);
}

/* The case from the spec: the first '}' belongs to the inner ${bar}. */
TEST(skips_one_level_of_nesting)
{
	const char	*s = "foo:-${bar}}tail";
	char		*got;

	got = ft_strchr_balanced(s, '{', '}');
	ASSERT_PTR(s + 11, got);
	ASSERT_STR("}tail", got);
}

TEST(skips_several_levels_of_nesting)
{
	const char	*s = "a{b{c}d}e}tail";
	char		*got;

	got = ft_strchr_balanced(s, '{', '}');
	ASSERT_STR("}tail", got);
}

TEST(skips_sibling_nested_pairs)
{
	const char	*s = "{a}{b}{c}}tail";
	char		*got;

	got = ft_strchr_balanced(s, '{', '}');
	ASSERT_STR("}tail", got);
}

TEST(works_for_parentheses_too)
{
	const char	*s = "echo $(date +%s))tail";
	char		*got;

	got = ft_strchr_balanced(s, '(', ')');
	ASSERT_STR(")tail", got);
}

/* $(( x )) — the arithmetic-expansion case, where the inner pair must be
 * consumed before the outer close is accepted. */
TEST(handles_the_arithmetic_double_paren_shape)
{
	const char	*s = "(1 + 2))";
	char		*got;

	got = ft_strchr_balanced(s, '(', ')');
	ASSERT_PTR(s + 7, got);
	ASSERT_STR(")", got);
}

TEST(unbalanced_input_returns_null)
{
	ASSERT_NULL(ft_strchr_balanced("foo${bar}", '{', '}'));
	ASSERT_NULL(ft_strchr_balanced("", '{', '}'));
	ASSERT_NULL(ft_strchr_balanced("no delimiters here", '{', '}'));
}

/* Unterminated is how the tokenizer learns it needs more input, so it must
 * be NULL rather than a pointer at the NUL terminator. */
TEST(one_missing_close_at_the_end_returns_null)
{
	ASSERT_NULL(ft_strchr_balanced("a{b}", '{', '}'));
}

int	main(void)
{
	RUN(finds_the_close_when_nothing_nests);
	RUN(an_immediate_close_is_found_at_offset_zero);
	RUN(skips_one_level_of_nesting);
	RUN(skips_several_levels_of_nesting);
	RUN(skips_sibling_nested_pairs);
	RUN(works_for_parentheses_too);
	RUN(handles_the_arithmetic_double_paren_shape);
	RUN(unbalanced_input_returns_null);
	RUN(one_missing_close_at_the_end_returns_null);
	return (ft_test_summary());
}

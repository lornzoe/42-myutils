/* SUBJECT: ft_add_ovf ft_sub_ovf ft_mul_ovf */
/* LIBFT_42SH.md §4.8 — checked arithmetic for B7's $(()). Signed overflow is
 * UB, and at -O2 the compiler is entitled to assume it can't happen; these
 * wrappers are where the policy lives so $((...)) can report an error instead.
 * Cheap insurance for the evaluator who types $((9223372036854775807 + 1)).
 *
 * Convention under test: return 0 on success (with *out written), non-zero
 * on overflow. On overflow *out is not required to hold anything meaningful,
 * so the tests never read it. */

#include "ft_test.h"
#include "api/libft_api.h"

#include <limits.h>

TEST(add_computes_ordinary_sums)
{
	long	out;

	out = 0;
	ASSERT_INT(0, ft_add_ovf(2, 3, &out));
	ASSERT_INT(5, out);
	ASSERT_INT(0, ft_add_ovf(-7, 3, &out));
	ASSERT_INT(-4, out);
	ASSERT_INT(0, ft_add_ovf(0, 0, &out));
	ASSERT_INT(0, out);
}

TEST(add_at_the_boundary_without_crossing_it_succeeds)
{
	long	out;

	out = 0;
	ASSERT_INT(0, ft_add_ovf(LONG_MAX - 1, 1, &out));
	ASSERT_INT(LONG_MAX, out);
	ASSERT_INT(0, ft_add_ovf(LONG_MIN + 1, -1, &out));
	ASSERT_INT(LONG_MIN, out);
}

TEST(add_overflow_is_reported)
{
	long	out;

	ASSERT(ft_add_ovf(LONG_MAX, 1, &out) != 0);
	ASSERT(ft_add_ovf(1, LONG_MAX, &out) != 0);
	ASSERT(ft_add_ovf(LONG_MAX, LONG_MAX, &out) != 0);
}

TEST(add_underflow_is_reported)
{
	long	out;

	ASSERT(ft_add_ovf(LONG_MIN, -1, &out) != 0);
	ASSERT(ft_add_ovf(-1, LONG_MIN, &out) != 0);
	ASSERT(ft_add_ovf(LONG_MIN, LONG_MIN, &out) != 0);
}

TEST(sub_computes_ordinary_differences)
{
	long	out;

	out = 0;
	ASSERT_INT(0, ft_sub_ovf(10, 3, &out));
	ASSERT_INT(7, out);
	ASSERT_INT(0, ft_sub_ovf(3, 10, &out));
	ASSERT_INT(-7, out);
	ASSERT_INT(0, ft_sub_ovf(LONG_MAX, LONG_MAX, &out));
	ASSERT_INT(0, out);
}

TEST(sub_overflow_is_reported)
{
	long	out;

	ASSERT(ft_sub_ovf(LONG_MIN, 1, &out) != 0);
	ASSERT(ft_sub_ovf(LONG_MAX, -1, &out) != 0);
	ASSERT(ft_sub_ovf(0, LONG_MIN, &out) != 0);
}

TEST(mul_computes_ordinary_products)
{
	long	out;

	out = 0;
	ASSERT_INT(0, ft_mul_ovf(6, 7, &out));
	ASSERT_INT(42, out);
	ASSERT_INT(0, ft_mul_ovf(-6, 7, &out));
	ASSERT_INT(-42, out);
	ASSERT_INT(0, ft_mul_ovf(0, LONG_MAX, &out));
	ASSERT_INT(0, out);
	ASSERT_INT(0, ft_mul_ovf(1, LONG_MIN, &out));
	ASSERT_INT(LONG_MIN, out);
}

TEST(mul_overflow_is_reported)
{
	long	out;

	ASSERT(ft_mul_ovf(LONG_MAX, 2, &out) != 0);
	ASSERT(ft_mul_ovf(2, LONG_MAX, &out) != 0);
	ASSERT(ft_mul_ovf(LONG_MIN, 2, &out) != 0);
	ASSERT(ft_mul_ovf(LONG_MAX / 2 + 1, 2, &out) != 0);
}

/* The one multiplication that looks harmless and isn't: negating LONG_MIN. */
TEST(mul_of_long_min_by_minus_one_is_reported)
{
	long	out;

	ASSERT(ft_mul_ovf(LONG_MIN, -1, &out) != 0);
	ASSERT(ft_mul_ovf(-1, LONG_MIN, &out) != 0);
}

TEST(mul_by_minus_one_is_otherwise_fine)
{
	long	out;

	out = 0;
	ASSERT_INT(0, ft_mul_ovf(LONG_MAX, -1, &out));
	ASSERT_INT(-LONG_MAX, out);
}

/* Build this file with -fsanitize=undefined (or run the suite that way) and
 * these calls are what catches a wrapper that overflows before it checks. */
TEST(the_checks_themselves_do_not_overflow)
{
	long	out;
	long	pairs[6][2];
	size_t	i;

	pairs[0][0] = LONG_MAX; pairs[0][1] = LONG_MAX;
	pairs[1][0] = LONG_MIN; pairs[1][1] = LONG_MIN;
	pairs[2][0] = LONG_MAX; pairs[2][1] = LONG_MIN;
	pairs[3][0] = LONG_MIN; pairs[3][1] = LONG_MAX;
	pairs[4][0] = LONG_MAX / 2; pairs[4][1] = 3;
	pairs[5][0] = -1; pairs[5][1] = LONG_MIN;
	i = 0;
	while (i < 6)
	{
		ft_add_ovf(pairs[i][0], pairs[i][1], &out);
		ft_sub_ovf(pairs[i][0], pairs[i][1], &out);
		ft_mul_ovf(pairs[i][0], pairs[i][1], &out);
		i++;
	}
}

int	main(void)
{
	RUN(add_computes_ordinary_sums);
	RUN(add_at_the_boundary_without_crossing_it_succeeds);
	RUN(add_overflow_is_reported);
	RUN(add_underflow_is_reported);
	RUN(sub_computes_ordinary_differences);
	RUN(sub_overflow_is_reported);
	RUN(mul_computes_ordinary_products);
	RUN(mul_overflow_is_reported);
	RUN(mul_of_long_min_by_minus_one_is_reported);
	RUN(mul_by_minus_one_is_otherwise_fine);
	RUN(the_checks_themselves_do_not_overflow);
	return (ft_test_summary());
}

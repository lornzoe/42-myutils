/* SUBJECT: ft_getflags */
/* LIBFT_42SH.md §4.7 — the option parser shared by cd -L/-P, pwd -L/-P,
 * echo -e, export -p, unset -v/-f, set, read -r, umask, hash -r and fc.
 * Written instead of getopt() because getopt carries global state and the
 * builtins run in-process, re-entrantly via `eval` and `.`.
 *
 * TWO CONVENTIONS THIS FILE HAS TO PICK, both adjustable here:
 *
 * 1. Does argv include the builtin's own name? These tests pass argv already
 *    positioned at the first potential option. If you'd rather pass the whole
 *    argv and have ft_getflags skip argv[0], build with
 *    -DGETFLAGS_SKIPS_ARGV0=1 (add it to SH42_TEST_CFLAGS) and the expected
 *    return indices shift with it.
 *
 * 2. Which bit does each letter get? The tests deliberately never assume.
 *    They check the properties the builtins actually rely on: distinct
 *    letters get distinct bits, grouped parsing ORs the same bits as separate
 *    parsing, and an absent letter contributes nothing. */

#include "ft_test.h"
#include "api/libft_api.h"

#ifndef GETFLAGS_SKIPS_ARGV0
# define GETFLAGS_SKIPS_ARGV0 0
#endif

#if GETFLAGS_SKIPS_ARGV0
# define BASE 1
#else
# define BASE 0
#endif

/* Prepends a command name when the skip-argv0 convention is in force, so
 * every test below can be written in the natural "options first" shape. */
static char	**argv_of(char **v)
{
	static char	*buf[32];
	size_t		i;

	if (!BASE)
		return (v);
	buf[0] = "cmd";
	i = 0;
	while (v[i] != NULL && i + 1 < 31)
	{
		buf[i + 1] = v[i];
		i++;
	}
	buf[i + 1] = NULL;
	return (buf);
}

/* Self-calibrating: asks the implementation which bit it assigns to a
 * letter, rather than hardcoding an encoding. */
static int	bit_for(const char *accepted, const char *opt)
{
	int		flags;
	char	*v[2];

	flags = 0;
	v[0] = (char *)opt;
	v[1] = NULL;
	if (ft_getflags(argv_of(v), accepted, &flags) < 0)
		return (0);
	return (flags);
}

TEST(no_options_leaves_flags_clear_and_points_at_the_first_operand)
{
	int	flags;
	int	rc;

	flags = 0xdead;
	rc = ft_getflags(argv_of((char *[]){"file", NULL}), "LP", &flags);
	ASSERT_INT(BASE + 0, rc);
	ASSERT_INT(0, flags);
}

TEST(an_empty_argv_reports_no_operands)
{
	int	flags;
	int	rc;

	flags = 0xdead;
	rc = ft_getflags(argv_of((char *[]){NULL}), "LP", &flags);
	ASSERT_INT(BASE + 0, rc);
	ASSERT_INT(0, flags);
}

TEST(a_single_option_sets_a_nonzero_flag)
{
	int	flags;
	int	rc;

	flags = 0;
	rc = ft_getflags(argv_of((char *[]){"-L", "dir", NULL}), "LP", &flags);
	ASSERT_INT(BASE + 1, rc);
	ASSERT(flags != 0);
}

TEST(distinct_letters_get_distinct_bits)
{
	int	l;
	int	p;

	l = bit_for("LP", "-L");
	p = bit_for("LP", "-P");
	ASSERT(l != 0);
	ASSERT(p != 0);
	ASSERT_MSG(l != p, "-L and -P must not map to the same flag bit");
	ASSERT_MSG((l & p) == 0, "flag bits must not overlap");
}

TEST(separate_options_accumulate)
{
	int	flags;
	int	rc;

	flags = 0;
	rc = ft_getflags(argv_of((char *[]){"-L", "-P", "x", NULL}), "LP", &flags);
	ASSERT_INT(BASE + 2, rc);
	ASSERT_INT(bit_for("LP", "-L") | bit_for("LP", "-P"), flags);
}

/* `cd -LP` must mean the same as `cd -L -P`. */
TEST(grouped_options_parse_the_same_as_separate_ones)
{
	int	grouped;
	int	rc;

	grouped = 0;
	rc = ft_getflags(argv_of((char *[]){"-LP", "x", NULL}), "LP", &grouped);
	ASSERT_INT(BASE + 1, rc);
	ASSERT_INT(bit_for("LP", "-L") | bit_for("LP", "-P"), grouped);
}

TEST(repeating_an_option_is_idempotent)
{
	int	once;
	int	twice;

	once = 0;
	twice = 0;
	ft_getflags(argv_of((char *[]){"-L", NULL}), "LP", &once);
	ft_getflags(argv_of((char *[]){"-L", "-L", "-LL", NULL}), "LP", &twice);
	ASSERT_INT(once, twice);
}

TEST(parsing_stops_at_the_first_operand)
{
	int	flags;
	int	rc;

	flags = 0;
	rc = ft_getflags(argv_of((char *[]){"-L", "file", "-P", NULL}), "LP", &flags);
	ASSERT_INT(BASE + 1, rc);
	ASSERT_INT(bit_for("LP", "-L"), flags);
}

/* POSIX Utility Syntax Guideline 10: -- ends option parsing, and is itself
 * consumed. `unset -- -v` unsets the variable named "-v". */
TEST(double_dash_ends_options_and_is_consumed)
{
	int	flags;
	int	rc;

	flags = 0;
	rc = ft_getflags(argv_of((char *[]){"-L", "--", "-P", NULL}), "LP", &flags);
	ASSERT_INT(BASE + 2, rc);
	ASSERT_INT(bit_for("LP", "-L"), flags);
}

TEST(double_dash_with_nothing_after_it_is_still_consumed)
{
	int	flags;
	int	rc;

	flags = 0;
	rc = ft_getflags(argv_of((char *[]){"--", NULL}), "LP", &flags);
	ASSERT_INT(BASE + 1, rc);
	ASSERT_INT(0, flags);
}

/* A lone "-" is an operand, not an option — this is exactly `cd -`, which
 * B5 puts back in scope after minishell explicitly excluded it. */
TEST(a_lone_dash_is_an_operand)
{
	int	flags;
	int	rc;

	flags = 0;
	rc = ft_getflags(argv_of((char *[]){"-", NULL}), "LP", &flags);
	ASSERT_INT(BASE + 0, rc);
	ASSERT_INT(0, flags);
}

TEST(an_unaccepted_letter_is_an_error)
{
	int	flags;

	flags = 0;
	ASSERT_INT(-1, ft_getflags(argv_of((char *[]){"-Z", NULL}), "LP", &flags));
}

TEST(an_unaccepted_letter_inside_a_group_is_an_error)
{
	int	flags;

	flags = 0;
	ASSERT_INT(-1, ft_getflags(argv_of((char *[]){"-LZP", NULL}), "LP", &flags));
}

TEST(an_error_after_a_valid_option_is_still_an_error)
{
	int	flags;

	flags = 0;
	ASSERT_INT(-1, ft_getflags(argv_of((char *[]){"-L", "-Z", NULL}), "LP", &flags));
}

/* echo's option is a single letter but the builtin set spans several
 * accepted strings — make sure a one-letter accepted set behaves. */
TEST(a_one_letter_accepted_set_works)
{
	int	flags;
	int	rc;

	flags = 0;
	rc = ft_getflags(argv_of((char *[]){"-r", "name", NULL}), "r", &flags);
	ASSERT_INT(BASE + 1, rc);
	ASSERT(flags != 0);
}

TEST(an_empty_accepted_set_rejects_every_option)
{
	int	flags;

	flags = 0;
	ASSERT_INT(-1, ft_getflags(argv_of((char *[]){"-x", NULL}), "", &flags));
}

/* Called in a loop, in one process, re-entrantly via eval and `.` — the
 * whole reason this isn't getopt(). No state may survive a call. */
TEST(consecutive_calls_do_not_share_state)
{
	int	first;
	int	second;
	int	rc;

	first = 0;
	second = 0;
	ft_getflags(argv_of((char *[]){"-L", "-P", "a", NULL}), "LP", &first);
	rc = ft_getflags(argv_of((char *[]){"b", NULL}), "LP", &second);
	ASSERT_INT(BASE + 0, rc);
	ASSERT_INT(0, second);
}

int	main(void)
{
	RUN(no_options_leaves_flags_clear_and_points_at_the_first_operand);
	RUN(an_empty_argv_reports_no_operands);
	RUN(a_single_option_sets_a_nonzero_flag);
	RUN(distinct_letters_get_distinct_bits);
	RUN(separate_options_accumulate);
	RUN(grouped_options_parse_the_same_as_separate_ones);
	RUN(repeating_an_option_is_idempotent);
	RUN(parsing_stops_at_the_first_operand);
	RUN(double_dash_ends_options_and_is_consumed);
	RUN(double_dash_with_nothing_after_it_is_still_consumed);
	RUN(a_lone_dash_is_an_operand);
	RUN(an_unaccepted_letter_is_an_error);
	RUN(an_unaccepted_letter_inside_a_group_is_an_error);
	RUN(an_error_after_a_valid_option_is_still_an_error);
	RUN(a_one_letter_accepted_set_works);
	RUN(an_empty_accepted_set_rejects_every_option);
	RUN(consecutive_calls_do_not_share_state);
	return (ft_test_summary());
}

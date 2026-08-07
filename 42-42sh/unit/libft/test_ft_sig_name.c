/* SUBJECT: ft_sig_from_name ft_sig_to_name */
/* LIBFT_42SH.md §4.6 — name<->number. glibc has sigabbrev_np() for one
 * direction and nothing at all for the other, which is the direction
 * `trap INT` and `kill -INT` need. Also the enumeration source for
 * `kill -l` / `trap -l`. */

#include "ft_test.h"
#include "api/libft_api.h"

#include <signal.h>

TEST(bare_names_resolve)
{
	ASSERT_INT(SIGINT, ft_sig_from_name("INT"));
	ASSERT_INT(SIGQUIT, ft_sig_from_name("QUIT"));
	ASSERT_INT(SIGTERM, ft_sig_from_name("TERM"));
	ASSERT_INT(SIGKILL, ft_sig_from_name("KILL"));
	ASSERT_INT(SIGHUP, ft_sig_from_name("HUP"));
}

/* Both spellings are required: `kill -SIGINT` and `kill -INT` are both
 * valid per the kill/trap specs. */
TEST(sig_prefixed_names_resolve)
{
	ASSERT_INT(SIGINT, ft_sig_from_name("SIGINT"));
	ASSERT_INT(SIGTERM, ft_sig_from_name("SIGTERM"));
	ASSERT_INT(SIGUSR1, ft_sig_from_name("SIGUSR1"));
}

/* The job-control signals — D1 can't report a stopped job without these. */
TEST(job_control_signals_resolve)
{
	ASSERT_INT(SIGTSTP, ft_sig_from_name("TSTP"));
	ASSERT_INT(SIGTTIN, ft_sig_from_name("TTIN"));
	ASSERT_INT(SIGTTOU, ft_sig_from_name("TTOU"));
	ASSERT_INT(SIGCONT, ft_sig_from_name("CONT"));
	ASSERT_INT(SIGCHLD, ft_sig_from_name("CHLD"));
}

TEST(decimal_numbers_are_accepted)
{
	ASSERT_INT(SIGINT, ft_sig_from_name("2"));
	ASSERT_INT(SIGKILL, ft_sig_from_name("9"));
	ASSERT_INT(SIGTERM, ft_sig_from_name("15"));
}

/* POSIX gives `trap '' 0` / `trap - EXIT` the meaning "on shell exit", and
 * signal 0 is also kill's "does this process exist" probe. */
TEST(signal_zero_and_exit_are_accepted)
{
	ASSERT_INT(0, ft_sig_from_name("0"));
	ASSERT_INT(0, ft_sig_from_name("EXIT"));
}

TEST(unknown_names_return_minus_one)
{
	ASSERT_INT(-1, ft_sig_from_name("NOPE"));
	ASSERT_INT(-1, ft_sig_from_name("SIGNOPE"));
	ASSERT_INT(-1, ft_sig_from_name(""));
	ASSERT_INT(-1, ft_sig_from_name("SIG"));
}

/* An out-of-range number must be rejected here rather than handed to
 * kill(2), which would return EINVAL far away from the parse site. */
TEST(out_of_range_numbers_are_rejected)
{
	ASSERT_INT(-1, ft_sig_from_name("9999"));
	ASSERT_INT(-1, ft_sig_from_name("-1"));
}

TEST(garbage_after_a_number_is_rejected)
{
	ASSERT_INT(-1, ft_sig_from_name("9x"));
	ASSERT_INT(-1, ft_sig_from_name("1 "));
}

/* `kill -l` prints bare names, no SIG prefix. */
TEST(to_name_returns_the_bare_name)
{
	ASSERT_STR("INT", ft_sig_to_name(SIGINT));
	ASSERT_STR("TERM", ft_sig_to_name(SIGTERM));
	ASSERT_STR("KILL", ft_sig_to_name(SIGKILL));
	ASSERT_STR("TSTP", ft_sig_to_name(SIGTSTP));
}

TEST(to_name_of_an_unknown_number_is_null)
{
	ASSERT_NULL(ft_sig_to_name(9999));
	ASSERT_NULL(ft_sig_to_name(-1));
}

TEST(the_two_directions_round_trip)
{
	int			sigs[8];
	size_t		i;
	const char	*name;

	sigs[0] = SIGHUP; sigs[1] = SIGINT; sigs[2] = SIGQUIT; sigs[3] = SIGKILL;
	sigs[4] = SIGTERM; sigs[5] = SIGCONT; sigs[6] = SIGTSTP; sigs[7] = SIGCHLD;
	i = 0;
	while (i < 8)
	{
		name = ft_sig_to_name(sigs[i]);
		ASSERT_NOT_NULL(name);
		ASSERT_INT(sigs[i], ft_sig_from_name(name));
		i++;
	}
}

int	main(void)
{
	RUN(bare_names_resolve);
	RUN(sig_prefixed_names_resolve);
	RUN(job_control_signals_resolve);
	RUN(decimal_numbers_are_accepted);
	RUN(signal_zero_and_exit_are_accepted);
	RUN(unknown_names_return_minus_one);
	RUN(out_of_range_numbers_are_rejected);
	RUN(garbage_after_a_number_is_rejected);
	RUN(to_name_returns_the_bare_name);
	RUN(to_name_of_an_unknown_number_is_null);
	RUN(the_two_directions_round_trip);
	return (ft_test_summary());
}

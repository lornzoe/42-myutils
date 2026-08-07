/* SUBJECT: ft_shell_quote */
/* LIBFT_42SH.md §4.5 — produce a string that, fed back to a shell, evaluates
 * to exactly the input. POSIX requires `export -p`, `set` and `alias` output
 * to be re-inputtable, so alias foo='echo "hi there"' has to round-trip.
 * Nothing in libc emits shell-quoted output.
 *
 * The tests are deliberately split in two. The exact-output cases pin the
 * standard strategy (wrap in single quotes, rewrite each embedded ' as
 * '\'', pass safe strings through unchanged) — adjust those if you pick a
 * different but still valid strategy. The round-trip cases don't care how
 * you quote: they hand the result to /bin/sh and check what comes back, which
 * is the property that actually matters. */

#include "ft_test.h"
#include "api/shellutil_api.h"

#include <stdio.h>

/* ------------------------------------------------------ round-trip check -- */

/* Runs `printf %s <quoted>` through /bin/sh and returns what it printed. */
static int	round_trips(const char *original)
{
	char	*quoted;
	char	*cmd;
	FILE	*pipe_fp;
	char	out[512];
	size_t	n;

	quoted = ft_shell_quote(original);
	if (quoted == NULL)
	{
		FT_TEST_FAILF("ft_shell_quote(\"%s\") returned NULL", original);
		return (0);
	}
	cmd = malloc(strlen(quoted) + 32);
	if (cmd == NULL)
	{
		free(quoted);
		return (0);
	}
	sprintf(cmd, "printf '%%s' %s", quoted);
	pipe_fp = popen(cmd, "r");
	if (pipe_fp == NULL)
	{
		free(cmd);
		free(quoted);
		FT_TEST_FAILF("popen failed");
		return (0);
	}
	n = fread(out, 1, sizeof(out) - 1, pipe_fp);
	out[n] = '\0';
	pclose(pipe_fp);
	if (strcmp(out, original) != 0)
	{
		FT_TEST_FAILF("round trip failed: input \"%s\" quoted as %s came back as \"%s\"",
			original, quoted, out);
		free(cmd);
		free(quoted);
		return (0);
	}
	free(cmd);
	free(quoted);
	return (1);
}

/* ---------------------------------------------------------- exact output -- */

static void	check(const char *in, const char *want)
{
	char	*got;

	got = ft_shell_quote(in);
	if (got == NULL)
	{
		FT_TEST_FAILF("ft_shell_quote(\"%s\") returned NULL", in);
		return ;
	}
	if (strcmp(got, want) != 0)
		FT_TEST_FAILF("ft_shell_quote(\"%s\"): want %s, got %s", in, want, got);
	free(got);
}

TEST(a_safe_word_is_returned_unquoted)
{
	check("hello", "hello");
	check("abc123", "abc123");
	check("/usr/local/bin", "/usr/local/bin");
	check("file.txt", "file.txt");
}

/* The empty string MUST be quoted, or `export -p` emits `export VAR=` and
 * the round trip silently produces an unset-looking assignment. */
TEST(the_empty_string_becomes_two_quotes)
{
	check("", "''");
}

TEST(spaces_force_quoting)
{
	check("hi there", "'hi there'");
	check("a\tb", "'a\tb'");
}

TEST(shell_metacharacters_force_quoting)
{
	check("$HOME", "'$HOME'");
	check("a;b", "'a;b'");
	check("a|b", "'a|b'");
	check("a&b", "'a&b'");
	check("*", "'*'");
	check("a>b", "'a>b'");
	check("`date`", "'`date`'");
	check("a\"b", "'a\"b'");
	check("a\\b", "'a\\b'");
}

/* The one interesting case: a single quote cannot appear inside single
 * quotes, so the span is closed, an escaped quote is emitted, and a new span
 * is opened. */
TEST(embedded_single_quotes_are_rewritten)
{
	check("it's", "'it'\\''s'");
	check("'", "''\\'''");
	check("a'b'c", "'a'\\''b'\\''c'");
}

/* ---------------------------------------------------------- round trips -- */

TEST(round_trips_through_a_real_shell)
{
	ASSERT(round_trips("hello"));
	ASSERT(round_trips(""));
	ASSERT(round_trips("hi there"));
	ASSERT(round_trips("it's"));
	ASSERT(round_trips("'"));
	ASSERT(round_trips("''"));
	ASSERT(round_trips("$HOME"));
	ASSERT(round_trips("`date`"));
	ASSERT(round_trips("$(rm -rf /)"));
	ASSERT(round_trips("a\"b\"c"));
	ASSERT(round_trips("a\\b"));
	ASSERT(round_trips("\\"));
	ASSERT(round_trips("a;b|c&d"));
	ASSERT(round_trips("* ? [abc]"));
	ASSERT(round_trips("~root"));
	ASSERT(round_trips("--flag=value with spaces"));
	ASSERT(round_trips("echo \"hi there\""));
	ASSERT(round_trips("multi word 'quoted' \"both\""));
	ASSERT(round_trips("#comment"));
	ASSERT(round_trips("a\nb"));
	ASSERT(round_trips("!history"));
	ASSERT(round_trips("100%"));
	ASSERT(round_trips("café"));
}

/* The realistic payload: what `alias` with no arguments has to print. */
TEST(alias_definitions_round_trip)
{
	ASSERT(round_trips("echo \"hi there\""));
	ASSERT(round_trips("ls -la --color=auto"));
	ASSERT(round_trips("grep -n 'TODO\\|FIXME'"));
	ASSERT(round_trips("cd $HOME && ls"));
}

int	main(void)
{
	RUN(a_safe_word_is_returned_unquoted);
	RUN(the_empty_string_becomes_two_quotes);
	RUN(spaces_force_quoting);
	RUN(shell_metacharacters_force_quoting);
	RUN(embedded_single_quotes_are_rewritten);
	RUN(round_trips_through_a_real_shell);
	RUN(alias_definitions_round_trip);
	return (ft_test_summary());
}

/* SUBJECT: ft_pattern_match */
/* Differential test against libc's fnmatch(), exactly as LIBFT_42SH.md §4.1
 * suggests: "you can keep fnmatch() around as a test oracle to
 * differential-test against, which is a much better use of it."
 *
 * fnmatch(p, s, 0) is the right oracle for the matcher in isolation:
 *   - no FNM_PATHNAME, so '/' is an ordinary character (the "wildcards don't
 *     cross slashes" rule belongs to the directory walk, not the matcher)
 *   - no FNM_PERIOD, so a leading '.' is ordinary (same reasoning)
 *   - no FNM_NOESCAPE, so backslash quotes the next character, which is what
 *     POSIX §2.13.1 specifies
 *
 * Two passes: an exhaustive cross-product over a small hand-picked corpus,
 * then a seeded random fuzz. The seed is fixed so a failure is reproducible;
 * override it with FT_FUZZ_SEED=<n> to explore further, and raise the case
 * count with FT_FUZZ_CASES=<n>. */

#include "ft_test.h"
#include "api/shellutil_api.h"

#include <fnmatch.h>

static const char	*g_patterns[] = {
	"", "*", "?", "a", "abc", "a*", "*a", "*a*", "a?c", "??", "???",
	"[abc]", "[!abc]", "[^abc]", "[a-z]", "[!a-z]", "[0-9]", "[]]", "[!]]",
	"[-a]", "[a-]", "[[:alpha:]]", "[[:digit:]]", "[[:alnum:]_]",
	"\\*", "\\?", "\\[", "\\\\", "a\\*b",
	"*.c", "*.[ch]", "test_*", "*_test", "*a*b*", "*a*a*a",
	"[abc]*[xyz]", "?[a-c]?", "a*b?c", "**", "*?*",
	NULL
};

static const char	*g_subjects[] = {
	"", "a", "b", "z", "abc", "aaa", "abcabc", "a*b", "axb", "*", "?",
	"[", "]", "\\", "-", "_", "0", "9", "A", "Z",
	"main.c", "libft.h", "main.o", "test_x.c", "x_test",
	"a.b.c", ".hidden", "dir/file", "aXbXc", "ab",
	NULL
};

static int	oracle(const char *p, const char *s)
{
	return (fnmatch(p, s, 0) == 0);
}

TEST(agrees_with_fnmatch_over_the_corpus)
{
	size_t	pi;
	size_t	si;
	int		want;
	int		got;
	int		mismatches;

	mismatches = 0;
	pi = 0;
	while (g_patterns[pi] != NULL)
	{
		si = 0;
		while (g_subjects[si] != NULL)
		{
			want = oracle(g_patterns[pi], g_subjects[si]);
			got = (ft_pattern_match(g_patterns[pi], g_subjects[si]) != 0);
			if (want != got && mismatches < 20)
			{
				fprintf(stderr,
					"    pattern \"%s\" vs \"%s\": fnmatch says %s, ft_pattern_match says %s\n",
					g_patterns[pi], g_subjects[si],
					want ? "match" : "no match", got ? "match" : "no match");
				mismatches++;
			}
			else if (want != got)
				mismatches++;
			si++;
		}
		pi++;
	}
	ASSERT_MSG(mismatches == 0, "ft_pattern_match disagrees with fnmatch");
}

/* Small alphabet on purpose: with only a handful of distinct characters,
 * random strings collide often and the interesting backtracking cases turn
 * up in a few thousand draws instead of a few million. */
static const char	g_alphabet[] = "aab*?[]-\\.z";

static void	random_pattern(char *buf, size_t cap, unsigned int *state)
{
	size_t	n;
	size_t	i;

	*state = *state * 1103515245u + 12345u;
	n = (*state >> 16) % (cap - 1);
	i = 0;
	while (i < n)
	{
		*state = *state * 1103515245u + 12345u;
		buf[i] = g_alphabet[(*state >> 16) % (sizeof(g_alphabet) - 1)];
		i++;
	}
	/* A trailing lone backslash is undefined territory (POSIX leaves it
	 * unspecified and fnmatch's answer is its own choice) — drop it. */
	while (i > 0 && buf[i - 1] == '\\')
		i--;
	buf[i] = '\0';
}

TEST(agrees_with_fnmatch_on_random_input)
{
	unsigned int	state;
	char			pat[12];
	char			str[12];
	size_t			cases;
	size_t			i;
	int				want;
	int				got;
	int				mismatches;
	const char		*env;

	env = getenv("FT_FUZZ_SEED");
	state = env ? (unsigned int)strtoul(env, NULL, 10) : 20260807u;
	env = getenv("FT_FUZZ_CASES");
	cases = env ? strtoul(env, NULL, 10) : 20000;
	mismatches = 0;
	i = 0;
	while (i < cases)
	{
		random_pattern(pat, sizeof(pat), &state);
		random_pattern(str, sizeof(str), &state);
		want = oracle(pat, str);
		got = (ft_pattern_match(pat, str) != 0);
		if (want != got)
		{
			if (mismatches < 10)
				fprintf(stderr,
					"    [seed %s] pattern \"%s\" vs \"%s\": fnmatch %s, ours %s\n",
					getenv("FT_FUZZ_SEED") ? getenv("FT_FUZZ_SEED") : "20260807",
					pat, str, want ? "match" : "no match", got ? "match" : "no match");
			mismatches++;
		}
		i++;
	}
	ASSERT_MSG(mismatches == 0, "ft_pattern_match disagrees with fnmatch on random input");
}

int	main(void)
{
	RUN(agrees_with_fnmatch_over_the_corpus);
	RUN(agrees_with_fnmatch_on_random_input);
	return (ft_test_summary());
}

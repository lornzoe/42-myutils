/* SUBJECT: ft_split ft_substr ft_gnl ft_sb_append */
/* TAGS: perf */
/* Complexity regressions for the three O(n^2) findings in LIBFT_42SH.md §7.
 * Run with: ./unit/run_unit.sh --perf
 *
 * These are ratio tests, not stopwatch tests. Each measures the same
 * operation at size n and size 4n and checks how the cost grew. A linear
 * implementation gives roughly x4; a quadratic one gives roughly x16. The
 * thresholds sit between those two, with room for noise, so a busy machine
 * can't fail them on its own but a genuinely quadratic algorithm can't pass.
 *
 * Two details that make them trustworthy: every measurement is a best-of-3
 * (the minimum is the least noisy statistic for "how long does this take"),
 * and the workloads are sized so the smaller run still takes tens of
 * milliseconds. An earlier draft measured sub-millisecond runs and flapped.
 *
 * Excluded from the default run because they're slow, and because a
 * correctness suite that fails on a loaded laptop is one people stop
 * trusting. */

#include "ft_test.h"
#include "api/libft_api.h"

#include <fcntl.h>
#include <time.h>
#include <unistd.h>

#define GROWTH 4
#define REPEATS 3

/* A linear algorithm scores ~4.0 here. Quadratic scores ~16. */
#define LINEAR_MAX 7.0

/* ft_substr's cost should not depend on the source length at all, so a
 * correct implementation scores ~1.0 and the strlen-tax version scores ~4. */
#define CONSTANT_MAX 2.5

static double	now_seconds(void)
{
	struct timespec	ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return ((double)ts.tv_sec + (double)ts.tv_nsec / 1e9);
}

static double	best_of(double (*bench)(size_t), size_t n)
{
	double	best;
	double	t;
	int		i;

	best = 1e9;
	i = 0;
	while (i < REPEATS)
	{
		t = bench(n);
		if (t < best)
			best = t;
		i++;
	}
	return (best);
}

static double	ratio_of(double (*bench)(size_t), size_t n, const char *what)
{
	double	small;
	double	big;
	double	ratio;

	small = best_of(bench, n);
	big = best_of(bench, n * GROWTH);
	ratio = big / (small > 1e-6 ? small : 1e-6);
	if (getenv("FT_TEST_VERBOSE"))
		fprintf(stderr, "    %s: %.4fs -> %.4fs (x%.1f for x%d input)\n",
			what, small, big, ratio, GROWTH);
	return (ratio);
}

/* ------------------------------------------------------------ ft_split --- */

/* §7.1: ft_split calls ft_strlcpy, which walks the entire remaining string on
 * every call to satisfy strlcpy's return contract — so splitting n bytes into
 * k fields is O(n*k). Fix: malloc + memcpy + explicit NUL. */
static double	bench_split(size_t fields)
{
	char	*s;
	char	**out;
	size_t	i;
	double	t0;
	double	elapsed;

	s = malloc(fields * 2 + 1);
	if (s == NULL)
		return (0.0);
	i = 0;
	while (i < fields)
	{
		s[i * 2] = 'x';
		s[i * 2 + 1] = ':';
		i++;
	}
	s[fields * 2 - 1] = '\0';
	t0 = now_seconds();
	out = ft_split(s, ':');
	elapsed = now_seconds() - t0;
	ft_test_free_strv(out);
	free(s);
	return (elapsed);
}

TEST(split_is_linear_in_total_input_size)
{
	double	ratio;

	ratio = ratio_of(bench_split, 100000, "ft_split");
	ASSERT_MSG(ratio < LINEAR_MAX,
		"ft_split looks quadratic — see LIBFT_42SH.md §7.1 (ft_strlcpy's strlen tax)");
}

/* ----------------------------------------------------------- ft_substr --- */

/* §7.3: ft_substr ends with ft_strlcpy(dest, src, l + 1), paying a full
 * strlen(src) — so pulling a fixed-size slice out of a growing buffer gets
 * slower as the buffer grows even though the slice doesn't. */
static double	bench_substr(size_t src_len)
{
	char	*s;
	char	*out;
	size_t	i;
	double	t0;
	double	elapsed;

	s = malloc(src_len + 1);
	if (s == NULL)
		return (0.0);
	memset(s, 'x', src_len);
	s[src_len] = '\0';
	t0 = now_seconds();
	i = 0;
	while (i < 20000)
	{
		out = ft_substr(s, 0, 4);
		free(out);
		i++;
	}
	elapsed = now_seconds() - t0;
	free(s);
	return (elapsed);
}

TEST(substr_cost_does_not_grow_with_the_source_length)
{
	double	ratio;

	ratio = ratio_of(bench_substr, 50000, "ft_substr");
	ASSERT_MSG(ratio < CONSTANT_MAX,
		"ft_substr scans the whole source to copy a prefix — see LIBFT_42SH.md §7.3");
}

/* -------------------------------------------------------------- ft_gnl --- */

/* §7.2: ft_gnl's extend_line re-joins the entire accumulated line on every
 * read, so a line of length n costs O(n^2 / BUFFER_SIZE). Heredoc bodies and
 * sourced scripts are exactly this workload. Fix: rebuild it on t_strbuf.
 * Scanning the whole accumulated buffer for '\n' after each read is the same
 * mistake wearing a different hat — resume the search where it left off. */
static double	bench_gnl(size_t line_len)
{
	char	path[] = "/tmp/ft_gnl_perf_XXXXXX";
	int		fd;
	char	*buf;
	char	*line;
	double	t0;
	double	elapsed;

	buf = malloc(line_len + 1);
	if (buf == NULL)
		return (0.0);
	memset(buf, 'x', line_len);
	buf[line_len] = '\n';
	fd = mkstemp(path);
	if (fd < 0)
	{
		free(buf);
		return (0.0);
	}
	unlink(path);
	if (write(fd, buf, line_len + 1) != (ssize_t)(line_len + 1))
	{
		close(fd);
		free(buf);
		return (0.0);
	}
	lseek(fd, 0, SEEK_SET);
	free(buf);
	t0 = now_seconds();
	line = ft_gnl(fd);
	elapsed = now_seconds() - t0;
	free(line);
	close(fd);
	return (elapsed);
}

TEST(gnl_is_linear_in_line_length)
{
	double	ratio;

	ratio = ratio_of(bench_gnl, 100000, "ft_gnl");
	ASSERT_MSG(ratio < LINEAR_MAX,
		"ft_gnl is quadratic in line length — see LIBFT_42SH.md §7.2 (rebuild on t_strbuf)");
}

/* ------------------------------------------------------------ t_strbuf --- */

/* The positive control: t_strbuf exists so that building a word by repeated
 * appends is amortized O(n) instead of ft_strjoin's O(n^2). If this one is
 * quadratic, the growth policy isn't doubling. */
static double	bench_strbuf(size_t appends)
{
	t_strbuf	*sb;
	char		*out;
	size_t		i;
	double		t0;
	double		elapsed;

	sb = ft_sb_new();
	if (sb == NULL)
		return (0.0);
	t0 = now_seconds();
	i = 0;
	while (i < appends)
	{
		ft_sb_append(sb, "abcdefgh");
		i++;
	}
	elapsed = now_seconds() - t0;
	out = ft_sb_finish(sb);
	free(out);
	return (elapsed);
}

TEST(strbuf_append_is_amortized_linear)
{
	double	ratio;

	ratio = ratio_of(bench_strbuf, 500000, "ft_sb_append");
	ASSERT_MSG(ratio < LINEAR_MAX,
		"t_strbuf growth is not amortized — capacity should double, not increment");
}

int	main(void)
{
	RUN(split_is_linear_in_total_input_size);
	RUN(substr_cost_does_not_grow_with_the_source_length);
	RUN(gnl_is_linear_in_line_length);
	RUN(strbuf_append_is_amortized_linear);
	return (ft_test_summary());
}

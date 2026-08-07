/* ft_test.h — header-only unit test framework for the 42sh libft/shellutil.
 *
 * Usage:
 *
 *     #include "ft_test.h"
 *     #include "api/libft_api.h"
 *
 *     TEST(empty_buffer_finishes_as_empty_string)
 *     {
 *         t_strbuf *sb = ft_sb_new();
 *         ASSERT_NOT_NULL(sb);
 *         char *s = ft_sb_finish(sb);
 *         ASSERT_STR("", s);
 *         free(s);
 *     }
 *
 *     int main(void)
 *     {
 *         RUN(empty_buffer_finishes_as_empty_string);
 *         return (ft_test_summary());
 *     }
 *
 * A failed assertion reports file:line and returns from the current test;
 * the remaining tests still run. main() returns non-zero if anything failed,
 * which is what run_unit.sh keys off.
 */

#ifndef FT_TEST_H
# define FT_TEST_H

# include <stdio.h>
# include <stdlib.h>
# include <string.h>

# define FT_TEST_UNUSED __attribute__((unused))

static int          ft_test_total;
static int          ft_test_failed;
static int          ft_test_assertions;
static int          ft_test_this_failed;
static const char   *ft_test_name;

/* ------------------------------------------------------------- reporting -- */

# define FT_TEST_FAILF(...) do {                                              \
		if (!ft_test_this_failed)                                             \
			fprintf(stderr, "  \033[31mFAIL\033[0m %s\n", ft_test_name);      \
		ft_test_this_failed = 1;                                              \
		fprintf(stderr, "    %s:%d: ", __FILE__, __LINE__);                   \
		fprintf(stderr, __VA_ARGS__);                                         \
		fprintf(stderr, "\n");                                                \
	} while (0)

# define TEST(name) static void name(void)

# define RUN(fn) do {                                                         \
		ft_test_name = #fn;                                                   \
		ft_test_this_failed = 0;                                              \
		ft_test_total++;                                                      \
		if (getenv("FT_TEST_VERBOSE"))                                        \
			fprintf(stderr, "  ---- %s\n", ft_test_name);                     \
		fn();                                                                 \
		if (ft_test_this_failed)                                              \
			ft_test_failed++;                                                 \
	} while (0)

static int  ft_test_summary(void) FT_TEST_UNUSED;
static int  ft_test_summary(void)
{
	if (ft_test_failed)
		fprintf(stderr, "  %d/%d tests failed (%d assertions)\n",
			ft_test_failed, ft_test_total, ft_test_assertions);
	else if (getenv("FT_TEST_VERBOSE"))
		fprintf(stderr, "  %d tests, %d assertions, all passed\n",
			ft_test_total, ft_test_assertions);
	return (ft_test_failed != 0);
}

/* ------------------------------------------------------------ assertions -- */

# define ASSERT(cond) do {                                                    \
		ft_test_assertions++;                                                 \
		if (!(cond)) { FT_TEST_FAILF("expected true: %s", #cond); return; }   \
	} while (0)

# define ASSERT_MSG(cond, msg) do {                                           \
		ft_test_assertions++;                                                 \
		if (!(cond)) { FT_TEST_FAILF("%s (%s)", msg, #cond); return; }        \
	} while (0)

# define ASSERT_FALSE(cond) ASSERT(!(cond))

# define ASSERT_INT(want, got) do {                                           \
		long long _w = (long long)(want);                                     \
		long long _g = (long long)(got);                                      \
		ft_test_assertions++;                                                 \
		if (_w != _g) {                                                       \
			FT_TEST_FAILF("%s: want %lld, got %lld", #got, _w, _g);           \
			return;                                                           \
		}                                                                     \
	} while (0)

# define ASSERT_SIZE(want, got) do {                                          \
		size_t _w = (size_t)(want);                                           \
		size_t _g = (size_t)(got);                                            \
		ft_test_assertions++;                                                 \
		if (_w != _g) {                                                       \
			FT_TEST_FAILF("%s: want %zu, got %zu", #got, _w, _g);             \
			return;                                                           \
		}                                                                     \
	} while (0)

# define ASSERT_STR(want, got) do {                                           \
		const char *_w = (want);                                              \
		const char *_g = (got);                                               \
		ft_test_assertions++;                                                 \
		if (_w == NULL || _g == NULL || strcmp(_w, _g) != 0) {                \
			FT_TEST_FAILF("%s: want \"%s\", got \"%s\"", #got,                \
				_w ? _w : "(null)", _g ? _g : "(null)");                      \
			return;                                                           \
		}                                                                     \
	} while (0)

# define ASSERT_MEM(want, got, n) do {                                        \
		ft_test_assertions++;                                                 \
		if (memcmp((want), (got), (n)) != 0) {                                \
			FT_TEST_FAILF("%s: %zu bytes differ", #got, (size_t)(n));         \
			return;                                                           \
		}                                                                     \
	} while (0)

# define ASSERT_NULL(p) do {                                                  \
		const void *_p = (const void *)(p);                                   \
		ft_test_assertions++;                                                 \
		if (_p != NULL) { FT_TEST_FAILF("%s: want NULL, got %p", #p, _p);     \
			return; }                                                         \
	} while (0)

# define ASSERT_NOT_NULL(p) do {                                              \
		const void *_p = (const void *)(p);                                   \
		ft_test_assertions++;                                                 \
		if (_p == NULL) { FT_TEST_FAILF("%s: unexpectedly NULL", #p);         \
			return; }                                                         \
	} while (0)

# define ASSERT_PTR(want, got) do {                                           \
		const void *_w = (const void *)(want);                                \
		const void *_g = (const void *)(got);                                 \
		ft_test_assertions++;                                                 \
		if (_w != _g) { FT_TEST_FAILF("%s: want %p, got %p", #got, _w, _g);   \
			return; }                                                         \
	} while (0)

/* ------------------------------------------------ char ** (argv) helpers -- */

/* Compares a NULL-terminated char ** against a NULL-terminated expectation.
 * Returns the index of the first difference, or -1 if equal. */
static int  ft_test_strv_diff(const char *const *want, char **got) FT_TEST_UNUSED;
static int  ft_test_strv_diff(const char *const *want, char **got)
{
	int i;

	if (got == NULL)
		return (0);
	i = 0;
	while (want[i] != NULL && got[i] != NULL)
	{
		if (strcmp(want[i], got[i]) != 0)
			return (i);
		i++;
	}
	if (want[i] != NULL || got[i] != NULL)
		return (i);
	return (-1);
}

static void ft_test_strv_print(const char *label, char **v) FT_TEST_UNUSED;
static void ft_test_strv_print(const char *label, char **v)
{
	int i;

	fprintf(stderr, "    %s = ", label);
	if (v == NULL)
	{
		fprintf(stderr, "NULL\n");
		return ;
	}
	fprintf(stderr, "{");
	i = 0;
	while (v[i] != NULL)
	{
		fprintf(stderr, "%s\"%s\"", i ? ", " : "", v[i]);
		i++;
	}
	fprintf(stderr, "}\n");
}

/* ASSERT_STRV((const char *[]){"a", "b", NULL}, got); */
# define ASSERT_STRV(want, got) do {                                          \
		char **_g = (got);                                                    \
		int _d;                                                               \
		ft_test_assertions++;                                                 \
		_d = ft_test_strv_diff((want), _g);                                   \
		if (_d >= 0) {                                                        \
			FT_TEST_FAILF("%s: differs at index %d", #got, _d);               \
			ft_test_strv_print("got ", _g);                                   \
			return;                                                           \
		}                                                                     \
	} while (0)

/* Frees a NULL-terminated char ** without depending on the ft_free_array
 * under test — otherwise a broken ft_free_array would taint every other
 * test file's cleanup. */
static void ft_test_free_strv(char **v) FT_TEST_UNUSED;
static void ft_test_free_strv(char **v)
{
	size_t  i;

	if (v == NULL)
		return ;
	i = 0;
	while (v[i] != NULL)
		free(v[i++]);
	free(v);
}

#endif

/* SUBJECT: ft_sb_appendf ft_sb_reserve */
/* LIBFT_42SH.md §8.3 / §8.4. Split out from test_ft_strbuf.c so that not
 * having written appendf yet doesn't mark the whole string-builder suite
 * pending. §8.3 is also the function that makes ft_printf redundant (§9), so
 * the length-modifier cases below are the exact ones ft_printf got wrong. */

#include "ft_test.h"
#include "api/libft_api.h"

TEST(appendf_formats_and_appends)
{
	t_strbuf	*sb;
	char		*out;

	sb = ft_sb_new();
	ASSERT_NOT_NULL(sb);
	ASSERT_INT(0, ft_sb_append(sb, "42sh: "));
	ASSERT_INT(0, ft_sb_appendf(sb, "%s: %s", "cd", "No such file or directory"));
	out = ft_sb_finish(sb);
	ASSERT_STR("42sh: cd: No such file or directory", out);
	free(out);
}

/* ft_printf swallowed the `l` and printed "[d]" (§9.1). Arithmetic expansion
 * (B7) is long, and job control (D1) prints pid_t, so this must work. */
TEST(appendf_handles_length_modifiers)
{
	t_strbuf	*sb;
	char		*out;

	sb = ft_sb_new();
	ASSERT_NOT_NULL(sb);
	ASSERT_INT(0, ft_sb_appendf(sb, "[%ld][%zu][%lld]",
			(long)-5, (size_t)7, (long long)9223372036854775807LL));
	out = ft_sb_finish(sb);
	ASSERT_STR("[-5][7][9223372036854775807]", out);
	free(out);
}

TEST(appendf_does_not_consume_the_wrong_argument_after_a_modifier)
{
	t_strbuf	*sb;
	char		*out;

	sb = ft_sb_new();
	ASSERT_NOT_NULL(sb);
	ASSERT_INT(0, ft_sb_appendf(sb, "%ld,%s", (long)1, "second"));
	out = ft_sb_finish(sb);
	ASSERT_STR("1,second", out);
	free(out);
}

TEST(appendf_onto_a_nonempty_buffer_appends_rather_than_replaces)
{
	t_strbuf	*sb;
	char		*out;

	sb = ft_sb_new();
	ASSERT_NOT_NULL(sb);
	ft_sb_append(sb, "[");
	ft_sb_appendf(sb, "%d", 1);
	ft_sb_appendf(sb, "-%d", 2);
	ft_sb_append(sb, "]");
	out = ft_sb_finish(sb);
	ASSERT_STR("[1-2]", out);
	free(out);
}

TEST(appendf_with_no_conversions_is_a_plain_append)
{
	t_strbuf	*sb;
	char		*out;

	sb = ft_sb_new();
	ASSERT_NOT_NULL(sb);
	ASSERT_INT(0, ft_sb_appendf(sb, "literal %% percent"));
	out = ft_sb_finish(sb);
	ASSERT_STR("literal % percent", out);
	free(out);
}

/* Two-pass vsnprintf has to size the second pass off the first. A long
 * result must not be truncated at some internal scratch-buffer size. */
TEST(appendf_result_longer_than_any_plausible_scratch_buffer)
{
	t_strbuf	*sb;
	char		*out;
	char		big[4096];

	memset(big, 'x', sizeof(big) - 1);
	big[sizeof(big) - 1] = '\0';
	sb = ft_sb_new();
	ASSERT_NOT_NULL(sb);
	ASSERT_INT(0, ft_sb_appendf(sb, "<%s>", big));
	out = ft_sb_finish(sb);
	ASSERT_NOT_NULL(out);
	ASSERT_SIZE(sizeof(big) - 1 + 2, strlen(out));
	ASSERT_INT('<', out[0]);
	ASSERT_INT('>', out[strlen(out) - 1]);
	free(out);
}

TEST(reserve_does_not_change_visible_content)
{
	t_strbuf	*sb;
	char		*out;

	sb = ft_sb_new();
	ASSERT_NOT_NULL(sb);
	ft_sb_append(sb, "abc");
	ASSERT_INT(0, ft_sb_reserve(sb, 4096));
	ASSERT_SIZE(3, sb->len);
	ASSERT(sb->cap >= 4096);
	ft_sb_append(sb, "def");
	out = ft_sb_finish(sb);
	ASSERT_STR("abcdef", out);
	free(out);
}

TEST(reserve_smaller_than_current_capacity_does_not_shrink)
{
	t_strbuf	*sb;
	size_t		cap;
	char		*out;

	sb = ft_sb_new();
	ASSERT_NOT_NULL(sb);
	ASSERT_INT(0, ft_sb_reserve(sb, 1024));
	cap = sb->cap;
	ASSERT_INT(0, ft_sb_reserve(sb, 8));
	ASSERT(sb->cap >= cap);
	ft_sb_append(sb, "still fine");
	out = ft_sb_finish(sb);
	ASSERT_STR("still fine", out);
	free(out);
}

int	main(void)
{
	RUN(appendf_formats_and_appends);
	RUN(appendf_handles_length_modifiers);
	RUN(appendf_does_not_consume_the_wrong_argument_after_a_modifier);
	RUN(appendf_onto_a_nonempty_buffer_appends_rather_than_replaces);
	RUN(appendf_with_no_conversions_is_a_plain_append);
	RUN(appendf_result_longer_than_any_plausible_scratch_buffer);
	RUN(reserve_does_not_change_visible_content);
	RUN(reserve_smaller_than_current_capacity_does_not_shrink);
	return (ft_test_summary());
}

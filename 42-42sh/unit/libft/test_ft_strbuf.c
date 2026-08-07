/* SUBJECT: t_strbuf ft_sb_new ft_sb_appendc ft_sb_append ft_sb_appendn ft_sb_finish ft_sb_free */
/* LIBFT_42SH.md §3.1 — string builder. Consumed by A2, B3-B4, C1 and the
 * §7.2 ft_gnl rewrite, so it is Wave 0 and everything downstream inherits
 * its bugs. */

#include "ft_test.h"
#include "api/libft_api.h"

TEST(new_starts_empty)
{
	t_strbuf	*sb;

	sb = ft_sb_new();
	ASSERT_NOT_NULL(sb);
	ASSERT_SIZE(0, sb->len);
	ASSERT_NULL(sb->data);
	ASSERT_SIZE(0, sb->cap);
	ft_sb_free(sb);
}

/* The spec says data == NULL on a fresh buffer, so finish() has to allocate
 * a 1-byte "" rather than hand back that NULL. Getting this wrong turns
 * `echo "$empty"` into a NULL deref at the first expansion. */
TEST(finish_on_untouched_buffer_yields_empty_string)
{
	t_strbuf	*sb;
	char		*out;

	sb = ft_sb_new();
	ASSERT_NOT_NULL(sb);
	out = ft_sb_finish(sb);
	ASSERT_NOT_NULL(out);
	ASSERT_STR("", out);
	free(out);
}

TEST(appendc_accumulates_in_order)
{
	t_strbuf	*sb;
	char		*out;

	sb = ft_sb_new();
	ASSERT_NOT_NULL(sb);
	ASSERT_INT(0, ft_sb_appendc(sb, 'a'));
	ASSERT_INT(0, ft_sb_appendc(sb, 'b'));
	ASSERT_INT(0, ft_sb_appendc(sb, 'c'));
	ASSERT_SIZE(3, sb->len);
	out = ft_sb_finish(sb);
	ASSERT_STR("abc", out);
	free(out);
}

TEST(append_concatenates_strings)
{
	t_strbuf	*sb;
	char		*out;

	sb = ft_sb_new();
	ASSERT_NOT_NULL(sb);
	ASSERT_INT(0, ft_sb_append(sb, "PATH"));
	ASSERT_INT(0, ft_sb_append(sb, "="));
	ASSERT_INT(0, ft_sb_append(sb, "/usr/bin"));
	out = ft_sb_finish(sb);
	ASSERT_STR("PATH=/usr/bin", out);
	free(out);
}

TEST(append_of_empty_string_is_a_noop)
{
	t_strbuf	*sb;
	char		*out;

	sb = ft_sb_new();
	ASSERT_NOT_NULL(sb);
	ASSERT_INT(0, ft_sb_append(sb, "x"));
	ASSERT_INT(0, ft_sb_append(sb, ""));
	ASSERT_SIZE(1, sb->len);
	out = ft_sb_finish(sb);
	ASSERT_STR("x", out);
	free(out);
}

TEST(appendn_copies_exactly_n_bytes)
{
	t_strbuf	*sb;
	char		*out;

	sb = ft_sb_new();
	ASSERT_NOT_NULL(sb);
	ASSERT_INT(0, ft_sb_appendn(sb, "hello world", 5));
	ASSERT_SIZE(5, sb->len);
	out = ft_sb_finish(sb);
	ASSERT_STR("hello", out);
	free(out);
}

TEST(appendn_zero_is_a_noop)
{
	t_strbuf	*sb;
	char		*out;

	sb = ft_sb_new();
	ASSERT_NOT_NULL(sb);
	ASSERT_INT(0, ft_sb_appendn(sb, "ignored", 0));
	ASSERT_SIZE(0, sb->len);
	out = ft_sb_finish(sb);
	ASSERT_STR("", out);
	free(out);
}

/* The reason appendn exists at all (§3.1): command-substitution output read
 * off a pipe is raw bytes, not a C string, and may contain NULs. len must
 * count them; finish() still NUL-terminates on top. */
TEST(appendn_preserves_embedded_nul_bytes)
{
	t_strbuf	*sb;
	char		*out;
	const char	raw[6] = {'a', 0, 'b', 0, 'c', 0};

	sb = ft_sb_new();
	ASSERT_NOT_NULL(sb);
	ASSERT_INT(0, ft_sb_appendn(sb, raw, 5));
	ASSERT_SIZE(5, sb->len);
	out = ft_sb_finish(sb);
	ASSERT_NOT_NULL(out);
	ASSERT_MEM(raw, out, 5);
	ASSERT_INT('\0', out[5]);
	free(out);
}

TEST(mixed_appends_interleave_correctly)
{
	t_strbuf	*sb;
	char		*out;

	sb = ft_sb_new();
	ASSERT_NOT_NULL(sb);
	ft_sb_append(sb, "a=");
	ft_sb_appendc(sb, '"');
	ft_sb_appendn(sb, "value-and-more", 5);
	ft_sb_appendc(sb, '"');
	out = ft_sb_finish(sb);
	ASSERT_STR("a=\"value\"", out);
	free(out);
}

/* Growth has to be amortized, and more importantly it has to not corrupt
 * anything. 10k single-char appends forces many reallocs. */
TEST(growth_across_many_reallocations_is_lossless)
{
	t_strbuf	*sb;
	char		*out;
	size_t		i;

	sb = ft_sb_new();
	ASSERT_NOT_NULL(sb);
	i = 0;
	while (i < 10000)
	{
		if (ft_sb_appendc(sb, (char)('a' + (i % 26))) != 0)
		{
			ft_sb_free(sb);
			ASSERT_MSG(0, "appendc failed mid-growth");
		}
		i++;
	}
	ASSERT_SIZE(10000, sb->len);
	out = ft_sb_finish(sb);
	ASSERT_NOT_NULL(out);
	ASSERT_SIZE(10000, strlen(out));
	i = 0;
	while (i < 10000)
	{
		if (out[i] != (char)('a' + (i % 26)))
		{
			free(out);
			ASSERT_MSG(0, "content corrupted during growth");
		}
		i++;
	}
	free(out);
}

TEST(capacity_keeps_up_with_length)
{
	t_strbuf	*sb;
	size_t		i;

	sb = ft_sb_new();
	ASSERT_NOT_NULL(sb);
	i = 0;
	while (i < 1000)
		ft_sb_appendc(sb, 'x'), i++;
	/* cap must leave room for the NUL finish() writes */
	ASSERT(sb->cap > sb->len);
	ft_sb_free(sb);
}

/* ft_sb_free is the error path: called instead of finish when a parse bails
 * halfway. Run this file under --valgrind to make it mean something. */
TEST(free_of_partially_built_buffer_leaks_nothing)
{
	t_strbuf	*sb;

	sb = ft_sb_new();
	ASSERT_NOT_NULL(sb);
	ft_sb_append(sb, "half of an expansion");
	ft_sb_free(sb);
}

TEST(free_of_null_is_safe)
{
	ft_sb_free(NULL);
}

int	main(void)
{
	RUN(new_starts_empty);
	RUN(finish_on_untouched_buffer_yields_empty_string);
	RUN(appendc_accumulates_in_order);
	RUN(append_concatenates_strings);
	RUN(append_of_empty_string_is_a_noop);
	RUN(appendn_copies_exactly_n_bytes);
	RUN(appendn_zero_is_a_noop);
	RUN(appendn_preserves_embedded_nul_bytes);
	RUN(mixed_appends_interleave_correctly);
	RUN(growth_across_many_reallocations_is_lossless);
	RUN(capacity_keeps_up_with_length);
	RUN(free_of_partially_built_buffer_leaks_nothing);
	RUN(free_of_null_is_safe);
	return (ft_test_summary());
}

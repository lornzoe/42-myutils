/* SUBJECT: ft_strjoin ft_strtrim ft_strmapi ft_striteri */
/* LIBFT_42SH.md §2 — kept because each is a combinator libc doesn't expose
 * as a single call, so keeping them avoids re-deriving the same malloc+copy
 * dance at every call site.
 *
 * §7.6 records a live bug in ft_strtrim: it computes j = ft_strlen(s1)
 * BEFORE the `if (!s1) return (NULL);` guard, so the guard is dead and a
 * NULL input dereferences first. trim_of_null_returns_null below is that
 * regression test — it will segfault, not fail politely, until it's fixed. */

#include "ft_test.h"
#include "api/libft_api.h"

/* ------------------------------------------------------------- strjoin --- */

TEST(join_concatenates)
{
	char	*got;

	got = ft_strjoin("/usr/bin", "/env");
	ASSERT_STR("/usr/bin/env", got);
	free(got);
}

TEST(join_with_an_empty_side_copies_the_other)
{
	char	*got;

	got = ft_strjoin("", "abc");
	ASSERT_STR("abc", got);
	free(got);
	got = ft_strjoin("abc", "");
	ASSERT_STR("abc", got);
	free(got);
}

TEST(join_of_two_empties_is_empty)
{
	char	*got;

	got = ft_strjoin("", "");
	ASSERT_NOT_NULL(got);
	ASSERT_STR("", got);
	free(got);
}

TEST(join_result_is_independent_of_both_inputs)
{
	char	a[4];
	char	b[4];
	char	*got;

	memcpy(a, "abc", 4);
	memcpy(b, "def", 4);
	got = ft_strjoin(a, b);
	ASSERT_STR("abcdef", got);
	a[0] = 'Z';
	b[0] = 'Z';
	ASSERT_STR("abcdef", got);
	free(got);
}

TEST(join_handles_long_inputs)
{
	char	a[513];
	char	b[513];
	char	*got;

	memset(a, 'a', 512);
	memset(b, 'b', 512);
	a[512] = '\0';
	b[512] = '\0';
	got = ft_strjoin(a, b);
	ASSERT_NOT_NULL(got);
	ASSERT_SIZE(1024, strlen(got));
	ASSERT_INT('a', got[511]);
	ASSERT_INT('b', got[512]);
	free(got);
}

/* -------------------------------------------------------------- strtrim --- */

TEST(trim_strips_both_ends)
{
	char	*got;

	got = ft_strtrim("   spaced   ", " ");
	ASSERT_STR("spaced", got);
	free(got);
}

TEST(trim_strips_any_character_in_the_set)
{
	char	*got;

	got = ft_strtrim("\t\n  word \n\t", " \t\n");
	ASSERT_STR("word", got);
	free(got);
}

TEST(trim_leaves_interior_characters_alone)
{
	char	*got;

	got = ft_strtrim("  a b  ", " ");
	ASSERT_STR("a b", got);
	free(got);
}

TEST(trim_of_an_all_trimmed_string_is_empty)
{
	char	*got;

	got = ft_strtrim("     ", " ");
	ASSERT_NOT_NULL(got);
	ASSERT_STR("", got);
	free(got);
}

TEST(trim_with_an_empty_set_changes_nothing)
{
	char	*got;

	got = ft_strtrim("  keep  ", "");
	ASSERT_STR("  keep  ", got);
	free(got);
}

TEST(trim_of_an_empty_string_is_empty)
{
	char	*got;

	got = ft_strtrim("", " ");
	ASSERT_NOT_NULL(got);
	ASSERT_STR("", got);
	free(got);
}

/* §7.6's regression. Fix is to move the guard above the strlen. */
TEST(trim_of_null_returns_null)
{
	ASSERT_NULL(ft_strtrim(NULL, " "));
}

/* -------------------------------------------------------------- strmapi --- */

static char	upcase(unsigned int i, char c)
{
	(void)i;
	if (c >= 'a' && c <= 'z')
		return ((char)(c - 32));
	return (c);
}

static char	index_stamp(unsigned int i, char c)
{
	(void)c;
	return ((char)('0' + (i % 10)));
}

TEST(mapi_applies_the_function_to_every_character)
{
	char	*got;

	got = ft_strmapi("hello", upcase);
	ASSERT_STR("HELLO", got);
	free(got);
}

TEST(mapi_passes_the_index)
{
	char	*got;

	got = ft_strmapi("abcde", index_stamp);
	ASSERT_STR("01234", got);
	free(got);
}

TEST(mapi_of_an_empty_string_is_empty)
{
	char	*got;

	got = ft_strmapi("", upcase);
	ASSERT_NOT_NULL(got);
	ASSERT_STR("", got);
	free(got);
}

TEST(mapi_does_not_modify_its_input)
{
	char	src[6];
	char	*got;

	memcpy(src, "hello", 6);
	got = ft_strmapi(src, upcase);
	ASSERT_STR("hello", src);
	free(got);
}

/* ------------------------------------------------------------- striteri --- */

static void	upcase_in_place(unsigned int i, char *c)
{
	(void)i;
	if (*c >= 'a' && *c <= 'z')
		*c = (char)(*c - 32);
}

static unsigned int	g_last_index;

static void	record_index(unsigned int i, char *c)
{
	(void)c;
	g_last_index = i;
}

TEST(iteri_modifies_in_place)
{
	char	buf[6];

	memcpy(buf, "hello", 6);
	ft_striteri(buf, upcase_in_place);
	ASSERT_STR("HELLO", buf);
}

TEST(iteri_visits_every_index_exactly_up_to_the_terminator)
{
	char	buf[6];

	memcpy(buf, "abcde", 6);
	g_last_index = 999;
	ft_striteri(buf, record_index);
	ASSERT_INT(4, g_last_index);
}

TEST(iteri_on_an_empty_string_calls_nothing)
{
	char	buf[1];

	buf[0] = '\0';
	g_last_index = 999;
	ft_striteri(buf, record_index);
	ASSERT_INT(999, g_last_index);
}

int	main(void)
{
	RUN(join_concatenates);
	RUN(join_with_an_empty_side_copies_the_other);
	RUN(join_of_two_empties_is_empty);
	RUN(join_result_is_independent_of_both_inputs);
	RUN(join_handles_long_inputs);
	RUN(trim_strips_both_ends);
	RUN(trim_strips_any_character_in_the_set);
	RUN(trim_leaves_interior_characters_alone);
	RUN(trim_of_an_all_trimmed_string_is_empty);
	RUN(trim_with_an_empty_set_changes_nothing);
	RUN(trim_of_an_empty_string_is_empty);
	RUN(trim_of_null_returns_null);
	RUN(mapi_applies_the_function_to_every_character);
	RUN(mapi_passes_the_index);
	RUN(mapi_of_an_empty_string_is_empty);
	RUN(mapi_does_not_modify_its_input);
	RUN(iteri_modifies_in_place);
	RUN(iteri_visits_every_index_exactly_up_to_the_terminator);
	RUN(iteri_on_an_empty_string_calls_nothing);
	return (ft_test_summary());
}

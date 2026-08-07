/* SUBJECT: ft_is_valid_varname ft_assignment_split */
/* LIBFT_42SH.md §3.8 — POSIX §3.230 "Name": [a-zA-Z_][a-zA-Z0-9_]*.
 * isalpha/isalnum supply the character classes; the whole-identifier grammar
 * check has no libc primitive. B2 (assignment and assignment prefix), B5
 * (export/unset auditing) and F6 all call these.
 *
 * Why it matters that the check is strict: `foo=bar` is an assignment but
 * `1foo=bar` is a *command* named "1foo=bar", and `foo-bar=x` likewise.
 * Getting this wrong turns a "command not found" into a silent variable
 * write, or the reverse. */

#include "ft_test.h"
#include "api/shellutil_api.h"

TEST(ordinary_names_are_valid)
{
	ASSERT(ft_is_valid_varname("a"));
	ASSERT(ft_is_valid_varname("abc"));
	ASSERT(ft_is_valid_varname("HOME"));
	ASSERT(ft_is_valid_varname("PATH"));
	ASSERT(ft_is_valid_varname("myVar123"));
	ASSERT(ft_is_valid_varname("A1"));
}

TEST(underscores_are_valid_anywhere)
{
	ASSERT(ft_is_valid_varname("_"));
	ASSERT(ft_is_valid_varname("_x"));
	ASSERT(ft_is_valid_varname("__"));
	ASSERT(ft_is_valid_varname("MY_VAR"));
	ASSERT(ft_is_valid_varname("_1"));
	ASSERT(ft_is_valid_varname("a_"));
}

TEST(a_leading_digit_is_invalid)
{
	ASSERT_FALSE(ft_is_valid_varname("1"));
	ASSERT_FALSE(ft_is_valid_varname("1abc"));
	ASSERT_FALSE(ft_is_valid_varname("9_x"));
}

TEST(the_empty_string_is_not_a_name)
{
	ASSERT_FALSE(ft_is_valid_varname(""));
}

TEST(punctuation_is_invalid)
{
	ASSERT_FALSE(ft_is_valid_varname("a-b"));
	ASSERT_FALSE(ft_is_valid_varname("a.b"));
	ASSERT_FALSE(ft_is_valid_varname("a b"));
	ASSERT_FALSE(ft_is_valid_varname("a=b"));
	ASSERT_FALSE(ft_is_valid_varname("-x"));
	ASSERT_FALSE(ft_is_valid_varname("a$b"));
	ASSERT_FALSE(ft_is_valid_varname("a/b"));
	ASSERT_FALSE(ft_is_valid_varname("a+b"));
}

/* The special parameters are not Names — `$?` and `$1` are handled by the
 * expander, and `?=x` is not an assignment. */
TEST(special_parameters_are_not_names)
{
	ASSERT_FALSE(ft_is_valid_varname("?"));
	ASSERT_FALSE(ft_is_valid_varname("$"));
	ASSERT_FALSE(ft_is_valid_varname("!"));
	ASSERT_FALSE(ft_is_valid_varname("@"));
	ASSERT_FALSE(ft_is_valid_varname("*"));
	ASSERT_FALSE(ft_is_valid_varname("#"));
	ASSERT_FALSE(ft_is_valid_varname("0"));
}

/* ---------------------------------------------------- ft_assignment_split -- */

TEST(splits_a_simple_assignment)
{
	char	*value;
	char	*name;

	value = NULL;
	name = ft_assignment_split("VAR=value", &value);
	ASSERT_STR("VAR", name);
	ASSERT_STR("value", value);
	free(name);
	free(value);
}

TEST(an_empty_value_is_still_an_assignment)
{
	char	*value;
	char	*name;

	value = NULL;
	name = ft_assignment_split("VAR=", &value);
	ASSERT_STR("VAR", name);
	ASSERT_NOT_NULL(value);
	ASSERT_STR("", value);
	free(name);
	free(value);
}

/* Only the FIRST '=' splits — `PATH=/a:/b=c` assigns "/a:/b=c". */
TEST(only_the_first_equals_splits)
{
	char	*value;
	char	*name;

	value = NULL;
	name = ft_assignment_split("VAR=a=b=c", &value);
	ASSERT_STR("VAR", name);
	ASSERT_STR("a=b=c", value);
	free(name);
	free(value);
}

TEST(values_may_contain_anything)
{
	char	*value;
	char	*name;

	value = NULL;
	name = ft_assignment_split("PATH=/usr/bin:/bin", &value);
	ASSERT_STR("PATH", name);
	ASSERT_STR("/usr/bin:/bin", value);
	free(name);
	free(value);
	value = NULL;
	name = ft_assignment_split("MSG=hello world; echo hi", &value);
	ASSERT_STR("MSG", name);
	ASSERT_STR("hello world; echo hi", value);
	free(name);
	free(value);
}

TEST(underscore_names_split)
{
	char	*value;
	char	*name;

	value = NULL;
	name = ft_assignment_split("_MY_VAR2=x", &value);
	ASSERT_STR("_MY_VAR2", name);
	ASSERT_STR("x", value);
	free(name);
	free(value);
}

/* Per §3.8: "leaves both NULL if s fails ft_is_valid_varname up to the '='".
 * `1VAR=x` is a command name, not an assignment. */
TEST(an_invalid_name_is_not_an_assignment)
{
	char	*value;

	value = (char *)0x1;
	ASSERT_NULL(ft_assignment_split("1VAR=x", &value));
	ASSERT_NULL(value);
	value = (char *)0x1;
	ASSERT_NULL(ft_assignment_split("VAR-2=x", &value));
	ASSERT_NULL(value);
	value = (char *)0x1;
	ASSERT_NULL(ft_assignment_split("a b=x", &value));
	ASSERT_NULL(value);
}

TEST(a_word_with_no_equals_is_not_an_assignment)
{
	char	*value;

	value = (char *)0x1;
	ASSERT_NULL(ft_assignment_split("VAR", &value));
	ASSERT_NULL(value);
	value = (char *)0x1;
	ASSERT_NULL(ft_assignment_split("", &value));
	ASSERT_NULL(value);
}

/* A leading '=' means an empty name, which is never valid. */
TEST(a_leading_equals_is_not_an_assignment)
{
	char	*value;

	value = (char *)0x1;
	ASSERT_NULL(ft_assignment_split("=value", &value));
	ASSERT_NULL(value);
}

/* Both halves are the caller's to free, so both must be independent
 * allocations — not pointers into the input. */
TEST(both_halves_are_fresh_allocations)
{
	char	input[16];
	char	*value;
	char	*name;

	memcpy(input, "VAR=value", 10);
	value = NULL;
	name = ft_assignment_split(input, &value);
	ASSERT_NOT_NULL(name);
	ASSERT_NOT_NULL(value);
	ASSERT(name != input);
	ASSERT(value != input + 4);
	memset(input, 'z', 9);
	ASSERT_STR("VAR", name);
	ASSERT_STR("value", value);
	free(name);
	free(value);
}

int	main(void)
{
	RUN(ordinary_names_are_valid);
	RUN(underscores_are_valid_anywhere);
	RUN(a_leading_digit_is_invalid);
	RUN(the_empty_string_is_not_a_name);
	RUN(punctuation_is_invalid);
	RUN(special_parameters_are_not_names);
	RUN(splits_a_simple_assignment);
	RUN(an_empty_value_is_still_an_assignment);
	RUN(only_the_first_equals_splits);
	RUN(values_may_contain_anything);
	RUN(underscore_names_split);
	RUN(an_invalid_name_is_not_an_assignment);
	RUN(a_word_with_no_equals_is_not_an_assignment);
	RUN(a_leading_equals_is_not_an_assignment);
	RUN(both_halves_are_fresh_allocations);
	return (ft_test_summary());
}

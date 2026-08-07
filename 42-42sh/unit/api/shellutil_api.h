/* shellutil_api.h — the shellutil/ API the tests are written against.
 *
 * Same redeclaration contract as libft_api.h; see the comment at the top of
 * that file. These are the helpers LIBFT_42SH.md §10 places in the 42sh
 * repo's own shellutil/ directory because their logic references POSIX shell
 * grammar and they have no life outside a shell.
 */

#ifndef SHELLUTIL_API_H
# define SHELLUTIL_API_H

# include <stddef.h>

/* ============================ §4.1 — POSIX §2.14 pattern matching ======== */

int     ft_pattern_match(const char *pattern, const char *str);

/* Return the number of bytes of `str` matched from the front / stripped from
 * the back, for ${p#pat} ${p##pat} ${p%pat} ${p%%pat}. `longest` selects the
 * doubled form. A return of 0 means "matched nothing" — which for these
 * operators is also the correct no-op result. */
size_t  ft_pattern_match_prefix(const char *pattern, const char *str, int longest);
size_t  ft_pattern_match_suffix(const char *pattern, const char *str, int longest);

/* ============================ §4.2 — quoting-aware scanning ============== */

const char  *ft_skip_quoted(const char *s);
char        *ft_strchr_unquoted(const char *s, int c);
char        *ft_quote_remove(const char *s);

/* ============================ §4.4 — logical path canonicalization ======= */

char    *ft_path_canon_logical(const char *path);

/* ============================ §4.5 — re-inputtable quoting =============== */

char    *ft_shell_quote(const char *s);

/* ============================ §3.8 — POSIX Name grammar ================== */

int     ft_is_valid_varname(const char *s);
char    *ft_assignment_split(const char *s, char **value_out);

#endif

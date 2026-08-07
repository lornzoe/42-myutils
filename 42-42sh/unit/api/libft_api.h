/* libft_api.h — the libft/ API the tests are written against.
 *
 * This is the contract from docs/42sh/LIBFT_42SH.md §2, §3, §4, §8 written
 * out as C. It is NOT the project's header: run_unit.sh `-include`s the real
 * headers first when it finds them, and every declaration below is a
 * redeclaration, which C allows as long as it is identical. So:
 *
 *   - function missing from your header  -> this file declares it, the link
 *                                           fails, the runner reports PENDING
 *   - function present and matching      -> harmless duplicate declaration
 *   - function present but DIFFERENT     -> "conflicting types" compile error,
 *                                           reported as a FAIL (your signature
 *                                           drifted from the plan)
 *
 * Struct definitions can't be redeclared, so they are guarded by
 * SH42_HAVE_<TYPE> macros that run_unit.sh defines when it finds the type
 * named in one of your headers.
 */

#ifndef LIBFT_API_H
# define LIBFT_API_H

# include <stddef.h>
# include <stdint.h>

/* ============================ §2 — survivors, kept as-is ================== */

char    *ft_strnstr(const char *big, const char *little, size_t len);

# ifndef SH42_HAVE_T_LIST
typedef struct s_list
{
	void            *content;
	struct s_list   *next;
}   t_list;
# endif

t_list  *ft_lstnew(void *content);
void    ft_lstadd_front(t_list **lst, t_list *new_node);
int     ft_lstsize(t_list *lst);
t_list  *ft_lstlast(t_list *lst);
void    ft_lstadd_back(t_list **lst, t_list *new_node);
void    ft_lstdelone(t_list *lst, void (*del)(void *));
void    ft_lstclear(t_list **lst, void (*del)(void *));
void    ft_lstiter(t_list *lst, void (*f)(void *));
t_list  *ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *));

char    **ft_split(char const *s, char c);
char    *ft_strjoin(char const *s1, char const *s2);
char    *ft_strtrim(char const *s1, char const *set);
char    *ft_substr(char const *s, unsigned int start, size_t len);
char    *ft_strmapi(char const *s, char (*f)(unsigned int, char));
void    ft_striteri(char *s, void (*f)(unsigned int, char *));

char    *ft_gnl(int fd);

/* ============================ §3.1 — string builder ====================== */

# ifndef SH42_HAVE_T_STRBUF
typedef struct s_strbuf
{
	char    *data;
	size_t  len;
	size_t  cap;
}   t_strbuf;
# endif

t_strbuf    *ft_sb_new(void);
int         ft_sb_appendc(t_strbuf *sb, char c);
int         ft_sb_append(t_strbuf *sb, const char *s);
int         ft_sb_appendn(t_strbuf *sb, const char *s, size_t n);
char        *ft_sb_finish(t_strbuf *sb);
void        ft_sb_free(t_strbuf *sb);
/* §8.3 / §8.4 */
int         ft_sb_appendf(t_strbuf *sb, const char *fmt, ...);
int         ft_sb_reserve(t_strbuf *sb, size_t want);

/* ============================ §3.2 — dynamic array ======================= */

# ifndef SH42_HAVE_T_VEC
typedef struct s_vec
{
	void    **items;
	size_t  len;
	size_t  cap;
}   t_vec;
# endif

t_vec   *ft_vec_new(void);
int     ft_vec_push(t_vec *v, void *item);
void    *ft_vec_get(t_vec *v, size_t i);
void    **ft_vec_to_array(t_vec *v);
void    ft_vec_free(t_vec *v, void (*del)(void *));
int     ft_vec_reserve(t_vec *v, size_t want);

/* ============================ §3.3 / §3.5 — split & join ================= */

char    **ft_split_set(char const *s, char const *set);
char    *ft_strs_join(char **strs, const char *sep);

/* ============================ §3.4 — balanced scan ======================= */

char    *ft_strchr_balanced(const char *s, char open, char close);

/* ============================ §3.6 / §3.7 — table & hash ================= */

# ifndef SH42_HAVE_T_TABLE
typedef struct s_table_entry
{
	char    *key;
	void    *value;
}   t_table_entry;

typedef struct s_table
{
	t_table_entry   *entries;
	size_t          len;
	size_t          cap;
}   t_table;
# endif

t_table *ft_table_new(void);
int     ft_table_set(t_table *t, const char *key, void *value);
void    *ft_table_get(t_table *t, const char *key);
int     ft_table_unset(t_table *t, const char *key);
void    ft_table_free(t_table *t, void (*del)(void *));

uint32_t    ft_hash_djb2(const char *s);

/* ============================ §4.3 — read a whole fd ===================== */

char    *ft_read_all(int fd, size_t *len_out);

/* ============================ §4.6 — signal names ======================== */

int         ft_sig_from_name(const char *name);
const char  *ft_sig_to_name(int signum);

/* ============================ §4.7 — builtin flags ======================= */

int     ft_getflags(char **argv, const char *accepted, int *flags_out);

/* ============================ §4.8 — checked arithmetic ================== */

int     ft_add_ovf(long a, long b, long *out);
int     ft_sub_ovf(long a, long b, long *out);
int     ft_mul_ovf(long a, long b, long *out);

/* ============================ §4.9 / §8.2 — arrays ======================= */

void    ft_free_array(char **arr);
void    ft_free_arrayn(void **arr, size_t n, void (*del)(void *));
size_t  ft_strv_len(char **v);
char    **ft_strv_dup(char **v);

/* ============================ §8.1 — arena =============================== */

# ifndef SH42_HAVE_T_ARENA
typedef struct s_arena t_arena;
# endif

t_arena *ft_arena_new(size_t block_size);
void    *ft_arena_alloc(t_arena *a, size_t n);
char    *ft_arena_strdup(t_arena *a, const char *s);
void    ft_arena_reset(t_arena *a);
void    ft_arena_free(t_arena *a);

#endif

/* SUBJECT: ft_read_all */
/* LIBFT_42SH.md §4.3 — loop read() to EOF into a t_strbuf. C1 command
 * substitution, C3, `.`, `read`, and heredoc collection all sit on it. */

#include "ft_test.h"
#include "api/libft_api.h"

#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>

static int	tmpfile_with(const char *data, size_t n)
{
	char	path[] = "/tmp/ft_read_all_XXXXXX";
	int		fd;

	fd = mkstemp(path);
	if (fd < 0)
		return (-1);
	unlink(path);
	if (n > 0 && write(fd, data, n) != (ssize_t)n)
	{
		close(fd);
		return (-1);
	}
	lseek(fd, 0, SEEK_SET);
	return (fd);
}

TEST(reads_a_short_file)
{
	int		fd;
	size_t	len;
	char	*got;

	fd = tmpfile_with("hello\n", 6);
	ASSERT(fd >= 0);
	len = 12345;
	got = ft_read_all(fd, &len);
	close(fd);
	ASSERT_NOT_NULL(got);
	ASSERT_STR("hello\n", got);
	ASSERT_SIZE(6, len);
	free(got);
}

/* `x=$(true)` is legal and must produce an empty string, not a NULL that
 * the expander then dereferences. */
TEST(an_empty_fd_yields_an_empty_string_not_null)
{
	int		fd;
	size_t	len;
	char	*got;

	fd = tmpfile_with("", 0);
	ASSERT(fd >= 0);
	len = 12345;
	got = ft_read_all(fd, &len);
	close(fd);
	ASSERT_NOT_NULL(got);
	ASSERT_STR("", got);
	ASSERT_SIZE(0, len);
	free(got);
}

TEST(len_out_may_be_null)
{
	int		fd;
	char	*got;

	fd = tmpfile_with("abc", 3);
	ASSERT(fd >= 0);
	got = ft_read_all(fd, NULL);
	close(fd);
	ASSERT_NOT_NULL(got);
	ASSERT_STR("abc", got);
	free(got);
}

/* Captured output can legitimately contain NULs — that's why len_out exists
 * (§4.3). strlen() must not be the only way to size the result. */
TEST(embedded_nul_bytes_are_preserved_and_counted)
{
	const char	raw[7] = {'a', 0, 'b', 0, 'c', 0, 'd'};
	int			fd;
	size_t		len;
	char		*got;

	fd = tmpfile_with(raw, 7);
	ASSERT(fd >= 0);
	got = ft_read_all(fd, &len);
	close(fd);
	ASSERT_NOT_NULL(got);
	ASSERT_SIZE(7, len);
	ASSERT_MEM(raw, got, 7);
	free(got);
}

TEST(result_is_nul_terminated_past_the_reported_length)
{
	int		fd;
	size_t	len;
	char	*got;

	fd = tmpfile_with("xyz", 3);
	ASSERT(fd >= 0);
	got = ft_read_all(fd, &len);
	close(fd);
	ASSERT_NOT_NULL(got);
	ASSERT_SIZE(3, len);
	ASSERT_INT('\0', got[3]);
	free(got);
}

/* Trailing-newline stripping is C1's job at the call site, not this
 * function's — `.` and the `read` builtin need the raw bytes. */
TEST(trailing_newlines_are_not_stripped)
{
	int		fd;
	size_t	len;
	char	*got;

	fd = tmpfile_with("line\n\n\n", 7);
	ASSERT(fd >= 0);
	got = ft_read_all(fd, &len);
	close(fd);
	ASSERT_NOT_NULL(got);
	ASSERT_STR("line\n\n\n", got);
	ASSERT_SIZE(7, len);
	free(got);
}

TEST(reads_more_than_any_single_read_will_return)
{
	char	*data;
	size_t	n;
	int		fd;
	size_t	len;
	char	*got;
	size_t	i;

	n = 300000;
	data = malloc(n);
	ASSERT_NOT_NULL(data);
	i = 0;
	while (i < n)
	{
		data[i] = (char)('A' + (i % 26));
		i++;
	}
	fd = tmpfile_with(data, n);
	ASSERT(fd >= 0);
	got = ft_read_all(fd, &len);
	close(fd);
	ASSERT_NOT_NULL(got);
	ASSERT_SIZE(n, len);
	ASSERT_MEM(data, got, n);
	free(data);
	free(got);
}

/* Command substitution reads a pipe, not a file: no fstat size hint, and
 * read() returns in whatever chunks the writer produced. */
TEST(reads_a_pipe_to_eof_across_several_writes)
{
	int		fds[2];
	size_t	len;
	char	*got;
	pid_t	pid;
	int		status;

	ASSERT_INT(0, pipe(fds));
	pid = fork();
	ASSERT(pid >= 0);
	if (pid == 0)
	{
		close(fds[0]);
		write(fds[1], "first ", 6);
		usleep(1000);
		write(fds[1], "second ", 7);
		usleep(1000);
		write(fds[1], "third", 5);
		close(fds[1]);
		_exit(0);
	}
	close(fds[1]);
	got = ft_read_all(fds[0], &len);
	close(fds[0]);
	waitpid(pid, &status, 0);
	ASSERT_NOT_NULL(got);
	ASSERT_STR("first second third", got);
	ASSERT_SIZE(18, len);
	free(got);
}

/* An unreadable fd must fail predictably rather than returning uninitialised
 * memory. NULL is the natural answer; an empty string is defensible. Garbage
 * is not. */
TEST(a_bad_fd_fails_cleanly)
{
	size_t	len;
	char	*got;

	len = 12345;
	got = ft_read_all(-1, &len);
	if (got != NULL)
	{
		ASSERT_SIZE(0, len);
		ASSERT_STR("", got);
		free(got);
	}
}

int	main(void)
{
	RUN(reads_a_short_file);
	RUN(an_empty_fd_yields_an_empty_string_not_null);
	RUN(len_out_may_be_null);
	RUN(embedded_nul_bytes_are_preserved_and_counted);
	RUN(result_is_nul_terminated_past_the_reported_length);
	RUN(trailing_newlines_are_not_stripped);
	RUN(reads_more_than_any_single_read_will_return);
	RUN(reads_a_pipe_to_eof_across_several_writes);
	RUN(a_bad_fd_fails_cleanly);
	return (ft_test_summary());
}

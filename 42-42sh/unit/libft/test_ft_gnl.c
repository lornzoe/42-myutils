/* SUBJECT: ft_gnl */
/* LIBFT_42SH.md §2 — survives because it reads a line off a raw fd without
 * stdio buffering. getline() needs a FILE *, and mixing stdio buffering with
 * the raw read()/dup2() a shell does on the same fd (heredocs, pipes) is a
 * real footgun: ft_gnl's whole point is not reading past what you asked for.
 *
 * See no_data_is_lost_between_calls below for what that does and does not
 * promise, and for the rule it implies about mixing ft_gnl with raw read().
 *
 * §7.2 also flags it as O(n^2) in line length (extend_line re-joins the whole
 * accumulated line per read, with BUFFER_SIZE defaulting to 42) and says to
 * rebuild it on t_strbuf. The complexity regression is in
 * test_perf_libft.c (--perf). */

#include "ft_test.h"
#include "api/libft_api.h"

#include <fcntl.h>
#include <unistd.h>

static int	tmpfile_with(const char *data)
{
	char	path[] = "/tmp/ft_gnl_XXXXXX";
	int		fd;
	size_t	n;

	fd = mkstemp(path);
	if (fd < 0)
		return (-1);
	unlink(path);
	n = strlen(data);
	if (n > 0 && write(fd, data, n) != (ssize_t)n)
	{
		close(fd);
		return (-1);
	}
	lseek(fd, 0, SEEK_SET);
	return (fd);
}

TEST(returns_lines_with_their_newline_attached)
{
	int		fd;
	char	*line;

	fd = tmpfile_with("one\ntwo\nthree\n");
	ASSERT(fd >= 0);
	line = ft_gnl(fd);
	ASSERT_STR("one\n", line);
	free(line);
	line = ft_gnl(fd);
	ASSERT_STR("two\n", line);
	free(line);
	line = ft_gnl(fd);
	ASSERT_STR("three\n", line);
	free(line);
	ASSERT_NULL(ft_gnl(fd));
	close(fd);
}

TEST(a_final_line_without_a_newline_is_still_returned)
{
	int		fd;
	char	*line;

	fd = tmpfile_with("a\nno trailing newline");
	ASSERT(fd >= 0);
	line = ft_gnl(fd);
	ASSERT_STR("a\n", line);
	free(line);
	line = ft_gnl(fd);
	ASSERT_STR("no trailing newline", line);
	free(line);
	ASSERT_NULL(ft_gnl(fd));
	close(fd);
}

TEST(empty_lines_are_returned_as_a_lone_newline)
{
	int		fd;
	char	*line;

	fd = tmpfile_with("\n\nx\n");
	ASSERT(fd >= 0);
	line = ft_gnl(fd);
	ASSERT_STR("\n", line);
	free(line);
	line = ft_gnl(fd);
	ASSERT_STR("\n", line);
	free(line);
	line = ft_gnl(fd);
	ASSERT_STR("x\n", line);
	free(line);
	close(fd);
}

TEST(an_empty_fd_returns_null_immediately)
{
	int	fd;

	fd = tmpfile_with("");
	ASSERT(fd >= 0);
	ASSERT_NULL(ft_gnl(fd));
	close(fd);
}

TEST(calling_past_eof_keeps_returning_null)
{
	int		fd;
	char	*line;

	fd = tmpfile_with("only\n");
	ASSERT(fd >= 0);
	line = ft_gnl(fd);
	free(line);
	ASSERT_NULL(ft_gnl(fd));
	ASSERT_NULL(ft_gnl(fd));
	ASSERT_NULL(ft_gnl(fd));
	close(fd);
}

TEST(a_bad_fd_returns_null)
{
	ASSERT_NULL(ft_gnl(-1));
}

/* Heredoc bodies and pasted command lines are long; the line must come back
 * whole regardless of BUFFER_SIZE. */
TEST(a_line_much_longer_than_the_buffer_comes_back_whole)
{
	char	*data;
	int		fd;
	char	*line;
	size_t	i;

	data = malloc(20002);
	ASSERT_NOT_NULL(data);
	i = 0;
	while (i < 20000)
	{
		data[i] = (char)('a' + (i % 26));
		i++;
	}
	data[20000] = '\n';
	data[20001] = '\0';
	fd = tmpfile_with(data);
	ASSERT(fd >= 0);
	line = ft_gnl(fd);
	close(fd);
	ASSERT_NOT_NULL(line);
	ASSERT_SIZE(20001, strlen(line));
	ASSERT_MEM(data, line, 20001);
	free(line);
	free(data);
}

/* ft_gnl does read ahead — it has to, with BUFFER_SIZE > 1 — and parks the
 * remainder in its own state. So the contract is not "the fd offset stays put"
 * but "nothing is lost": every subsequent call keeps returning the rest, in
 * order, until EOF. The practical corollary for the shell, which no test can
 * enforce for you: never mix ft_gnl and a raw read() on the same fd. Pick one
 * per fd, or heredoc collection will silently eat the commands after the
 * delimiter. */
TEST(no_data_is_lost_between_calls)
{
	int		fd;
	char	*line;

	fd = tmpfile_with("first\nsecond\nthird\n");
	ASSERT(fd >= 0);
	line = ft_gnl(fd);
	ASSERT_STR("first\n", line);
	free(line);
	line = ft_gnl(fd);
	ASSERT_STR("second\n", line);
	free(line);
	line = ft_gnl(fd);
	ASSERT_STR("third\n", line);
	free(line);
	ASSERT_NULL(ft_gnl(fd));
	close(fd);
}

/* A shell reads several fds concurrently — a heredoc while a script is being
 * sourced, for instance. If ft_gnl keeps one global buffer this loses data. */
TEST(two_fds_can_be_read_alternately)
{
	int		fd_a;
	int		fd_b;
	char	*line;

	fd_a = tmpfile_with("a1\na2\n");
	fd_b = tmpfile_with("b1\nb2\n");
	ASSERT(fd_a >= 0);
	ASSERT(fd_b >= 0);
	line = ft_gnl(fd_a);
	ASSERT_STR("a1\n", line);
	free(line);
	line = ft_gnl(fd_b);
	ASSERT_STR("b1\n", line);
	free(line);
	line = ft_gnl(fd_a);
	ASSERT_STR("a2\n", line);
	free(line);
	line = ft_gnl(fd_b);
	ASSERT_STR("b2\n", line);
	free(line);
	close(fd_a);
	close(fd_b);
}

int	main(void)
{
	RUN(returns_lines_with_their_newline_attached);
	RUN(a_final_line_without_a_newline_is_still_returned);
	RUN(empty_lines_are_returned_as_a_lone_newline);
	RUN(an_empty_fd_returns_null_immediately);
	RUN(calling_past_eof_keeps_returning_null);
	RUN(a_bad_fd_returns_null);
	RUN(a_line_much_longer_than_the_buffer_comes_back_whole);
	RUN(no_data_is_lost_between_calls);
	RUN(two_fds_can_be_read_alternately);
	return (ft_test_summary());
}

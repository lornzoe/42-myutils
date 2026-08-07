# A3 — `>&` / `<&` redirection aggregation (POSIX §2.7).
# 42SH_TODO calls this the biggest correctness gap in minishell's mandatory
# redirect handling, and the subject's own precedence trap
# (`2>&1 >/dev/null` vs `>/dev/null 2>&1`) is the pair of cases below.
# Needs a redirect subtype carrying a target *fd* instead of a filename, and
# a dup2-only path that never calls open().

=== 2>&1 sends stderr to wherever stdout currently goes [A3]
--- run
{ echo out; echo err >&2; } 2>&1 | cat
--- out
out
err
--- status 0

=== echo to fd 2 goes to stderr not stdout [A3]
--- run
echo visible
echo hidden >&2
--- out
visible
--- err
hidden
--- status 0

=== a duplication captures where its target points at that moment [A3]
# >&2 dups the *current* fd 2 (the terminal) onto fd 1. The 2>file that comes
# after it moves fd 2, but fd 1 keeps the descriptor it already copied — so
# the text lands on the real stderr and the file stays empty.
--- run
echo err >&2 2>file
wc -c < file
--- out
0
--- err
err
--- status 0

=== the precedence trap: 2>&1 before >file leaves stderr on the terminal [A3]
--- run
{ echo out; echo err >&2; } 2>&1 >captured
cat captured
--- out
err
out
--- status 0

=== the precedence trap: >file before 2>&1 captures both [A3]
--- run
{ echo out; echo err >&2; } >captured 2>&1
cat captured
--- out
out
err
--- status 0

=== 1>&2 sends stdout to stderr [A3]
--- run
echo moved 1>&2
--- out
--- err
moved
--- status 0

=== opening a numbered fd does not move stdout onto it [A3]
--- run
echo hello 3>file
wc -c < file
--- out
hello
0
--- status 0

=== duplicating onto a numbered fd works [A3]
--- setup
printf 'from-file\n' > src
--- run
cat <src 0<&0
--- out
from-file
--- status 0

=== <& duplicates an input descriptor [A3]
--- setup
printf 'data\n' > src
--- run
{ cat <&3; } 3<src
--- out
data
--- status 0

=== >&- closes an output descriptor [A3]
--- run
echo gone >&- 2>/dev/null
echo still-here
--- out
still-here
--- status 0

=== both halves of a pipeline can redirect independently [A3]
--- run
{ echo a; echo b >&2; } 2>/dev/null | cat
--- out
a
--- err-empty
--- status 0

=== stderr of a whole pipeline can be merged at the end [A3]
--- run
{ echo one >&2; } 2>&1 | tr a-z A-Z
--- out
ONE
--- status 0

=== redirecting an fd that was never opened is an error [A3]
--- run
echo x >&9
--- err-nonempty
--- status nonzero

=== a target that is not a number and not - is an error [A3]
--- run
echo x >&notanumber
--- err-nonempty
--- status nonzero

=== aggregation combines with append [A3]
--- run
echo first > log
{ echo second; echo third >&2; } >>log 2>&1
cat log
--- out
first
second
third
--- status 0

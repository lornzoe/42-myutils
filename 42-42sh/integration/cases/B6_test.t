# B6 — the `test` / `[` builtin. 42SH_TODO: fully self-contained, no parser
# or data-structure dependencies, "one of the best effort-to-value ratios on
# this list". Nothing to port; minishell doesn't have it.
#
# Exit status convention: 0 = true, 1 = false, >1 = usage error.

=== test with no arguments is false [B6]
--- run
test; echo $?
--- out
1
--- status 0

=== a single non-empty argument is true [B6]
--- run
test hello; echo $?
test 0; echo $?
test false; echo $?
--- out
0
0
0
--- status 0

=== a single empty argument is false [B6]
--- run
test ""; echo $?
--- out
1
--- status 0

=== -z is true for an empty string [B6]
--- run
test -z ""; echo $?
test -z "x"; echo $?
--- out
0
1
--- status 0

=== -n is true for a non-empty string [B6]
--- run
test -n "x"; echo $?
test -n ""; echo $?
--- out
0
1
--- status 0

=== string equality and inequality [B6]
--- run
test abc = abc; echo $?
test abc = abd; echo $?
test abc != abd; echo $?
test abc != abc; echo $?
--- out
0
1
0
1
--- status 0

=== the bracket form requires a closing bracket [B6]
--- run
[ abc = abc ]; echo $?
--- out
0
--- status 0

=== the bracket form without a closing bracket is a usage error [B6]
--- run
[ abc = abc
echo $?
--- err-nonempty
--- out
2
--- status 0

=== integer comparisons [B6]
--- run
test 1 -eq 1; echo $?
test 1 -eq 2; echo $?
test 1 -ne 2; echo $?
test 1 -lt 2; echo $?
test 2 -le 2; echo $?
test 3 -gt 2; echo $?
test 3 -ge 4; echo $?
--- out
0
1
0
0
0
0
1
--- status 0

=== integer comparisons handle negatives [B6]
--- run
test -1 -lt 0; echo $?
test -5 -gt -10; echo $?
--- out
0
0
--- status 0

=== a non-integer operand to an integer comparison is an error [B6]
--- run
test abc -eq 1 2>/dev/null; echo $?
--- out
2
--- status 0

=== -e is true for anything that exists [B6]
--- setup
touch afile
mkdir adir
--- run
test -e afile; echo $?
test -e adir; echo $?
test -e nothing; echo $?
--- out
0
0
1
--- status 0

=== -f is true only for regular files [B6]
--- setup
touch afile
mkdir adir
--- run
test -f afile; echo $?
test -f adir; echo $?
--- out
0
1
--- status 0

=== -d is true only for directories [B6]
--- setup
touch afile
mkdir adir
--- run
test -d adir; echo $?
test -d afile; echo $?
--- out
0
1
--- status 0

=== -s is true for a non-empty file [B6]
--- setup
touch empty
echo content > full
--- run
test -s full; echo $?
test -s empty; echo $?
--- out
0
1
--- status 0

=== -r -w -x reflect the permission bits [B6]
# Assumes a non-root user: root can write a 0400 file, so this case would
# legitimately fail under sudo.
--- setup
touch plain
chmod 400 plain
touch exe
chmod 700 exe
--- run
test -r plain; echo $?
test -w plain; echo $?
test -x plain; echo $?
test -x exe; echo $?
--- out
0
1
1
0
--- status 0

=== -L is true for a symlink [B6]
--- setup
touch real
ln -s real link
--- run
test -L link; echo $?
test -L real; echo $?
--- out
0
1
--- status 0

=== -S is true for a socket and false for a regular file [B6]
--- setup
touch plain
--- run
test -S plain; echo $?
--- out
1
--- status 0

=== -c and -b classify device files [B6]
--- run
test -c /dev/null; echo $?
test -b /dev/null; echo $?
--- out
0
1
--- status 0

=== -p is true for a fifo [B6]
--- setup
mkfifo apipe
touch plain
--- run
test -p apipe; echo $?
test -p plain; echo $?
--- out
0
1
--- status 0

=== negation with ! [B6]
--- run
test ! -e nothing; echo $?
test ! -e .; echo $?
test ! ""; echo $?
--- out
0
1
0
--- status 0

=== -a and -o combine expressions [B6]
--- run
test -d . -a -e .; echo $?
test -d . -a -e nothing; echo $?
test -d nothing -o -e .; echo $?
test -d nothing -o -e nothing; echo $?
--- out
0
1
0
1
--- status 0

=== parentheses group expressions [B6]
--- run
test \( -d . -o -e nothing \) -a ! -e nothing; echo $?
--- out
0
--- status 0

=== test is usable as a condition [B6 F2]
--- run
if test -d .; then echo yes; else echo no; fi
if [ -e nothing ]; then echo yes; else echo no; fi
--- out
yes
no
--- status 0

=== an unquoted empty variable in a comparison is a usage error [B6]
# The classic footgun: `test $x = y` with x unset becomes `test = y`.
# Quoting it is the user's job; the shell must still report the malformed
# expression rather than guessing.
--- run
unset x
test $x = y 2>/dev/null; echo $?
test "$x" = y; echo $?
--- out
2
1
--- status 0

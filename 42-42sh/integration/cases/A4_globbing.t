# A4 — full globbing (POSIX §2.14 pattern matching + §2.13 pathname
# expansion). The matcher itself is unit-tested in
# unit/shellutil/test_ft_pattern_match.c; these cases cover the parts that
# only exist at the shell level: sorting, the leading-dot rule, the slash
# rule, and what happens when nothing matches.

=== star matches files in the current directory [A4]
--- setup
touch a.c b.c c.h
--- run
echo *.c
--- out
a.c b.c
--- status 0

=== matches are sorted [A4]
--- setup
touch zebra alpha middle
--- run
echo [azm]*
--- out
alpha middle zebra
--- status 0

=== question mark matches exactly one character [A4]
--- setup
touch a ab abc
--- run
echo ??
--- out
ab
--- status 0

=== bracket expressions select from a set [A4]
--- setup
touch f1 f2 f3 fx
--- run
echo f[13]
--- out
f1 f3
--- status 0

=== bracket ranges work [A4]
--- setup
touch f1 f2 f5 f9
--- run
echo f[2-5]
--- out
f2 f5
--- status 0

=== negated bracket expressions work [A4]
--- setup
touch fa fb fc
--- run
echo f[!ab]
--- out
fc
--- status 0

=== POSIX requires an unmatched pattern to be left alone [A4]
--- run
echo *.nomatch
--- out
*.nomatch
--- status 0

=== a partially matching pattern list expands only what matched [A4]
--- setup
touch real.c
--- run
echo *.c *.nomatch
--- out
real.c *.nomatch
--- status 0

=== a leading dot is not matched by a leading star [A4]
--- setup
touch visible .hidden
--- run
echo *
--- out
visible
--- status 0

=== a leading dot must be given literally [A4]
--- setup
touch .hidden visible
--- run
echo .*hidden
--- out
.hidden
--- status 0

=== a leading dot is not matched by a leading question mark [A4]
--- setup
touch .x ay
--- run
echo ?y
--- out
ay
--- status 0

=== wildcards do not match a slash [A4]
--- setup
mkdir -p dir
touch dir/file top
--- run
echo *
--- out
dir top
--- status 0

=== a pattern can span directories with explicit slashes [A4]
--- setup
mkdir -p dir
touch dir/one.c dir/two.c dir/three.h
--- run
echo dir/*.c
--- out
dir/one.c dir/two.c
--- status 0

=== a pattern can wildcard the directory component [A4]
--- setup
mkdir -p d1 d2
touch d1/x.c d2/x.c
--- run
echo d?/x.c
--- out
d1/x.c d2/x.c
--- status 0

=== globbing happens after variable expansion [A4]
--- setup
touch p1.txt p2.txt
--- env PAT=p
--- run
echo ${PAT}*.txt
--- out
p1.txt p2.txt
--- status 0

=== a quoted pattern is not a pattern [A4]
--- setup
touch a.c b.c
--- run
echo '*.c'
echo "*.c"
--- out
*.c
*.c
--- status 0

=== an escaped metacharacter is not a pattern [A4]
--- setup
touch a.c
--- run
echo \*.c
--- out
*.c
--- status 0

=== a backslash inside a pattern escapes the next character [A4]
--- setup
touch 'star*file' starXfile
--- run
echo star\*file
--- out
star*file
--- status 0

=== the result of an expansion is not re-globbed [A4]
--- setup
touch a.c b.c
--- env STAR=*
--- run
echo "$STAR"
--- out
*
--- status 0

=== a non-interactive shell does not glob redirection targets [A4]
# POSIX §2.7: the redirection word gets tilde, parameter, command and
# arithmetic expansion plus quote removal — but "pathname expansion shall not
# be performed on the word by a non-interactive shell; an interactive shell
# may perform it". So this creates a file literally named *.log.
# minishell DID glob redirect targets (glob_redirects.c). If you carry that
# code over, gate it on isatty or this case fails.
--- setup
touch only.log
--- run
echo appended >> *.log
cat only.log
ls
--- out
*.log
only.log
--- status 0

=== each match is a separate word even with spaces in the name [A4]
--- setup
touch 'a file.txt' 'b file.txt'
--- run
for f in *.txt; do printf '[%s]' "$f"; done
echo
--- out
[a file.txt][b file.txt]
--- status 0

=== globbing an empty directory pattern leaves the pattern [A4]
--- setup
mkdir -p empty
--- run
echo empty/*
--- out
empty/*
--- status 0

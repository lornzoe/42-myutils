# Baseline: the mandatory behaviour 42SH_TODO says to port from minishell as
# the foundation for everything else. If these fail, nothing above them can
# be trusted, so they're tagged BASE and enabled in stages.conf from day one.

=== echo prints its arguments separated by single spaces [BASE]
--- run
echo hello world
--- out
hello world
--- status 0
--- err-empty

=== echo with no arguments prints an empty line [BASE]
--- run
echo
--- out

--- status 0

=== true and false set the exit status [BASE]
--- run
true
echo $?
false
echo $?
--- out
0
1
--- status 0

=== the exit status of the last command becomes the shell's [BASE]
--- run
false
--- status 1

=== a command that does not exist exits 127 and says so [BASE]
--- run
this_command_does_not_exist_42sh
--- status 127
--- err-nonempty

=== $? survives into the next command [BASE]
--- run
this_command_does_not_exist_42sh 2>/dev/null
echo "status was $?"
--- out
status was 127
--- status 0

=== a pipeline connects stdout to stdin [BASE]
--- run
echo hello | cat
--- out
hello
--- status 0

=== a pipeline's exit status is its last command's [BASE]
--- run
false | true
echo $?
true | false
echo $?
--- out
0
1
--- status 0

=== a multi stage pipeline works [BASE]
--- run
printf 'c\na\nb\n' | sort | head -n 2 | tr a-z A-Z
--- out
A
B
--- status 0

=== output redirection creates and truncates [BASE]
--- run
echo first > f
echo second > f
cat f
--- out
second
--- status 0

=== append redirection adds to the end [BASE]
--- run
echo one > f
echo two >> f
cat f
--- out
one
two
--- status 0

=== input redirection feeds a command [BASE]
--- setup
printf 'alpha\nbeta\n' > input.txt
--- run
cat < input.txt
--- out
alpha
beta
--- status 0

=== redirecting to an unwritable path fails with a diagnostic [BASE]
--- run
echo x > /nonexistent_directory_42sh/file
--- err-nonempty
--- status nonzero

=== a heredoc feeds literal lines [BASE]
--- run
cat <<EOF
line one
line two
EOF
--- out
line one
line two
--- status 0

=== a heredoc expands variables by default [BASE]
--- env GREETING=hello
--- run
cat <<EOF
$GREETING there
EOF
--- out
hello there
--- status 0

=== a quoted heredoc delimiter suppresses expansion [BASE]
--- env GREETING=hello
--- run
cat <<'EOF'
$GREETING there
EOF
--- out
$GREETING there
--- status 0

=== and-and runs the right side only on success [BASE]
--- run
true && echo ran
false && echo not-ran
--- out
ran
--- status 1

=== or-or runs the right side only on failure [BASE]
--- run
false || echo ran
true || echo not-ran
--- out
ran
--- status 0

=== and-and and or-or associate left to right [BASE]
--- run
true && echo a || echo b
false && echo c || echo d
--- out
a
d
--- status 0

=== single quotes suppress expansion [BASE]
--- env NAME=world
--- run
echo '$NAME'
--- out
$NAME
--- status 0

=== double quotes expand but keep spacing [BASE]
--- env NAME=world
--- run
echo "hello   $NAME"
--- out
hello   world
--- status 0

=== unquoted words are split on whitespace [BASE]
--- run
echo    a     b       c
--- out
a b c
--- status 0

=== an unset variable expands to nothing [BASE]
--- run
echo "[$THIS_IS_NOT_SET]"
--- out
[]
--- status 0

=== an unset variable as a bare word disappears entirely [BASE]
--- run
printf '[%s]' a $THIS_IS_NOT_SET b
echo
--- out
[a][b]
--- status 0

=== cd changes the working directory and pwd reports it [BASE]
--- setup
mkdir -p sub/deeper
--- run
cd sub/deeper
pwd | sed 's|.*/\(sub/deeper\)$|\1|'
--- out
sub/deeper
--- status 0

=== cd to a nonexistent directory fails without moving [BASE]
--- setup
mkdir -p here
--- run
cd here
cd /nonexistent_directory_42sh 2>/dev/null || echo "cd failed"
pwd | sed 's|.*/||'
--- out
cd failed
here
--- status 0

=== export makes a variable visible to a child [BASE]
--- run
export EXPORTED=yes
env | grep '^EXPORTED='
--- out
EXPORTED=yes
--- status 0

=== unset removes a variable [BASE]
--- run
export GOING=away
unset GOING
echo "[$GOING]"
env | grep -c '^GOING=' || true
--- out
[]
0
--- status 0

=== exit takes a status [BASE]
--- run
exit 42
echo never printed
--- out
--- status 42

=== exit with no argument reports the previous status [BASE]
--- run
false
exit
--- status 1

=== empty input exits cleanly [BASE]
--- run
--- out
--- status 0

=== blank lines and comments are ignored [BASE]
--- run

# a comment

echo done   # trailing comment
--- out
done
--- status 0

=== a command reads only its own stdin from a pipeline [BASE]
--- run
printf 'a\nb\nc\n' | head -n 1
--- out
a
--- status 0

=== redirection and pipes combine [BASE]
--- setup
printf 'x\ny\n' > src.txt
--- run
cat < src.txt | tr a-z A-Z > out.txt
cat out.txt
--- out
X
Y
--- status 0

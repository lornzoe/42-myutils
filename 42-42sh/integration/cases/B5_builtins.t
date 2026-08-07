# B5 — `type`, `set`, and the POSIX-options pass over the builtins that were
# ported from minishell. minishell's README explicitly scoped `cd -` and
# `cd ~` out; they are back in scope here, along with cd/pwd -L/-P,
# export -p, unset -v/-f and set's operand form.
#
# The option parsing itself is unit-tested in unit/libft/test_ft_getflags.c.

=== type reports a builtin as a builtin [B5]
--- run
type cd | grep -c builtin
--- out
1
--- status 0

=== type reports an external command with its path [B5]
--- run
type ls | grep -c '/ls'
--- out
1
--- status 0

=== type of an unknown name fails [B5]
# POSIX only requires "greater than zero" here — dash says 127, bash says 1.
--- run
type no_such_command_42sh >/dev/null 2>&1 || echo "type failed as expected"
--- out
type failed as expected
--- status 0

=== type accepts several operands [B5]
--- run
type cd echo >/dev/null
echo $?
--- out
0
--- status 0

=== set with no arguments lists shell variables [B5]
# The output has to be re-inputtable, so quoting the value is allowed and
# dash does exactly that (myvariable='myvalue'). Only the name= part is
# pinned here; the round trip is checked by the export -p case below.
--- run
myvariable=myvalue
set | grep -c '^myvariable='
--- out
1
--- status 0

=== set -- replaces the positional parameters [B5]
--- run
set -- one two three
echo $#
echo $1 $2 $3
--- out
3
one two three
--- status 0

=== set -- with no operands clears the positional parameters [B5]
--- run
set -- a b c
set --
echo $#
--- out
0
--- status 0

=== set -- protects a leading dash operand [B5]
--- run
set -- -x
echo $1
--- out
-x
--- status 0

=== $@ and $* expand the positional parameters [B5]
--- run
set -- a b c
printf '[%s]' "$@"
echo
printf '[%s]' "$*"
echo
--- out
[a][b][c]
[a b c]
--- status 0

=== pwd prints an absolute path [B5]
--- run
pwd | cut -c1
--- out
/
--- status 0

=== cd with no argument goes to HOME [B5]
--- setup
mkdir -p target
--- run
cd target
HOME=$PWD
cd /
cd
pwd | sed 's|.*/||'
--- out
target
--- status 0

=== cd - returns to the previous directory and prints it [B5]
--- setup
mkdir -p first second
--- run
cd first
cd ../second
cd - > /dev/null
pwd | sed 's|.*/||'
--- out
first
--- status 0

=== cd - swaps back and forth [B5]
--- setup
mkdir -p a b
--- run
cd a
cd ../b
cd - >/dev/null
cd - >/dev/null
pwd | sed 's|.*/||'
--- out
b
--- status 0

=== cd - prints the new directory to stdout [B5]
--- setup
mkdir -p one two
--- run
cd one
cd ../two
cd - | sed 's|.*/||'
--- out
one
--- status 0

=== OLDPWD is set by cd [B5]
--- setup
mkdir -p from to
--- run
cd from
cd ../to
echo $OLDPWD | sed 's|.*/||'
--- out
from
--- status 0

=== cd -L keeps the logical path through a symlink [B5]
--- setup
mkdir -p real/deeper
ln -s real link
--- run
cd -L link/deeper
pwd -L | sed 's|.*/\(link/deeper\)$|\1|'
--- out
link/deeper
--- status 0

=== cd -P resolves the symlink [B5]
--- setup
mkdir -p real/deeper
ln -s real link
--- run
cd -P link/deeper
pwd | sed 's|.*/\(real/deeper\)$|\1|'
--- out
real/deeper
--- status 0

=== under -L, cd .. is lexical [B5]
--- setup
mkdir -p real/deeper
ln -s real link
--- run
cd -L link/deeper
cd -L ..
pwd -L | sed 's|.*/||'
--- out
link
--- status 0

=== under -P, cd .. follows the real tree [B5]
--- setup
mkdir -p outer/real/deeper
ln -s real outer/link
--- run
cd outer
cd -P link/deeper
cd -P ..
pwd | sed 's|.*/||'
--- out
real
--- status 0

=== pwd -P resolves symlinks and pwd -L does not [B5]
--- setup
mkdir -p real
ln -s real link
--- run
cd -L link
pwd -L | sed 's|.*/||'
pwd -P | sed 's|.*/||'
--- out
link
real
--- status 0

=== export -p output is re-inputtable [B5]
--- run
export TRICKY="a b 'c'"
export -p | grep TRICKY > saved
unset TRICKY
. ./saved
printf '[%s]\n' "$TRICKY"
--- out
[a b 'c']
--- status 0

=== export with no arguments behaves like export -p [B5]
--- run
export SOMEVAR=1
export | grep -c SOMEVAR
--- out
1
--- status 0

=== unset -v removes a variable [B5]
--- run
x=1
unset -v x
echo "[$x]"
--- out
[]
--- status 0

=== unset -- protects an operand starting with a dash [B5]
--- run
x=1
unset -- x
echo "[$x]"
--- out
[]
--- status 0

=== an unknown option to a builtin is an error [B5]
--- run
cd -Q 2>/dev/null
echo $?
--- out
2
--- status 0

=== echo -n suppresses the trailing newline [B5]
--- run
echo -n no-newline
echo done
--- out
no-newlinedone
--- status 0

=== a lone dash is an operand, not an option [B5]
--- run
printf '[%s]\n' -
--- out
[-]
--- status 0

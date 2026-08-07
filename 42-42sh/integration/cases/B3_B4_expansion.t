# B3 — ${} expansion including ${?} (POSIX §2.6.2)
# B4 — tilde expansion and the parameter modifiers (POSIX §2.6.1, §2.6.2)
#
# The modifiers pair with unit/shellutil/test_ft_pattern_affix.c: the
# ${p#pat} family is that function plus the plumbing tested here.

=== braces delimit the parameter name [B3]
--- run
x=value
echo ${x}
echo ${x}suffix
--- out
value
valuesuffix
--- status 0

=== without braces the longest valid name wins [B3]
--- run
x=short
xsuffix=long
echo $xsuffix
--- out
long
--- status 0

=== ${?} is the exit status [B3]
--- run
false
echo ${?}
true
echo ${?}
--- out
1
0
--- status 0

=== $$ is a positive number [B3]
--- run
case $$ in
	[1-9]*) echo looks-like-a-pid ;;
	*) echo bad ;;
esac
--- out
looks-like-a-pid
--- status 0

=== ${#x} is the length in characters [B4]
--- run
x=hello
echo ${#x}
y=""
echo ${#y}
--- out
5
0
--- status 0

=== ${x:-word} substitutes when unset or empty [B4]
--- run
unset x
echo ${x:-default}
x=
echo ${x:-default}
x=set
echo ${x:-default}
--- out
default
default
set
--- status 0

=== ${x-word} substitutes only when unset, not when empty [B4]
--- run
unset x
echo "[${x-default}]"
x=
echo "[${x-default}]"
--- out
[default]
[]
--- status 0

=== ${x:-word} does not assign [B4]
--- run
unset x
echo ${x:-default}
echo "[$x]"
--- out
default
[]
--- status 0

=== ${x:=word} assigns and substitutes [B4]
--- run
unset x
echo ${x:=assigned}
echo $x
--- out
assigned
assigned
--- status 0

=== ${x:+word} substitutes only when set and non-empty [B4]
--- run
unset x
echo "[${x:+alt}]"
x=
echo "[${x:+alt}]"
x=here
echo "[${x:+alt}]"
--- out
[]
[]
[alt]
--- status 0

=== ${x:?message} errors out when unset [B4]
--- run
unset x
echo ${x:?is required}
echo not reached
--- out
--- err-nonempty
--- status nonzero

=== ${x:?message} passes through when set [B4]
--- run
x=fine
echo ${x:?is required}
--- out
fine
--- status 0

=== the word in a modifier is itself expanded [B4]
--- run
unset x
other=from-other
echo ${x:-$other}
--- out
from-other
--- status 0

=== ${x#pat} strips the shortest matching prefix [B4]
--- run
p=/usr/local/bin/gcc
echo ${p#*/}
--- out
usr/local/bin/gcc
--- status 0

=== ${x##pat} strips the longest matching prefix [B4]
--- run
p=/usr/local/bin/gcc
echo ${p##*/}
--- out
gcc
--- status 0

=== ${x%pat} strips the shortest matching suffix [B4]
--- run
p=/usr/local/bin/gcc
echo ${p%/*}
--- out
/usr/local/bin
--- status 0

=== ${x%%pat} strips the longest matching suffix [B4]
--- run
p=a.b.c.d
echo ${p%%.*}
--- out
a
--- status 0

=== a modifier pattern that does not match strips nothing [B4]
--- run
p=filename
echo ${p#nomatch}
echo ${p%nomatch}
--- out
filename
filename
--- status 0

=== modifier patterns use full pattern notation [B4]
--- run
p=file123.txt
echo ${p%.[a-z][a-z][a-z]}
echo ${p#file}
--- out
file123
123.txt
--- status 0

=== the extension swap idiom [B4]
--- run
src=main.c
echo ${src%.c}.o
--- out
main.o
--- status 0

=== tilde alone expands to HOME [B4]
--- env HOME=/tmp/fakehome
--- run
echo ~
--- out
/tmp/fakehome
--- status 0

=== tilde followed by a slash expands [B4]
--- env HOME=/tmp/fakehome
--- run
echo ~/sub/dir
--- out
/tmp/fakehome/sub/dir
--- status 0

=== a tilde not at the start of a word is literal [B4]
--- env HOME=/tmp/fakehome
--- run
echo a~
echo a~/b
--- out
a~
a~/b
--- status 0

=== a quoted tilde is literal [B4]
--- env HOME=/tmp/fakehome
--- run
echo '~'
echo "~"
--- out
~
~
--- status 0

=== tilde expands on the right of an assignment [B4]
--- env HOME=/tmp/fakehome
--- run
p=~/x
echo $p
--- out
/tmp/fakehome/x
--- status 0

=== an unknown user tilde is left alone [B4]
--- run
echo ~no_such_user_42sh_exists
--- out
~no_such_user_42sh_exists
--- status 0

=== expansions inside double quotes still happen [B3]
--- run
x=world
echo "hello ${x}"
--- out
hello world
--- status 0

=== expansions inside single quotes do not happen [B3]
--- run
x=world
echo '${x}'
--- out
${x}
--- status 0

=== a bad substitution is a syntax error [B3]
--- run
echo ${
--- err-nonempty
--- status nonzero

=== braces nest with other expansions [B3 B4 C1]
--- run
unset x
echo ${x:-$(echo from-substitution)}
--- out
from-substitution
--- status 0

=== the result of an expansion is field split when unquoted [B3]
--- run
x="a b"
printf '[%s]' ${x}
echo
--- out
[a][b]
--- status 0

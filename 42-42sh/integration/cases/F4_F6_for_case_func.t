# F4 — for ... in ... do ... done
# F5 — case ... esac  (pattern matching reuses the A4 matcher directly)
# F6 — function definitions, invocation, positional parameters, return
#
# 42SH_TODO on F6: it runs in the current shell environment (not forked),
# needs positional parameters scoped to the call, and `return` must unwind
# only the function body. "The parameter scoping is the part that will bite."

# -------------------------------------------------------------------- F4 ---

=== for iterates a literal word list [F4]
--- run
for x in a b c; do echo $x; done
--- out
a
b
c
--- status 0

=== for over an empty list runs zero times [F4]
--- run
for x in; do echo never; done
echo after
--- out
after
--- status 0

=== the loop variable keeps its last value after the loop [F4]
--- run
for x in a b c; do :; done
echo $x
--- out
c
--- status 0

=== for with no `in` iterates the positional parameters [F4]
--- run
set -- one two
for x; do echo $x; done
--- out
one
two
--- status 0

=== the word list is field split [F4]
--- run
words="a b c"
for x in $words; do echo $x; done
--- out
a
b
c
--- status 0

=== a quoted word stays one iteration [F4]
--- run
for x in "a b" c; do echo "[$x]"; done
--- out
[a b]
[c]
--- status 0

=== the word list is glob expanded [F4 A4]
--- setup
touch f1.txt f2.txt
--- run
for f in *.txt; do echo $f; done
--- out
f1.txt
f2.txt
--- status 0

=== the word list is expanded once, before the first iteration [F4]
--- run
list="a b"
for x in $list; do
	list="changed"
	echo $x
done
--- out
a
b
--- status 0

=== break and continue work in a for loop [F4 F3]
--- run
for x in 1 2 3 4 5; do
	if [ $x = 2 ]; then continue; fi
	if [ $x = 4 ]; then break; fi
	echo $x
done
--- out
1
3
--- status 0

=== a for loop can be piped and redirected [F4]
--- run
for x in b a c; do echo $x; done | sort > sorted.txt
cat sorted.txt
--- out
a
b
c
--- status 0

=== for loops nest [F4]
--- run
for a in 1 2; do
	for b in x y; do
		echo "$a$b"
	done
done
--- out
1x
1y
2x
2y
--- status 0

# -------------------------------------------------------------------- F5 ---

=== case picks the first matching pattern [F5]
--- run
x=b
case $x in
	a) echo matched-a ;;
	b) echo matched-b ;;
	c) echo matched-c ;;
esac
--- out
matched-b
--- status 0

=== case falls through to the catch-all [F5]
--- run
x=zzz
case $x in
	a) echo matched-a ;;
	*) echo default ;;
esac
--- out
default
--- status 0

=== case with no match runs nothing and exits zero [F5]
--- run
case nomatch in
	a) echo a ;;
esac
echo $?
--- out
0
--- status 0

=== alternative patterns are separated by a pipe [F5]
--- run
for x in y Y n; do
	case $x in
		y|Y) echo yes ;;
		n|N) echo no ;;
	esac
done
--- out
yes
yes
no
--- status 0

=== case patterns use the full glob notation [F5 A4]
--- run
for x in main.c main.h main.o; do
	case $x in
		*.[ch]) echo "source: $x" ;;
		*) echo "other: $x" ;;
	esac
done
--- out
source: main.c
source: main.h
other: main.o
--- status 0

=== bracket expressions and question marks work in case patterns [F5]
--- run
case abc in
	?b?) echo three-with-b ;;
esac
case 5 in
	[0-9]) echo digit ;;
esac
--- out
three-with-b
digit
--- status 0

=== only the first matching branch runs [F5]
--- run
case abc in
	a*) echo first ;;
	*c) echo second ;;
esac
--- out
first
--- status 0

=== a quoted pattern matches literally [F5]
--- run
case '*' in
	"*") echo literal-star ;;
	*) echo wildcard ;;
esac
--- out
literal-star
--- status 0

=== the case word is expanded before matching [F5]
--- run
x=hello
case $x in
	hello) echo expanded ;;
	'$x') echo not-expanded ;;
esac
--- out
expanded
--- status 0

=== the exit status of case is that of the branch that ran [F5]
--- run
case x in
	x) false ;;
esac
echo $?
--- out
1
--- status 0

=== case bodies may hold several commands [F5]
--- run
case x in
	x)
		echo one
		echo two
		;;
esac
--- out
one
two
--- status 0

=== an empty case body is allowed [F5]
--- run
case x in
	x) ;;
esac
echo $?
--- out
0
--- status 0

# -------------------------------------------------------------------- F6 ---

=== a function is defined and called [F6]
--- run
greet() { echo hello; }
greet
--- out
hello
--- status 0

=== a function sees its own positional parameters [F6]
--- run
show() { echo "$1 $2"; }
show a b
--- out
a b
--- status 0

=== $# inside a function counts the function's arguments [F6]
--- run
count() { echo $#; }
count a b c
count
--- out
3
0
--- status 0

=== $@ inside a function is the function's arguments [F6]
--- run
each() { printf '[%s]' "$@"; echo; }
each a "b c" d
--- out
[a][b c][d]
--- status 0

=== the caller's positional parameters are restored afterwards [F6]
# The part 42SH_TODO warns will bite: the call has to save and restore the
# parameter list, which is what ft_strv_dup exists for (LIBFT_42SH.md §8.2).
--- run
set -- outer1 outer2
inner() { echo "inner: $1"; }
inner replaced
echo "outer: $1 $2"
echo "count: $#"
--- out
inner: replaced
outer: outer1 outer2
count: 2
--- status 0

=== a function runs in the current shell, so assignments persist [F6]
--- run
setit() { x=set-by-function; }
setit
echo $x
--- out
set-by-function
--- status 0

=== a function's cd moves the calling shell [F6]
--- setup
mkdir -p sub
--- run
before=$(pwd)
go() { cd sub; }
go
test "$(pwd)" != "$before" && echo moved
--- out
moved
--- status 0

=== the exit status of a function is that of its last command [F6]
--- run
f() { true; }
f
echo $?
g() { false; }
g
echo $?
--- out
0
1
--- status 0

=== return sets the exit status and leaves the function [F6]
--- run
f() { return 7; echo not reached; }
f
echo $?
--- out
7
--- status 0

=== return with no argument uses the last command's status [F6]
--- run
f() { false; return; }
f
echo $?
--- out
1
--- status 0

=== return unwinds only the function, not the shell [F6]
--- run
f() { return 1; }
f
echo still running
--- out
still running
--- status 0

=== return from inside a loop inside a function exits the function [F6 F3]
--- run
f() {
	for x in 1 2 3; do
		if [ $x = 2 ]; then return 5; fi
		echo $x
	done
	echo not reached
}
f
echo $?
--- out
1
5
--- status 0

=== functions can call other functions [F6]
--- run
inner() { echo "inner($1)"; }
outer() { inner "from-outer"; }
outer
--- out
inner(from-outer)
--- status 0

=== functions recurse and each level has its own parameters [F6]
--- run
countdown() {
	if [ "$1" -le 0 ]; then echo liftoff; return 0; fi
	echo "$1"
	countdown $(( $1 - 1 ))
}
countdown 3
--- out
3
2
1
liftoff
--- status 0

=== a function can be redirected as a unit [F6]
--- run
f() { echo one; echo two; }
f > fout.txt
cat fout.txt
--- out
one
two
--- status 0

=== a function body can contain a command substitution [F6 C1]
--- run
f() { echo "got $(echo inner)"; }
f
--- out
got inner
--- status 0

=== a function shadows an external command of the same name [F6]
--- run
ls() { echo "shadowed"; }
ls
--- out
shadowed
--- status 0

=== redefining a function replaces the old one [F6]
--- run
f() { echo first; }
f() { echo second; }
f
--- out
second
--- status 0

=== a function defined inside a subshell does not escape it [F6 C2]
--- run
(f() { echo inner; }; f)
f 2>/dev/null || echo "not defined out here"
--- out
inner
not defined out here
--- status 0

=== a function name that collides with a reserved word is an error [F6 F1]
--- run
if() { echo nope; }
--- err-nonempty
--- status nonzero

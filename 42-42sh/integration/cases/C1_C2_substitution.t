# C1 — command substitution $() (POSIX §2.6.3)
# C2 — real subshells () and {} grouping (POSIX §2.9.4)
#
# 42SH_TODO on C1: replicate minishell's lazy per-node expansion timing —
# fork, capture stdout through a pipe, splice the result back in.
# On C2: minishell parses () only as AND/OR grouping, with no isolated
# variable or fd scope, so the semantics below are all new.

=== command substitution captures stdout [C1]
--- run
echo "today is $(echo Tuesday)"
--- out
today is Tuesday
--- status 0

=== the backquote form works too [C1]
--- run
echo "value is `echo backquoted`"
--- out
value is backquoted
--- status 0

=== trailing newlines are stripped from the result [C1]
--- run
printf '[%s]\n' "$(printf 'a\n\n\n')"
--- out
[a]
--- status 0

=== interior newlines are kept [C1]
--- run
printf '[%s]\n' "$(printf 'a\nb\n')"
--- out
[a
b]
--- status 0

=== an unquoted substitution is field split [C1]
--- run
printf '[%s]' $(printf 'a b c')
echo
--- out
[a][b][c]
--- status 0

=== a quoted substitution is one field [C1]
--- run
printf '[%s]' "$(printf 'a b c')"
echo
--- out
[a b c]
--- status 0

=== an empty result expands to nothing [C1]
--- run
printf '[%s]' x $(true) y
echo
printf '[%s]\n' "$(true)"
--- out
[x][y]
[]
--- status 0

=== the exit status of the substituted command is available [C1]
--- run
x=$(false)
echo $?
x=$(true)
echo $?
--- out
1
0
--- status 0

=== a substitution runs in a subshell and cannot change the parent [C1]
--- run
x=parent
y=$(x=child; echo $x)
echo $y
echo $x
--- out
child
parent
--- status 0

=== substitutions nest [C1]
--- run
echo $(echo $(echo inner))
--- out
inner
--- status 0

=== a substitution can contain quotes and pipes [C1]
--- run
echo "$(printf 'b\na\n' | sort | tr '\n' '-')"
--- out
a-b-
--- status 0

=== a substitution works in an assignment [C1]
--- run
x=$(echo assigned)
echo $x
--- out
assigned
--- status 0

=== a substitution works in a redirection target [C1]
--- run
echo content > $(echo target.txt)
cat target.txt
--- out
content
--- status 0

=== a substitution inside a heredoc is expanded [C1]
--- run
cat <<EOF
value: $(echo substituted)
EOF
--- out
value: substituted
--- status 0

=== a substitution is not performed inside single quotes [C1]
--- run
echo '$(echo nope)'
--- out
$(echo nope)
--- status 0

=== stderr of a substituted command is not captured [C1]
--- run
x=$(echo out; echo err >&2)
echo "[$x]"
--- out
[out]
--- err
err
--- status 0

=== parentheses run a subshell with its own variable scope [C2]
--- run
x=outer
(x=inner; echo "inside: $x")
echo "outside: $x"
--- out
inside: inner
outside: outer
--- status 0

=== a subshell's cd does not move the parent [C2]
--- setup
mkdir -p sub
--- run
before=$(pwd)
(cd sub)
after=$(pwd)
test "$before" = "$after" && echo unchanged
--- out
unchanged
--- status 0

=== a subshell's exit status propagates [C2]
--- run
(exit 7)
echo $?
--- out
7
--- status 0

=== exit inside a subshell exits only the subshell [C2]
--- run
(exit 3)
echo still running
--- out
still running
--- status 0

=== braces group without forking, so assignments persist [C2]
--- run
x=outer
{ x=inner; }
echo $x
--- out
inner
--- status 0

=== braces group for redirection [C2]
--- run
{ echo one; echo two; } > grouped
cat grouped
--- out
one
two
--- status 0

=== a subshell can be redirected as a unit [C2]
--- run
(echo a; echo b) > sub.txt
cat sub.txt
--- out
a
b
--- status 0

=== a group can be piped as a unit [C2]
--- run
{ echo b; echo a; } | sort
--- out
a
b
--- status 0

=== subshells nest [C2]
--- run
x=1
(x=2; (x=3; echo $x); echo $x)
echo $x
--- out
3
2
1
--- status 0

=== a subshell inherits exported and unexported variables [C2]
--- run
x=inherited
(echo $x)
--- out
inherited
--- status 0

=== fd changes inside a subshell do not escape it [C2]
--- run
(exec > redirected.txt; echo inside)
echo outside
cat redirected.txt
--- out
outside
inside
--- status 0

=== braces need a terminator before the closing brace [C2]
--- run
{ echo a }
--- err-nonempty
--- status nonzero

=== an empty subshell is a syntax error [C2]
--- run
()
--- err-nonempty
--- status nonzero

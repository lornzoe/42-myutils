# B1 — internal shell variable table (POSIX §2.5), distinct from the
#      environment: a shell variable that isn't exported has no minishell
#      equivalent to port.
# B2 — name=value assignment and the per-command assignment prefix
#      (POSIX §2.9.1).

=== an assignment creates a shell variable [B1 B2]
--- run
x=hello
echo $x
--- out
hello
--- status 0

=== an assignment on its own succeeds [B1 B2]
--- run
x=hello
echo $?
--- out
0
--- status 0

=== a shell variable is NOT in the environment of a child [B1]
--- run
x=hello
env | grep -c '^x=' || true
--- out
0
--- status 0

=== export promotes a shell variable into the environment [B1]
--- run
x=hello
export x
env | grep '^x='
--- out
x=hello
--- status 0

=== assigning to an already exported variable keeps it exported [B1]
--- run
export x=first
x=second
env | grep '^x='
--- out
x=second
--- status 0

=== reassignment overwrites [B2]
--- run
x=1
x=2
echo $x
--- out
2
--- status 0

=== an empty value is a valid assignment [B2]
--- run
x=
echo "[$x]"
--- out
[]
--- status 0

=== a quoted value keeps its spaces as one value [B2]
--- run
x="a b c"
printf '[%s]\n' "$x"
--- out
[a b c]
--- status 0

=== an unquoted expansion is field split [B2]
--- run
x="a b c"
printf '[%s]' $x
echo
--- out
[a][b][c]
--- status 0

=== a quoted expansion is one field [B2]
--- run
x="a b c"
printf '[%s]' "$x"
echo
--- out
[a b c]
--- status 0

=== the value may contain an equals sign [B2]
--- run
x=a=b=c
echo $x
--- out
a=b=c
--- status 0

=== underscore and digits are valid in names after the first character [B2]
--- run
_x=1
x_2=2
echo $_x $x_2
--- out
1 2
--- status 0

=== a word starting with a digit is not an assignment [B2]
--- run
1x=nope
--- err-nonempty
--- status nonzero

=== an assignment prefix applies only to that command [B2]
--- run
x=outer
x=inner env | grep '^x='
echo $x
--- out
x=inner
outer
--- status 0

=== a prefix on a command does not leak into the next one [B2]
--- run
FOO=bar env | grep -c '^FOO=' || true
env | grep -c '^FOO=' || true
--- out
1
0
--- status 0

=== several assignment prefixes may be stacked [B2]
--- run
A=1 B=2 env | grep -E '^(A|B)=' | sort
--- out
A=1
B=2
--- status 0

=== a prefix is exported to the command even if the variable was unset [B2]
--- run
NEWVAR=x env | grep '^NEWVAR='
--- out
NEWVAR=x
--- status 0

=== the value of a prefix is expanded before the command runs [B2]
--- run
inner=value
OUTER=$inner env | grep '^OUTER='
--- out
OUTER=value
--- status 0

=== whether one prefix can see an earlier one is unspecified [B2]
# `A=1 B=$A cmd`: POSIX §2.9.1 leaves the order in which assignments are
# expanded unspecified. bash and dash both make B=1, so matching them is a
# reasonable choice — but it isn't a conformance requirement, and pinning it
# here would test an arbitrary decision rather than the standard. Recorded so
# it reads as considered rather than missed.
--- skip unspecified by POSIX; see the comment in the case file

=== a prefix on a builtin does not persist [B2]
--- run
x=first
x=second true
echo $x
--- out
first
--- status 0

=== variables persist across commands in the same shell [B1]
--- run
x=1
true
echo $x
--- out
1
--- status 0

=== a variable set in a pipeline stage does not escape it [B1]
--- run
x=outer
echo hi | { x=inner; cat >/dev/null; }
echo $x
--- out
outer
--- status 0

=== unset removes a shell variable [B1]
--- run
x=1
unset x
echo "[$x]"
--- out
[]
--- status 0

=== unsetting something that was never set is fine [B1]
--- run
unset never_was_set
echo $?
--- out
0
--- status 0

=== $? is not a variable you can assign to [B1]
--- run
?=1
--- err-nonempty
--- status nonzero

=== the value of an assignment undergoes tilde and parameter expansion [B2 B4]
--- env OTHER=xyz
--- run
x=pre-$OTHER-post
echo $x
--- out
pre-xyz-post
--- status 0

=== an assignment value is not field split or globbed [B2]
--- setup
touch g1 g2
--- run
x=*
printf '[%s]\n' "$x"
y="a   b"
printf '[%s]\n' "$y"
--- out
[*]
[a   b]
--- status 0

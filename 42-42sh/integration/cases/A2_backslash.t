# A2 — the backslash inhibitor (POSIX §2.2.1), plus the quoting rules it
# lives alongside (§2.2.2, §2.2.3). 42SH_TODO notes minishell has no
# backslash handling at all, so all of this is new code.
#
# The rule: outside quotes, an unquoted backslash preserves the literal value
# of the character that follows, and is itself removed. Inside double quotes
# it is special only before  $ ` " \  and newline. Inside single quotes it is
# an ordinary character.

=== backslash escapes a space so it does not split words [A2]
--- run
printf '[%s]\n' one\ word
--- out
[one word]
--- status 0

=== backslash escapes a dollar sign [A2]
--- env NAME=world
--- run
echo \$NAME
--- out
$NAME
--- status 0

=== backslash escapes a quote character [A2]
--- run
echo \'
echo \"
--- out
'
"
--- status 0

=== backslash escapes itself [A2]
--- run
printf '%s\n' \\
--- out
\
--- status 0

=== backslash escapes a control operator [A2]
--- run
echo a\;b
echo a\|b
echo a\&b
--- out
a;b
a|b
a&b
--- status 0

=== backslash escapes a redirection operator [A2]
--- run
echo a\>b
--- out
a>b
--- status 0

=== backslash escapes a glob metacharacter [A2]
--- setup
touch afile
--- run
echo \*
echo \?
--- out
*
?
--- status 0

=== backslash before an ordinary character just yields that character [A2]
--- run
echo \a\b\c
--- out
abc
--- status 0

=== a backslash newline is a line continuation and disappears [A2]
--- run
echo one \
two
--- out
one two
--- status 0

=== a line continuation can split a pipeline [A2]
--- run
echo hello | \
cat
--- out
hello
--- status 0

=== inside double quotes backslash is special before dollar [A2]
--- env NAME=world
--- run
echo "\$NAME"
--- out
$NAME
--- status 0

=== inside double quotes backslash is special before a double quote [A2]
--- run
echo "say \"hi\""
--- out
say "hi"
--- status 0

=== inside double quotes backslash is special before a backslash [A2]
--- run
printf '%s\n' "a\\b"
--- out
a\b
--- status 0

=== inside double quotes backslash before anything else stays literal [A2]
--- run
printf '%s\n' "a\qb"
--- out
a\qb
--- status 0

=== inside single quotes a backslash is an ordinary character [A2]
--- run
printf '%s\n' 'a\b'
printf '%s\n' '\'
--- out
a\b
\
--- status 0

=== quoting styles concatenate into one word [A2]
--- run
printf '[%s]\n' a"b"'c'd
--- out
[abcd]
--- status 0

=== an escaped space inside a filename round trips through redirection [A2]
--- run
echo content > my\ file
cat my\ file
--- out
content
--- status 0

=== an unterminated single quote is an error [A2]
--- run
echo 'unterminated
--- err-nonempty
--- status nonzero

=== an unterminated double quote is an error [A2]
--- run
echo "unterminated
--- err-nonempty
--- status nonzero

=== empty quotes produce an empty argument that still counts [A2]
--- run
printf '[%s]' a '' b
echo
printf '[%s]' a "" b
echo
--- out
[a][][b]
[a][][b]
--- status 0

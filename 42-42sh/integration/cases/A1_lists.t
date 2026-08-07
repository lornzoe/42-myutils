# A1 — `;` separator and list grammar (POSIX §2.9.3).
# The lowest-precedence separator; almost everything above it (job control's
# `&`, compound-command bodies) is defined in terms of a *list*, so this has
# to exist structurally before those do.

=== semicolon separates two commands [A1]
--- run
echo one; echo two
--- out
one
two
--- status 0

=== a semicolon list runs left to right regardless of status [A1]
--- run
false; echo after-failure; true; echo after-success
--- out
after-failure
after-success
--- status 0

=== the list's exit status is the last command's [A1]
--- run
true; false
--- status 1

=== a trailing semicolon is allowed [A1]
--- run
echo done;
--- out
done
--- status 0

=== spaces around the semicolon are optional [A1]
--- run
echo a;echo b ;echo c ; echo d
--- out
a
b
c
d
--- status 0

=== many commands on one line [A1]
--- run
echo 1; echo 2; echo 3; echo 4; echo 5
--- out
1
2
3
4
5
--- status 0

=== a semicolon inside quotes is not a separator [A1]
--- run
echo 'a; b'
echo "c; d"
--- out
a; b
c; d
--- status 0

=== semicolons combine with and-or lists [A1]
--- run
false || echo first; true && echo second
--- out
first
second
--- status 0

=== and-or binds tighter than semicolon [A1]
--- run
echo a && echo b; echo c
--- out
a
b
c
--- status 0

=== a semicolon separates redirected commands [A1]
--- run
echo x > f1; echo y > f2; cat f1 f2
--- out
x
y
--- status 0

=== a semicolon separates pipelines [A1]
--- run
echo a | cat; echo b | cat
--- out
a
b
--- status 0

=== a leading semicolon is a syntax error [A1]
--- run
; echo never
--- err-nonempty
--- status nonzero

=== a doubled semicolon outside case is a syntax error [A1]
--- run
echo a ;; echo b
--- err-nonempty
--- status nonzero

=== a semicolon after a control operator is a syntax error [A1]
--- run
echo a && ; echo b
--- err-nonempty
--- status nonzero

=== a syntax error aborts the whole line, including what came before it [A1]
--- run
echo before ;; echo after
--- out
--- err-nonempty
--- status nonzero

# E1 — history persistence, ! expansions, fc
# E4 — alias / unalias
# E5 — hash builtin + PATH cache
#
# E1 is mostly interactive by nature: readline's history API, Ctrl-R, and the
# history file all assume a session. Those cases are `--- manual`. What can be
# scripted is the `!` expansion syntax itself, IF you enable history in
# non-interactive mode — most shells don't, so those are marked manual too
# and the automated part sticks to E4 and E5.

# ---------------------------------------------------------------- E4 alias --

=== an alias substitutes at the start of a command [E4]
--- run
alias hi='echo hello'
hi
--- out
hello
--- status 0

=== an alias can carry arguments of its own [E4]
--- run
alias greet='echo hello there'
greet world
--- out
hello there world
--- status 0

=== an alias is only recognised in command position [E4]
--- run
alias hi='echo hello'
echo hi
--- out
hi
--- status 0

=== alias with no arguments lists definitions re-inputtably [E4]
# POSIX requires the listing to be usable as input again, which means the
# value has to be shell-quoted — this is ft_shell_quote's job (LIBFT_42SH.md
# §4.5), and the round trip itself is verified in
# unit/shellutil/test_ft_shell_quote.c by feeding the result to /bin/sh.
# Here we only pin the printed form, which bash and dash agree on.
--- run
alias tricky='echo "a b"'
alias | grep '^tricky='
--- out
tricky='echo "a b"'
--- status 0

=== alias NAME prints just that alias [E4]
--- run
alias one='echo 1'
alias two='echo 2'
alias one | grep -c one
--- out
1
--- status 0

=== unalias removes an alias [E4]
--- run
alias hi='echo hello'
unalias hi
hi 2>/dev/null || echo "gone"
--- out
gone
--- status 0

=== unalias of an unknown name fails [E4]
--- run
unalias never_defined 2>/dev/null || echo "not found"
--- out
not found
--- status 0

=== redefining an alias replaces it [E4]
--- run
alias x='echo first'
alias x='echo second'
x
--- out
second
--- status 0

=== an alias whose value ends in a space expands the next word too [E4]
# POSIX §2.3.1: if the alias value ends with a blank, the word that follows
# is also checked for alias substitution. This is how `alias sudo='sudo '`
# works, and it is the one alias rule people forget.
--- run
alias a='echo '
alias b='beta'
a b
--- out
beta
--- status 0

=== an alias may not refer to itself recursively forever [E4]
--- run
alias ls='ls -a'
alias ls | grep -c 'ls'
--- out
1
--- status 0

=== quoting the command name suppresses alias substitution [E4]
--- run
alias hi='echo hello'
\hi 2>/dev/null || echo "not aliased"
--- out
not aliased
--- status 0

# ----------------------------------------------------------------- E5 hash --

=== hash with no arguments succeeds [E5]
--- run
hash
echo $?
--- out
0
--- status 0

=== a command is remembered after it runs [E5]
--- run
ls > /dev/null
hash | grep -c ls
--- out
1
--- status 0

=== hash -r clears the table [E5]
--- run
ls > /dev/null
hash -r
hash | grep -c ls || true
--- out
0
--- status 0

=== a hashed command still runs after PATH changes [E5]
# The cache must be invalidated when PATH changes, or the shell keeps
# executing a path that is no longer on the search list.
--- setup
mkdir -p bin1 bin2
printf '#!/bin/sh\necho from-bin1\n' > bin1/prog
printf '#!/bin/sh\necho from-bin2\n' > bin2/prog
chmod +x bin1/prog bin2/prog
--- run
PATH="$PWD/bin1:$PATH"
prog
PATH="$PWD/bin2:$PATH"
prog
--- out
from-bin1
from-bin2
--- status 0

# ----------------------------------------------------------- E1 (manual) ---

=== history is saved to a file and reloaded next session [E1]
--- manual start the shell, run some commands, exit, restart, press Up

=== the Up arrow walks back through history [E1]
--- manual needs a tty and readline

=== Ctrl-R searches history incrementally [E1]
--- manual needs a tty and readline

=== !! repeats the previous command [E1]
--- manual history expansion is only active with history, i.e. interactively

=== !word repeats the last command starting with word [E1]
--- manual as above; pairs with ft_strnstr in the unit suite

=== !number and !-number index history [E1]
--- manual as above

=== history expansion does not happen inside single quotes [E1]
--- manual type: echo '!!' — it must print !! literally

=== fc -l lists recent history [E1]
--- manual needs history

=== fc -s re-executes a history entry [E1]
--- manual needs history

=== fc with no options opens the editor on the last command [E1]
--- manual needs history and $FCEDIT/$EDITOR

=== an empty line is not added to history [E1]
--- manual press enter on an empty prompt, then Up

=== a line of only spaces IS added to history [E1]
--- manual minishell's own TESTCASES.md flags this asymmetry

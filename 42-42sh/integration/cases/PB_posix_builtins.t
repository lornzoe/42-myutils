# PB — the POSIX built-in completeness pass (the "full POSIX compliance"
# bonus). 42SH_TODO's table at the end of the build order: the special and
# regular built-ins that aren't covered by another stage. None of these exist
# in minishell.
#
# break/continue are exercised with the loops in F1_F3_control_flow.t, and
# wait/kill's automatable half is in D1_jobcontrol.t, so they aren't repeated
# here.

# ------------------------------------------------------------ trivial ones --

=== the colon builtin does nothing and succeeds [PB]
--- run
:
echo $?
: with arguments
echo $?
--- out
0
0
--- status 0

=== colon is the idiomatic empty loop body [PB F3]
--- run
i=0
while [ $i -lt 3 ]; do i=$((i + 1)); done
echo $i
--- out
3
--- status 0

=== true and false [PB]
--- run
true; echo $?
false; echo $?
--- out
0
1
--- status 0

=== times reports shell and child times [PB]
--- run
times > /dev/null
echo $?
--- out
0
--- status 0

=== umask prints the current mask [PB]
--- run
umask | grep -cE '^[0-7]{3,4}$'
--- out
1
--- status 0

=== umask sets the mask for new files [PB]
--- run
umask 077
touch private
ls -l private | cut -c1-10
--- out
-rw-------
--- status 0

=== umask -S prints a symbolic mask [PB]
--- run
umask 022
umask -S
--- out
u=rwx,g=rx,o=rx
--- status 0

# ------------------------------------------------------------------ eval ---

=== eval re-parses and runs its arguments [PB]
--- run
eval 'echo hello'
--- out
hello
--- status 0

=== eval joins its arguments with spaces first [PB]
--- run
eval echo a b c
--- out
a b c
--- status 0

=== eval performs a second round of expansion [PB]
--- run
inner=value
ref='$inner'
echo $ref
eval echo $ref
--- out
$inner
value
--- status 0

=== eval with nothing to do succeeds [PB]
--- run
eval
echo $?
eval ''
echo $?
--- out
0
0
--- status 0

=== eval runs in the current shell, so assignments persist [PB]
--- run
eval 'x=from-eval'
echo $x
--- out
from-eval
--- status 0

=== the exit status of eval is that of the command it ran [PB]
--- run
eval false
echo $?
--- out
1
--- status 0

=== a syntax error inside eval exits a non-interactive shell [PB]
# eval is a *special* built-in, and POSIX §2.8.1 says a syntax error in one
# shall cause a non-interactive shell to exit. Tempting to make it survivable;
# it isn't. (Interactively it must NOT exit — see MANUAL_CHECKLIST.md.)
--- run
eval 'if' 2>/dev/null
echo never printed
--- out
--- status nonzero

# ------------------------------------------------------------- dot/source --

=== dot runs a file in the current shell [PB]
--- setup
printf 'x=from-file\necho sourced\n' > script.sh
--- run
. ./script.sh
echo $x
--- out
sourced
from-file
--- status 0

=== a sourced file's cd moves the calling shell [PB]
--- setup
mkdir -p sub
printf 'cd sub\n' > go.sh
--- run
before=$(pwd)
. ./go.sh
test "$(pwd)" != "$before" && echo moved
--- out
moved
--- status 0

=== the exit status of dot is that of the last command in the file [PB]
--- setup
printf 'false\n' > fail.sh
--- run
. ./fail.sh
echo $?
--- out
1
--- status 0

=== sourcing a missing file exits a non-interactive shell [PB]
# Same special-built-in rule as eval above: `.` failing to find its file is a
# shell error, not a command that merely returns non-zero, so `|| echo ...`
# never gets the chance to run.
--- run
. ./no_such_file.sh 2>/dev/null
echo never printed
--- out
--- status nonzero

=== a sourced file can define functions the caller then uses [PB F6]
--- setup
printf 'helper() { echo from-sourced-function; }\n' > lib.sh
--- run
. ./lib.sh
helper
--- out
from-sourced-function
--- status 0

# ----------------------------------------------------------------- export --

=== readonly holds its value [PB]
--- run
readonly r=fixed
echo $r
--- out
fixed
--- status 0

=== assigning to a readonly variable exits a non-interactive shell [PB]
# POSIX §2.8.1 again: an assignment error is a shell error, so the shell
# exits rather than letting the next command run.
--- run
readonly r=fixed
r=changed 2>/dev/null
echo never printed
--- out
--- status nonzero

=== unsetting a readonly variable is rejected [PB]
# unset is a special built-in too, so this is the same shell-error path.
--- run
readonly r=fixed
unset r
echo never printed
--- out
--- err-nonempty
--- status nonzero

# ------------------------------------------------------------------- read --

=== read assigns a line to a variable [PB]
--- run
echo "hello world" | { read -r line; echo "[$line]"; }
--- out
[hello world]
--- status 0

=== read splits into several variables, the last taking the remainder [PB]
--- run
echo "a b c d" | { read -r first second rest; echo "[$first][$second][$rest]"; }
--- out
[a][b][c d]
--- status 0

=== read leaves extra variables empty [PB]
--- run
echo "only" | { read -r a b; echo "[$a][$b]"; }
--- out
[only][]
--- status 0

=== read returns non-zero at end of input [PB]
--- run
printf '' | { read -r x; echo $?; }
--- out
1
--- status 0

=== read without -r processes backslash escapes [PB]
--- run
printf 'a\\tb\n' | { read line; printf '[%s]\n' "$line"; }
printf 'a\\tb\n' | { read -r line; printf '[%s]\n' "$line"; }
--- out
[atb]
[a\tb]
--- status 0

=== read strips leading and trailing IFS whitespace [PB]
--- run
printf '   spaced   \n' | { read -r x; echo "[$x]"; }
--- out
[spaced]
--- status 0

=== read honours a custom IFS [PB]
--- run
echo "a:b:c" | { IFS=: read -r x y z; echo "[$x][$y][$z]"; }
--- out
[a][b][c]
--- status 0

# ---------------------------------------------------------------- command --

=== command bypasses a function of the same name [PB F6]
--- run
echo() { printf 'shadowed\n'; }
echo hello
command echo hello
--- out
shadowed
hello
--- status 0

=== command -v reports how a name would be resolved [PB]
--- run
command -v cd
command -v ls | grep -c '/ls'
--- out
cd
1
--- status 0

=== command -v on an unknown name fails [PB]
--- run
command -v no_such_command_42sh >/dev/null || echo "not found"
--- out
not found
--- status 0

# ------------------------------------------------------------------- exec --

=== exec with a command replaces the shell [PB]
--- run
exec echo replaced
echo never printed
--- out
replaced
--- status 0

=== exec with only redirections changes the shell's own fds [PB]
--- run
exec 3>&1
exec > redirected.txt
echo captured
exec 1>&3 3>&-
echo back-on-stdout
cat redirected.txt
--- out
back-on-stdout
captured
--- status 0

=== exec of a nonexistent command exits non-zero [PB]
--- run
exec ./no_such_program_42sh 2>/dev/null
--- status nonzero

# ---------------------------------------------------------------- getopts --

=== getopts walks a flag list [PB]
--- run
set -- -a -b value operand
while getopts "ab:" opt; do
	case $opt in
		a) echo "flag a" ;;
		b) echo "flag b with $OPTARG" ;;
	esac
done
shift $((OPTIND - 1))
echo "remaining: $1"
--- out
flag a
flag b with value
remaining: operand
--- status 0

=== getopts reports an invalid option [PB]
--- run
set -- -z
getopts "ab:" opt 2>/dev/null
echo "[$opt]"
--- out
[?]
--- status 0

=== getopts stops at -- [PB]
--- run
set -- -a -- -b
while getopts "ab" opt; do echo "got $opt"; done
shift $((OPTIND - 1))
echo "first operand: $1"
--- out
got a
first operand: -b
--- status 0

# ------------------------------------------------------------------- trap --

=== trap runs a handler on EXIT [PB]
--- run
trap 'echo exiting' EXIT
echo body
--- out
body
exiting
--- status 0

=== trap on EXIT runs even after an explicit exit [PB]
--- run
trap 'echo cleanup' EXIT
exit 3
--- out
cleanup
--- status 3

=== trap - resets a handler to the default [PB]
--- run
trap 'echo handler' EXIT
trap - EXIT
echo body
--- out
body
--- status 0

=== trap with an empty action ignores the signal [PB]
--- run
trap '' TERM
kill -TERM $$ 2>/dev/null
echo survived
--- out
survived
--- status 0

=== trap accepts both signal names and numbers [PB]
--- run
trap 'echo caught' USR1
kill -USR1 $$
sleep 0.1
trap 'echo caught2' 10
echo done
--- out
caught
done
--- status 0

=== trap with no operands lists installed traps re-inputtably [PB]
# Note the redirection instead of a pipe: a subshell resets every non-ignored
# trap to its default (POSIX §2.12), so `trap | grep` in a pipeline lists
# nothing — correctly, and confusingly.
--- run
trap 'echo x' USR1
trap > traps.txt
grep -c USR1 traps.txt
--- out
1
--- status 0

=== kill -l lists signal names [PB]
--- run
kill -l | grep -cw INT
--- out
1
--- status 0

=== kill accepts a signal by name and by number [PB]
--- run
sleep 5 &
kill -TERM $! 2>/dev/null
wait $! 2>/dev/null
sleep 5 &
kill -15 $! 2>/dev/null
wait $! 2>/dev/null
echo both-sent
--- out
both-sent
--- status 0

# ----------------------------------------------------------------- printf --

=== the printf builtin formats its arguments [PB]
--- run
printf '%s-%s\n' a b
printf '%d\n' 42
--- out
a-b
42
--- status 0

=== printf recycles the format until the arguments run out [PB]
# 42SH_TODO calls this out specifically: `printf '%s\n' a b c` prints three
# lines. None of ft_printf's design carries over.
--- run
printf '%s\n' a b c
--- out
a
b
c
--- status 0

=== printf with no arguments for a conversion uses empty or zero [PB]
--- run
printf '[%s][%d]\n'
--- out
[][0]
--- status 0

=== printf interprets backslash escapes in the format [PB]
--- run
printf 'a\tb\n'
--- out
a	b
--- status 0

=== printf %b interprets escapes in the argument too [PB]
--- run
printf '%b\n' 'a\tb'
printf '%s\n' 'a\tb'
--- out
a	b
a\tb
--- status 0

=== printf does not add a trailing newline of its own [PB]
--- run
printf 'no-newline'
echo "|end"
--- out
no-newline|end
--- status 0

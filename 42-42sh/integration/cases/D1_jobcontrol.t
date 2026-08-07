# D1 — job control: `&`, the job table, jobs/bg/fg, process groups, terminal
# control, SIGTSTP/SIGTTIN/SIGTTOU (POSIX §2.9.3 and §2.13).
#
# 42SH_TODO calls this the largest single item in the whole plan and budgets
# it as its own multi-week block. Most of it needs a controlling terminal,
# which a scripted runner does not have — those parts live in
# ../../MANUAL_CHECKLIST.md and are marked `--- manual` here so the list
# stays in one place. What IS automatable is the async-list half: `&`, `$!`,
# `wait`, and the fact that a background job doesn't block the shell.

=== a background command does not block the shell [D1]
--- run
sleep 5 &
echo immediately
kill $! 2>/dev/null
--- out
immediately
--- status 0

=== the shell keeps running after starting a background job [D1]
--- run
true &
echo one
echo two
--- out
one
two
--- status 0

=== an async list returns zero immediately [D1]
--- run
false &
echo $?
--- out
0
--- status 0

=== $! is the pid of the most recent background command [D1]
--- run
sleep 5 &
case $! in
	[1-9]*) echo looks-like-a-pid ;;
	*) echo bad ;;
esac
kill $! 2>/dev/null
--- out
looks-like-a-pid
--- status 0

=== wait with no arguments waits for every background job [D1]
--- run
(sleep 0.2; echo first-done) &
(sleep 0.1; echo second-done) &
wait
echo all-done
--- out
second-done
first-done
all-done
--- status 0

=== wait on a specific pid returns that job's exit status [D1]
--- run
(exit 3) &
wait $!
echo $?
--- out
3
--- status 0

=== wait with no jobs returns zero [D1]
--- run
wait
echo $?
--- out
0
--- status 0

=== a background job's output still reaches the terminal [D1]
--- run
echo from-background &
wait
--- out
from-background
--- status 0

=== a background job runs in its own process, not the shell's [D1]
--- run
x=parent
(x=child) &
wait
echo $x
--- out
parent
--- status 0

=== & separates commands like ; does [D1 A1]
# Both lines must appear; their order is a genuine race between the
# background job and the shell, so it is sorted rather than pinned.
--- run
{ echo one & echo two; } > both.txt
wait
sort both.txt
--- out
one
two
--- status 0

=== a background pipeline works [D1]
--- run
echo piped | cat &
wait
--- out
piped
--- status 0

=== a background job's stdin is not the shell's stdin [D1]
# POSIX §2.9.3: an async command with no redirection has stdin from
# /dev/null. Without this, a background `cat` steals the script's own input.
--- run
cat &
wait
echo shell-input-intact
--- out
shell-input-intact
--- status 0

# ---------------------------------------------------------------------------
# Everything below needs a controlling terminal. See MANUAL_CHECKLIST.md.
# ---------------------------------------------------------------------------

=== jobs lists running background jobs with job numbers [D1]
--- manual needs an interactive session; check `sleep 100 &` then `jobs`

=== fg brings a background job to the foreground [D1]
--- manual needs a tty: `sleep 100 &` then `fg`, then Ctrl-C

=== bg resumes a stopped job in the background [D1]
--- manual needs a tty: start `sleep 100`, Ctrl-Z, then `bg`, then `jobs`

=== Ctrl-Z stops the foreground job and returns the prompt [D1]
--- manual needs a tty: SIGTSTP handling plus tcsetpgrp back to the shell

=== Ctrl-C kills only the foreground job, not background ones [D1]
--- manual needs a tty: `sleep 100 &` then run `sleep 100` and press Ctrl-C

=== a background job reading stdin gets SIGTTIN and stops [D1]
--- manual needs a tty: `cat &` should stop, not consume the prompt's input

=== the shell reclaims the terminal after a job finishes [D1]
--- manual needs a tty: tcsetpgrp back to the shell's pgid, checked by typing

=== job completion is reported before the next prompt [D1]
--- manual needs a tty: `sleep 1 &`, wait, press enter, expect a "Done" line

=== %1 style job specs work for kill, fg, bg and wait [D1]
--- manual needs a tty and a populated job table

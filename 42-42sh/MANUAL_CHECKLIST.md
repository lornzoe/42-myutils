# 42sh manual checklist

Everything in here needs a controlling terminal, a human, or both. The
automated suite marks these cases `--- manual` so they show up in
`./integration/run_integration.sh --list` rather than being silently absent,
but the actual checking happens here.

Work through this before a defence. It is roughly ordered by how likely an
evaluator is to try it.

---

## Signals and the prompt

Minishell's own `TESTCASES.md` in this repo covers this ground for the
mandatory part; these are the additions 42sh brings.

- [ ] `Ctrl-C` at an empty prompt: new prompt on a fresh line, nothing
      executed, `echo $?` reports **130**
- [ ] `Ctrl-C` with a half-typed line: the line is abandoned, not executed
- [ ] `Ctrl-C` while a foreground command runs (`sleep 100`): the command
      dies, the shell survives, `$?` is 130
- [ ] `Ctrl-C` while `cat` waits on stdin: same
- [ ] `Ctrl-\` (SIGQUIT) at the prompt: **ignored**, no `Quit (core dumped)`
- [ ] `Ctrl-\` during a foreground command: the command dies with 131
- [ ] `Ctrl-D` at an empty prompt: the shell exits
- [ ] `Ctrl-D` with text on the line: **not** an exit — POSIX says EOF on a
      non-empty line is ignored
- [ ] `Ctrl-D` while `cat` waits: ends `cat`'s input, not the shell
- [ ] A signal received while a heredoc is being collected aborts the heredoc
      and returns to the prompt
- [ ] The exit status after a signal survives into a bare `exit`
      (`Ctrl-C`, then `exit`, then `echo $?` in the parent shell → 130)

## Line editing (mandatory: "full edition of commands line")

- [ ] Left/Right move the cursor; Up/Down walk history
- [ ] `Ctrl-A` / `Ctrl-E` jump to start and end
- [ ] `Ctrl-K` / `Ctrl-U` / `Ctrl-W` kill to end / whole line / previous word
- [ ] `Ctrl-L` clears the screen and redraws the current line
- [ ] A line longer than the terminal width wraps and edits correctly
- [ ] Resizing the terminal mid-line does not corrupt the display
- [ ] A multi-line command (unterminated quote, or `while` without `done`)
      shows a continuation prompt and completes correctly

## Readline shortcut list (modular part)

The subject names these specifically. Verify each:

- [ ] `C-b` back one character
- [ ] `C-f` forward one character
- [ ] `C-p` previous history entry
- [ ] `C-n` next history entry
- [ ] `C-_` undo
- [ ] `C-t` transpose characters
- [ ] `A-t` (Alt-t) transpose words

## Vi editing mode (modular part)

`set -o vi` — 42SH_TODO notes readline's built-in vi mode may cover most of
this via `rl_variable_bind("editing-mode", "vi")`. Check the whole list
before claiming it:

- [ ] Motion: `h j k l w W e E b B ^ $ 0 |`
- [ ] Find: `f F ; ,`
- [ ] Insert: `a A i I`
- [ ] Replace: `r R`
- [ ] Change: `c C S`
- [ ] Delete: `x X d D`
- [ ] Yank/put: `y Y p P`
- [ ] Undo: `u U`
- [ ] `set -o emacs` switches back and the emacs bindings work again

## History (E1)

- [ ] History persists across sessions: run commands, exit, restart, press Up
- [ ] The history file lands where you documented it, and a missing or
      unreadable file doesn't crash startup
- [ ] `Ctrl-R` incremental search finds an earlier command
- [ ] `!!` re-runs the previous command
- [ ] `!echo` re-runs the last command starting with `echo`
- [ ] `!5` and `!-2` index by number
- [ ] `!` inside single quotes is literal: `echo '!!'` prints `!!`
- [ ] A failed history reference reports an error and runs nothing
- [ ] An empty line is not added to history
- [ ] A line of only spaces **is** added (minishell's TESTCASES.md flags this)
- [ ] `fc -l` lists, `fc -s` re-executes, plain `fc` opens `$FCEDIT`/`$EDITOR`

## Completion (E2, bonus)

"Contextual" is the actual requirement — filename completion alone doesn't
meet it.

- [ ] `ls /u<Tab>` completes to `/usr/`
- [ ] `ls <Tab>` offers files in the current directory
- [ ] `echo $HO<Tab>` offers **variable** names, not filenames
- [ ] `echo ${S<Tab>` offers variables starting with S
- [ ] A command in the first word completes against `PATH`, not the cwd
- [ ] A filename with spaces completes with the spaces escaped or quoted
- [ ] Ambiguous completion lists the candidates without wrecking the prompt
- [ ] Completion in a directory with thousands of entries stays responsive

## Job control (D1)

The automated half is in `integration/cases/D1_jobcontrol.t`; this is the
part that needs a tty.

- [ ] `sleep 100 &` prints a job number and pid, and returns immediately
- [ ] `jobs` lists it as Running with the right job number
- [ ] `fg` brings it forward; `Ctrl-C` then kills it
- [ ] `Ctrl-Z` on a foreground job stops it and returns the prompt
- [ ] `jobs` shows it as Stopped
- [ ] `bg` resumes it in the background; `jobs` shows Running again
- [ ] `fg %1`, `kill %1`, `wait %1` all accept the job spec
- [ ] Completion of a background job is reported before the next prompt
- [ ] `Ctrl-C` kills only the foreground job, leaving background ones alive
- [ ] A background job that reads stdin stops with SIGTTIN instead of
      stealing the prompt's input
- [ ] A background job that writes gets SIGTTOU handling right (or is
      allowed to write, per your documented choice)
- [ ] After every job finishes, the shell owns the terminal again — type
      something and see it echoed
- [ ] Exiting with stopped jobs behaves the way you documented
- [ ] `sleep 100 & sleep 100 & jobs` numbers them 1 and 2, and `%%` /`%+`
      refers to the most recent

## Interactive-vs-script differences

Several POSIX rules flip depending on interactivity. The automated suite
runs non-interactively and pins that side; check the other one by hand.

- [ ] A syntax error at an interactive prompt does **not** exit the shell
      (non-interactively it must — see `PB_posix_builtins.t`)
- [ ] A special built-in failing (`readonly x=1; x=2`) does not exit an
      interactive shell
- [ ] `cd /nonexistent` prints an error and keeps the prompt
- [ ] Pathname expansion on a redirection target: POSIX allows an
      interactive shell to glob it and forbids a non-interactive one from
      doing so. Whichever you choose, be consistent and be able to say why
- [ ] Aliases: bash disables them non-interactively, dash doesn't. Decide,
      document, and make `A4`/`E4` behave accordingly

## Startup, environment, and the ugly edges

- [ ] Starting with no `PATH` at all still runs built-ins and reports a
      sensible error for externals
- [ ] Starting with no `HOME`: `cd` with no argument errors instead of
      segfaulting
- [ ] `env -i ./42sh` (empty environment) starts and runs
- [ ] Running a script by path (`./42sh script.sh`) and by stdin
      (`./42sh < script.sh`) both work
- [ ] `./42sh -c 'echo hi'` works
- [ ] A very long command line (a few thousand characters, pasted) is parsed
      and executed
- [ ] A deeply nested pipeline (`42-minishell/pipefuck.sh` in this repo is
      exactly that test) doesn't leak fds or hang
- [ ] Executing a directory, a non-executable file, and a binary for the
      wrong architecture each produce a sensible message and status

## Memory and descriptors

- [ ] `valgrind --leak-check=full --track-fds=yes ./42sh`, exercise the
      shell, then `Ctrl-D`: no definite leaks, no leaked descriptors.
      Readline allocates buffers it never frees — a suppression file is the
      normal answer (`42-minishell/minishell_valgrind.supp` in this repo is
      the precedent)
- [ ] Same under a long interactive session: run a hundred commands and
      confirm memory is flat, not climbing. This is where a per-line arena
      (`t_arena`, LIBFT_42SH.md §8.1) either pays off or shows a bug —
      remember shell state must **not** live in the arena
- [ ] No fd leak across many pipelines: `for i in $(seq 1 500); do
      echo x | cat > /dev/null; done`, then check `ls /proc/$$/fd | wc -l`

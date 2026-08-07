# 42sh test suite

Tests for the 42sh project described in [../docs/42sh/](../docs/42sh/) —
both halves of it:

- **`unit/`** — C unit tests for the `libft/` and `shellutil/` functions
  specified in [LIBFT_42SH.md](../docs/42sh/LIBFT_42SH.md)
- **`integration/`** — black-box tests that drive the `42sh` binary itself,
  organised by the stages in [42SH_TODO.md](../docs/42sh/42SH_TODO.md)

Nothing here assumes the code exists yet. That's the point: a function you
haven't written reports **PENDING**, not a wall of red, so the suite is
usable from the first commit and becomes a to-do list you can run.

```sh
./run_all.sh                 # everything
./run_all.sh --unit          # just the C unit tests
./run_all.sh --integration   # just the shell tests
./run_all.sh --tags B6       # just the `test` builtin's cases
./run_all.sh --valgrind      # under valgrind
./run_all.sh --strict        # PENDING counts as failure (release gate)
```

---

## Setup

The suite has to find your 42sh repo. 42SH_TODO's Phase 0 says the new repo's
location isn't decided yet, so [config.sh](config.sh) probes a few plausible
paths and everything in it is overridable from the environment:

```sh
SH42_ROOT=~/dev/42sh ./run_all.sh
```

For something permanent, copy `config.sh` to `config.local.sh` (gitignored)
and edit that — it's sourced after `config.sh` and wins.

The variables that matter:

| Variable | Default | What it is |
|---|---|---|
| `SH42_ROOT` | probed | the 42sh repository |
| `SH42_BIN` | `$SH42_ROOT/42sh` | the shell binary the integration tests drive |
| `LIBFT_ROOT` | `$SH42_ROOT/libft` | vendored libft sources |
| `SHELLUTIL_ROOT` | `$SH42_ROOT/shellutil` | shell-grammar helpers |
| `SH42_BUILD_CMD` | `make` | run in `SH42_ROOT` before testing; empty to skip |
| `SH42_STD` | `gnu17` | matches the standard 42SH_TODO pins |
| `SH42_TIMEOUT` | `10` | seconds per test binary / case |
| `SH42_MODE` | `stdin` | how a script reaches the shell: `stdin`, `c`, `file` |
| `SH42_ORACLE` | `dash` | reference shell for `--- oracle` cases |
| `SH42_PROMPT_RE` | *(empty)* | ERE stripped from stdout, if your shell prompts even when stdin isn't a tty |

---

## The unit tests

Each test file is compiled and **linked into its own binary**. That matters:
with one shared binary, a single missing function would fail the link and
take every other test down with it. Per-file linking means a function you
haven't written yet is reported on its own line and everything already
written still runs.

```
PASS     linked and exited 0
FAIL     linked and exited non-zero, crashed, or timed out
PENDING  the link/compile failed naming a symbol this file tests —
         i.e. you haven't written it yet
ERROR    the build failed for some other reason: a broken header, or a
         signature that drifted from the plan (reported separately, because
         that one IS news)
```

The classifier keys off a `SUBJECT:` line at the top of each file:

```c
/* SUBJECT: ft_sb_new ft_sb_appendc ft_sb_append ... */
```

### Which headers get used

`run_unit.sh` looks for `libft.h`, `shellutil.h` and `compat.h` in your repo
and `-include`s them ahead of the suite's own
[unit/api/](unit/api/) headers, which spell out the API from LIBFT_42SH.md
§2–§8. Because identical prototypes may legally be declared twice, that gives
three useful outcomes:

- function missing from your header → the link fails → **PENDING**
- function present and matching → harmless duplicate declaration
- function present but with a *different* signature → `conflicting types`,
  reported as **ERROR**, because your API drifted from the plan

`42sh.h` is deliberately excluded: it's the shell's own header and reasonably
declares `main(int, char **, char **)`, which would collide with every test
file's `int main(void)`.

Struct definitions can't be redeclared, so the runner greps your headers for
`t_strbuf`, `t_vec`, `t_table`, `t_list` and `t_arena` and defines
`SH42_HAVE_<TYPE>` for the ones it finds, which suppresses the suite's own
definition. If your headers don't compile standalone, the runner says so and
falls back to spec-only mode instead of blaming every test file.

### Useful flags

```sh
./unit/run_unit.sh --list                # what would run
./unit/run_unit.sh test_ft_vec           # substring filter
./unit/run_unit.sh --valgrind            # leak/fd checking; several tests
                                         # (ft_free_array, t_arena, t_strbuf)
                                         # only mean something under this
./unit/run_unit.sh --perf                # the §7 complexity regressions,
                                         # skipped by default: slow, and
                                         # timing tests that fail on a loaded
                                         # laptop stop being believed
./unit/run_unit.sh --no-build            # don't run make first
./unit/run_unit.sh -v                    # build commands + assertion traces
```

### Two conventions the tests had to pick

Both are called out in the files themselves and both are adjustable:

- **`ft_getflags` argv**: the tests pass argv already positioned at the first
  potential option. If you'd rather pass the whole argv and skip `argv[0]`
  inside the function, add `-DGETFLAGS_SKIPS_ARGV0=1` to `SH42_TEST_CFLAGS`
  and the expected indices shift with it.
- **`ft_hash_djb2` variant**: the tests pin the `h * 33 + c` values. If you
  implement `h * 33 ^ c`, update the three constants and say which you chose.

---

## The integration tests

Cases live in [integration/cases/](integration/cases/) as `.t` files, one per
stage group. Each case runs in a throwaway sandbox directory with a scrubbed
environment (`env -i` plus `PATH`, `HOME`, `TERM`, `LC_ALL`) under a timeout.

```
PASS     output, stderr policy and exit status all matched
FAIL     they didn't — a unified diff is printed
PENDING  the case's stage isn't ticked off in stages.conf yet, and it failed.
         Expected, not news.
XPASS    same, but it passed anyway — tick the stage off in stages.conf so
         regressions in it start counting
SKIP     the case is `--- skip` or `--- manual`
```

### stages.conf

[stages.conf](stages.conf) is the "what's done" list, and it's what keeps the
suite quiet while most of the project doesn't exist. Uncomment a stage as you
finish it; from then on its cases are held to a real PASS.

Only `BASE` is enabled to start with — the mandatory behaviour 42SH_TODO says
to port from minishell as the foundation.

### The .t file format

```
=== a short description of the case [A1 B3]
--- run
echo one; echo two
--- out
one
two
--- status 0
```

`=== name [tags]` starts a case. Tags are stage IDs and drive both
`stages.conf` and `--tags`. Then any of:

| Directive | Meaning |
|---|---|
| `--- run` | the script text (required) |
| `--- setup` | a snippet run with `/bin/sh -e` in the sandbox first |
| `--- out` | expected stdout, exactly |
| `--- err` | expected stderr, exactly |
| `--- err-empty` / `--- err-nonempty` | check only that stderr is / isn't empty |
| `--- status N` | expected exit status |
| `--- status nonzero` | any non-zero status — for the many places POSIX only requires "greater than zero" |
| `--- oracle [shell]` | derive stdout and status from a reference shell instead of literals |
| `--- mode stdin\|c\|file` | how this case's script reaches the shell |
| `--- env NAME=value` | one extra environment variable (no spaces in the value) |
| `--- skip reason` | not run; the reason is printed |
| `--- manual reason` | needs a human or a tty — see [MANUAL_CHECKLIST.md](MANUAL_CHECKLIST.md) |

Lines outside any section are comments. If `--- out` is absent, stdout isn't
checked; if it's present but empty, stdout must be empty.

### Useful flags

```sh
./integration/run_integration.sh --list           # every case and its tags
./integration/run_integration.sh --tags F5,F6     # by stage
./integration/run_integration.sh "case picks"     # substring of "file: name"
./integration/run_integration.sh --keep           # keep sandboxes to poke at
./integration/run_integration.sh -v               # script + both outputs
./integration/run_integration.sh --valgrind       # run the shell under valgrind
```

---

## Are the tests themselves right?

They were checked against working implementations rather than just eyeballed:

- **Every integration case** was run against `/bin/dash` with all stages
  force-enabled. 419 of 430 pass. The 11 that don't are the ones dash
  genuinely can't do, and each is documented in place: the ten `C3_procsub.t`
  cases (dash has no process substitution — those were validated against
  `/bin/bash` instead) and two `B7_arithmetic.t` cases that go deliberately
  beyond dash (`++`/`--`, which 42SH_TODO's B7 requires, and overflow
  reporting, which dash does by wrapping).
- **Every unit test file** was run against throwaway reference
  implementations. All 30 pass. `ft_pattern_match` was checked against
  `fnmatch()` — which is also what
  `unit/shellutil/test_ft_pattern_match_diff.c` does permanently, exactly as
  LIBFT_42SH.md §4.1 suggests ("keep `fnmatch()` around as a test oracle to
  differential-test against").
- **The perf tests** were checked in both directions: they correctly pass a
  linear implementation and correctly fail a quadratic one.

Where POSIX leaves something unspecified, the case says so instead of pinning
an arbitrary answer — see "whether one prefix can see an earlier one" in
`B1_B2_variables.t`, or the comma operator in `B7_arithmetic.t`.

---

## Suggested order of use

1. Point `SH42_ROOT` at the new repo (see Setup).
2. Run `./run_all.sh`. Everything unit-side reports PENDING; that list *is*
   LIBFT_42SH.md §11's build order, sorted by what you haven't done.
3. Work a wave at a time. `./unit/run_unit.sh test_ft_strbuf` is a tight loop.
4. When a stage's shell behaviour lands, uncomment it in `stages.conf`.
5. Before defence: `./run_all.sh --strict --valgrind`, then work through
   [MANUAL_CHECKLIST.md](MANUAL_CHECKLIST.md).

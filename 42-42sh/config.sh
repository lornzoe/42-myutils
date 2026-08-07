#!/usr/bin/env bash
# Shared configuration for the 42sh test suite.
#
# Everything here is overridable from the environment:
#     SH42_ROOT=~/dev/42sh ./run_all.sh
# or by copying this file to config.local.sh (gitignored) and editing that.

# ---------------------------------------------------------------- locations --
# Root of the 42sh repository under test. The plan (42SH_TODO Phase 0) says
# the new repo's location isn't decided yet, so we probe a few candidates.
if [ -z "${SH42_ROOT:-}" ]; then
	for _cand in \
		"$HOME/42cursus/42sh" \
		"$HOME/42cursus/42-42sh" \
		"$HOME/42sh" \
		"$(dirname "$SUITE_DIR")/../42sh"
	do
		if [ -d "$_cand" ]; then SH42_ROOT="$(cd "$_cand" && pwd)"; break; fi
	done
	unset _cand
fi
SH42_ROOT="${SH42_ROOT:-}"

# Where the vendored libft / shellutil live inside that repo.
LIBFT_ROOT="${LIBFT_ROOT:-$SH42_ROOT/libft}"
SHELLUTIL_ROOT="${SHELLUTIL_ROOT:-$SH42_ROOT/shellutil}"

# The shell binary the integration tests drive.
SH42_BIN="${SH42_BIN:-$SH42_ROOT/42sh}"

# ------------------------------------------------------------------- build --
# Run this in SH42_ROOT before testing (empty = don't build).
SH42_BUILD_CMD="${SH42_BUILD_CMD:-make}"

# Compiler settings for unit tests. Mirrors the standard the plan pins
# (42SH_TODO "Why gnu17, and why gnu at all") so the tests compile under the
# same dialect as the code they exercise.
SH42_CC="${SH42_CC:-cc}"
SH42_STD="${SH42_STD:-gnu17}"
SH42_TEST_CFLAGS="${SH42_TEST_CFLAGS:--std=$SH42_STD -D_GNU_SOURCE -g -Wall -Wextra}"
SH42_TEST_LDFLAGS="${SH42_TEST_LDFLAGS:-}"

# ------------------------------------------------------------------ runtime --
SH42_TIMEOUT="${SH42_TIMEOUT:-10}"          # seconds per test binary / case
SH42_VALGRIND="${SH42_VALGRIND:-valgrind --error-exitcode=42 --leak-check=full --show-leak-kinds=definite,indirect --errors-for-leak-kinds=definite,indirect --track-fds=yes -q}"

# ------------------------------------------------------- integration tuning --
# How the script under test is handed to the shell: stdin | c | file
SH42_MODE="${SH42_MODE:-stdin}"

# Reference shell for `--- oracle` cases. dash is the closest thing to a
# plain POSIX sh that ships on Ubuntu.
SH42_ORACLE="${SH42_ORACLE:-dash}"

# If your shell prints a prompt even when stdin is not a tty, put an ERE here
# and it will be stripped from captured stdout before comparison.
SH42_PROMPT_RE="${SH42_PROMPT_RE:-}"

# ------------------------------------------------------------------ colours --
if [ -t 1 ] && [ -z "${NO_COLOR:-}" ]; then
	C_RED=$'\033[31m'; C_GRN=$'\033[32m'; C_YEL=$'\033[33m'
	C_BLU=$'\033[34m'; C_DIM=$'\033[2m';  C_OFF=$'\033[0m'
else
	C_RED=; C_GRN=; C_YEL=; C_BLU=; C_DIM=; C_OFF=
fi

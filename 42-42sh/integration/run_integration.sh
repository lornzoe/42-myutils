#!/usr/bin/env bash
# run_integration.sh — drive the 42sh binary through the .t case files.
#
# Each case runs in a throwaway sandbox directory with a scrubbed environment,
# under a timeout. Results:
#
#   PASS     output, stderr policy and exit status all matched
#   FAIL     they didn't (a diff is printed)
#   PENDING  the case's stage isn't listed as implemented in stages.conf yet,
#            and it failed — which is expected, not news
#   XPASS    same, but it passed anyway: time to tick the stage off in
#            stages.conf so regressions in it start counting
#   SKIP     the case is marked `--- skip` or `--- manual`
#
# See ../README.md for the .t file format and ../MANUAL_CHECKLIST.md for the
# things no script can check.

set -u

SUITE_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
CASE_DIR="$SUITE_DIR/integration/cases"
# shellcheck source=../config.sh
. "$SUITE_DIR/config.sh"
[ -f "$SUITE_DIR/config.local.sh" ] && . "$SUITE_DIR/config.local.sh"

WORK_ROOT="${SH42_IT_WORK:-$SUITE_DIR/.build/integration}"
STRICT=0
LIST_ONLY=0
USE_VALGRIND=0
VERBOSE=0
KEEP=0
TAG_FILTER=""
FILTERS=()

usage()
{
	cat <<'EOF'
usage: run_integration.sh [options] [filter ...]

  filter          substring matched against "<file>: <case name>" (repeatable)

  --tags A1,B3    only cases carrying one of these tags
  --strict        treat PENDING as failure (for when everything is done)
  --valgrind      run the shell under valgrind and fail on errors/leaks
  --keep          keep the sandbox directories for inspection
  --list          list matching cases, then exit
  -v              verbose: show the script and both outputs for every case
  -h, --help      this message
EOF
}

while [ $# -gt 0 ]; do
	case "$1" in
		--tags)     TAG_FILTER="$2"; shift ;;
		--tags=*)   TAG_FILTER="${1#--tags=}" ;;
		--strict)   STRICT=1 ;;
		--valgrind) USE_VALGRIND=1 ;;
		--keep)     KEEP=1 ;;
		--list)     LIST_ONLY=1 ;;
		-v)         VERBOSE=1 ;;
		-h|--help)  usage; exit 0 ;;
		-*)         echo "unknown option: $1" >&2; usage >&2; exit 2 ;;
		*)          FILTERS+=("$1") ;;
	esac
	shift
done

# ------------------------------------------------------------ implemented --

STAGES_FILE="${SH42_STAGES:-$SUITE_DIR/stages.conf}"
IMPLEMENTED=" "
if [ "${SH42_ALL_STAGES:-0}" = 1 ]; then
	IMPLEMENTED="all"          # treat every stage as due; nothing is PENDING
elif [ -f "$STAGES_FILE" ]; then
	while IFS= read -r line; do
		line="${line%%#*}"
		line="$(echo "$line" | tr -d '[:space:]')"
		[ -n "$line" ] && IMPLEMENTED="$IMPLEMENTED$line "
	done <"$STAGES_FILE"
fi

stage_is_implemented()   # $1 = space-separated tags
{
	local t
	[ "$IMPLEMENTED" = "all" ] && return 0
	for t in $1; do
		case "$IMPLEMENTED" in *" $t "*) return 0 ;; esac
	done
	return 1
}

tags_match_filter()      # $1 = space-separated tags
{
	local t want
	[ -z "$TAG_FILTER" ] && return 0
	for want in ${TAG_FILTER//,/ }; do
		for t in $1; do
			[ "$t" = "$want" ] && return 0
		done
	done
	return 1
}

# ------------------------------------------------------------------ setup --

if [ "$LIST_ONLY" = 0 ]; then
	if [ ! -x "$SH42_BIN" ]; then
		echo "${C_RED}error${C_OFF}: shell under test not found or not executable:" >&2
		echo "       SH42_BIN=$SH42_BIN" >&2
		echo "       Set SH42_ROOT or SH42_BIN (see config.sh), or run --list." >&2
		exit 2
	fi
	if [ -n "$SH42_BUILD_CMD" ] && [ -f "$SH42_ROOT/Makefile" ]; then
		(cd "$SH42_ROOT" && $SH42_BUILD_CMD) >/dev/null 2>&1
	fi
fi

rm -rf "$WORK_ROOT"
mkdir -p "$WORK_ROOT"

CASE_FILES=()
while IFS= read -r f; do CASE_FILES+=("$f"); done \
	< <(find "$CASE_DIR" -name '*.t' 2>/dev/null | sort)

if [ "${#CASE_FILES[@]}" -eq 0 ]; then
	echo "no .t case files found in $CASE_DIR" >&2
	exit 2
fi

n_pass=0; n_fail=0; n_pending=0; n_xpass=0; n_skip=0
failed_names=()
case_no=0

# ------------------------------------------------------------- one case ----

run_one()
{
	local file="$1" name="$2" tags="$3" script="$4" setup="$5"
	local want_out="$6" have_out="$7" want_err="$8" err_policy="$9"
	local want_status="${10}" oracle="${11}" mode="${12}" envs="${13}"
	local disposition="${14}"

	local label="$(basename "$file" .t): $name"

	if [ "${#FILTERS[@]}" -gt 0 ]; then
		local matched=0 pat
		for pat in "${FILTERS[@]}"; do
			case "$label" in *"$pat"*) matched=1 ;; esac
		done
		[ "$matched" = 1 ] || return
	fi
	tags_match_filter "$tags" || return

	if [ "$LIST_ONLY" = 1 ]; then
		printf '  %-58s %s\n' "$label" "${C_DIM}[$tags]${C_OFF}"
		return
	fi

	if [ -n "$disposition" ]; then
		printf '  %-58s %s\n' "$label" "${C_DIM}SKIP ($disposition)${C_OFF}"
		n_skip=$((n_skip + 1))
		return
	fi

	case_no=$((case_no + 1))
	local box="$WORK_ROOT/case$case_no"
	mkdir -p "$box"
	printf '%s' "$script" >"$box/.script"

	if [ -n "$setup" ]; then
		if ! (cd "$box" && printf '%s' "$setup" | /bin/sh -e) >"$box/.setup.log" 2>&1; then
			printf '  %-58s %s\n' "$label" "${C_RED}FAIL${C_OFF} (setup failed)"
			sed 's/^/      /' "$box/.setup.log"
			n_fail=$((n_fail + 1)); failed_names+=("$label")
			return
		fi
	fi

	local -a base_env=(env -i
		"PATH=/usr/bin:/bin:/usr/sbin:/sbin"
		"HOME=$box" "TERM=dumb" "LC_ALL=C" "SHLVL=1")
	local kv
	for kv in $envs; do base_env+=("$kv"); done

	local -a runner=()
	[ "$USE_VALGRIND" = 1 ] && runner=($SH42_VALGRIND --error-exitcode=99)

	local -a invoke
	case "$mode" in
		c)    invoke=("${runner[@]}" "$SH42_BIN" -c "$script") ;;
		file) invoke=("${runner[@]}" "$SH42_BIN" "$box/.script") ;;
		*)    invoke=("${runner[@]}" "$SH42_BIN") ;;
	esac

	local got_status
	if [ "$mode" = "stdin" ]; then
		(cd "$box" && "${base_env[@]}" timeout "$SH42_TIMEOUT" "${invoke[@]}" \
			<"$box/.script" >"$box/.out" 2>"$box/.err")
	else
		(cd "$box" && "${base_env[@]}" timeout "$SH42_TIMEOUT" "${invoke[@]}" \
			</dev/null >"$box/.out" 2>"$box/.err")
	fi
	got_status=$?

	if [ -n "$SH42_PROMPT_RE" ]; then
		sed -E "s/$SH42_PROMPT_RE//g" "$box/.out" >"$box/.out.clean" \
			&& mv "$box/.out.clean" "$box/.out"
	fi

	# Oracle mode: derive the expectation from a reference shell instead of
	# from literals in the .t file.
	if [ -n "$oracle" ]; then
		local ref="$SH42_ORACLE"
		[ "$oracle" != "yes" ] && ref="$oracle"
		local refbox="$box/.oracle"
		mkdir -p "$refbox"
		[ -n "$setup" ] && (cd "$refbox" && printf '%s' "$setup" | /bin/sh -e) >/dev/null 2>&1
		local -a ref_env=(env -i "PATH=/usr/bin:/bin:/usr/sbin:/sbin"
			"HOME=$refbox" "TERM=dumb" "LC_ALL=C" "SHLVL=1")
		for kv in $envs; do ref_env+=("$kv"); done
		(cd "$refbox" && "${ref_env[@]}" \
			timeout "$SH42_TIMEOUT" "$ref" <"$box/.script" \
			>"$box/.refout" 2>"$box/.referr")
		want_status="$?"
		want_out="$(cat "$box/.refout"; printf x)"; want_out="${want_out%x}"
		have_out=1
		if [ -s "$box/.referr" ]; then err_policy="nonempty"; else err_policy="empty"; fi
	fi

	local -a problems=()

	if [ "$have_out" = 1 ]; then
		local got_out
		got_out="$(cat "$box/.out"; printf x)"; got_out="${got_out%x}"
		if [ "$got_out" != "$want_out" ]; then
			printf '%s' "$want_out" >"$box/.want"
			problems+=("stdout differs:")
			problems+=("$(diff -u --label expected "$box/.want" --label actual "$box/.out" | tail -n +3)")
		fi
	fi

	case "$err_policy" in
		exact)
			local got_err
			got_err="$(cat "$box/.err"; printf x)"; got_err="${got_err%x}"
			if [ "$got_err" != "$want_err" ]; then
				printf '%s' "$want_err" >"$box/.wanterr"
				problems+=("stderr differs:")
				problems+=("$(diff -u --label expected "$box/.wanterr" --label actual "$box/.err" | tail -n +3)")
			fi
			;;
		empty)
			[ -s "$box/.err" ] && problems+=("expected no stderr, got: $(head -c 200 "$box/.err")")
			;;
		nonempty)
			[ -s "$box/.err" ] || problems+=("expected a diagnostic on stderr, got nothing")
			;;
	esac

	# POSIX pins an exact exit status far less often than people assume — for
	# `cd` to a missing directory or a failed redirection it only requires
	# "greater than zero", and dash says 2 where bash says 1. `--- status
	# nonzero` is for those; don't over-specify them.
	if [ "$want_status" = "nonzero" ]; then
		if [ "$got_status" = 0 ]; then
			problems+=("exit status: want non-zero, got 0")
		elif [ "$got_status" = 124 ]; then
			problems+=("timed out after ${SH42_TIMEOUT}s")
		fi
	elif [ -n "$want_status" ] && [ "$got_status" != "$want_status" ]; then
		if [ "$got_status" = 124 ]; then
			problems+=("timed out after ${SH42_TIMEOUT}s (wanted exit $want_status)")
		elif [ "$got_status" = 99 ] && [ "$USE_VALGRIND" = 1 ]; then
			problems+=("valgrind reported errors:")
			problems+=("$(head -n 20 "$box/.err")")
		else
			problems+=("exit status: want $want_status, got $got_status")
		fi
	fi

	local ok=1
	[ "${#problems[@]}" -gt 0 ] && ok=0

	if [ "$ok" = 1 ]; then
		if stage_is_implemented "$tags"; then
			printf '  %-58s %s\n' "$label" "${C_GRN}PASS${C_OFF}"
			n_pass=$((n_pass + 1))
		else
			printf '  %-58s %s\n' "$label" "${C_GRN}XPASS${C_OFF}${C_DIM}  (stage not in stages.conf yet)${C_OFF}"
			n_xpass=$((n_xpass + 1))
		fi
	elif stage_is_implemented "$tags"; then
		printf '  %-58s %s\n' "$label" "${C_RED}FAIL${C_OFF}"
		printf '%s\n' "${problems[@]}" | sed 's/^/      /'
		n_fail=$((n_fail + 1)); failed_names+=("$label")
	else
		printf '  %-58s %s\n' "$label" "${C_YEL}PENDING${C_OFF}"
		[ "$VERBOSE" = 1 ] && printf '%s\n' "${problems[@]}" | sed 's/^/      /'
		n_pending=$((n_pending + 1))
	fi

	if [ "$VERBOSE" = 1 ]; then
		echo "      ${C_DIM}--- script${C_OFF}"; sed 's/^/        /' "$box/.script"
		echo "      ${C_DIM}--- stdout${C_OFF}"; sed 's/^/        /' "$box/.out"
		echo "      ${C_DIM}--- stderr${C_OFF}"; sed 's/^/        /' "$box/.err"
		echo "      ${C_DIM}--- status $got_status${C_OFF}"
	fi

	[ "$KEEP" = 0 ] && rm -rf "$box"
}

# --------------------------------------------------------------- parsing ---

parse_file()
{
	local file="$1"
	local name="" tags="" section="" disposition=""
	local script="" setup="" want_out="" want_err="" envs=""
	local have_out=0 err_policy="" want_status="" oracle="" mode="$SH42_MODE"
	local line

	flush()
	{
		[ -z "$name" ] && return
		run_one "$file" "$name" "$tags" "$script" "$setup" \
			"$want_out" "$have_out" "$want_err" "$err_policy" \
			"$want_status" "$oracle" "$mode" "$envs" "$disposition"
		name=""; tags=""; script=""; setup=""; want_out=""; want_err=""
		have_out=0; err_policy=""; want_status=""; oracle=""; mode="$SH42_MODE"
		section=""; disposition=""; envs=""
	}

	while IFS= read -r line || [ -n "$line" ]; do
		case "$line" in
			'=== '*)
				flush
				name="${line#=== }"
				if [[ "$name" =~ ^(.*[^[:space:]])[[:space:]]*\[([^]]*)\][[:space:]]*$ ]]; then
					tags="${BASH_REMATCH[2]}"
					name="${BASH_REMATCH[1]}"
				fi
				section=""
				continue
				;;
			'--- '*|'---')
				local directive="${line#--- }"
				[ "$line" = "---" ] && directive=""
				case "$directive" in
					run)          section="run" ;;
					setup)        section="setup" ;;
					out)          section="out"; have_out=1 ;;
					err)          section="err"; err_policy="exact" ;;
					err-empty)    section=""; err_policy="empty" ;;
					err-nonempty) section=""; err_policy="nonempty" ;;
					status\ *)    section=""; want_status="${directive#status }" ;;
					oracle)       section=""; oracle="yes" ;;
					oracle\ *)    section=""; oracle="${directive#oracle }" ;;
					mode\ *)      section=""; mode="${directive#mode }" ;;
					env\ *)       section=""; envs="$envs ${directive#env }" ;;
					skip\ *)      section=""; disposition="${directive#skip }" ;;
					manual\ *)    section=""; disposition="manual: ${directive#manual }" ;;
					*)
						echo "${C_YEL}warning${C_OFF}: $file: unknown directive '--- $directive'" >&2
						section=""
						;;
				esac
				continue
				;;
		esac
		case "$section" in
			run)   script="$script$line"$'\n' ;;
			setup) setup="$setup$line"$'\n' ;;
			out)   want_out="$want_out$line"$'\n' ;;
			err)   want_err="$want_err$line"$'\n' ;;
		esac
	done <"$file"
	flush
}

# ------------------------------------------------------------------ main ---

if [ "$LIST_ONLY" = 0 ]; then
	echo "${C_BLU}== integration ==${C_OFF} $SH42_BIN  ${C_DIM}(mode: $SH42_MODE, oracle: $SH42_ORACLE)${C_OFF}"
fi

for f in "${CASE_FILES[@]}"; do
	parse_file "$f"
done

[ "$LIST_ONLY" = 1 ] && exit 0

echo
printf '%s\n' "${C_BLU}integration summary${C_OFF}: ${C_GRN}$n_pass pass${C_OFF}, ${C_RED}$n_fail fail${C_OFF}, ${C_YEL}$n_pending pending${C_OFF}, ${C_GRN}$n_xpass xpass${C_OFF}, $n_skip skip"

if [ "$n_xpass" -gt 0 ]; then
	echo "${C_DIM}$n_xpass case(s) passed for stages not yet listed in stages.conf — add them so regressions count.${C_OFF}"
fi

rc=0
[ "$n_fail" -gt 0 ] && rc=1
[ "$STRICT" = 1 ] && [ "$n_pending" -gt 0 ] && rc=1
exit $rc

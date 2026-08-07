#!/usr/bin/env bash
# run_all.sh — the whole 42sh test suite: unit tests then integration tests.
#
#   ./run_all.sh                  everything, default settings
#   ./run_all.sh --unit           unit tests only
#   ./run_all.sh --integration    integration tests only
#   ./run_all.sh --valgrind       both, under valgrind
#   ./run_all.sh --strict         PENDING counts as failure (release gate)
#
# Any other option is passed straight through to both runners, so
#   ./run_all.sh --tags B6
# works, as does
#   ./run_all.sh -v
#
# Configuration (which repo, which binary, which compiler) lives in
# config.sh; every value there is overridable from the environment.

set -u

SUITE_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

DO_UNIT=1
DO_INTEGRATION=1
PASSTHROUGH=()

while [ $# -gt 0 ]; do
	case "$1" in
		--unit)        DO_INTEGRATION=0 ;;
		--integration) DO_UNIT=0 ;;
		-h|--help)
			sed -n '2,20p' "${BASH_SOURCE[0]}" | sed 's/^# \{0,1\}//'
			exit 0
			;;
		*) PASSTHROUGH+=("$1") ;;
	esac
	shift
done

# --tags is an integration-only flag; don't hand it to the unit runner.
UNIT_ARGS=()
skip_next=0
for a in "${PASSTHROUGH[@]:-}"; do
	[ -z "$a" ] && continue
	if [ "$skip_next" = 1 ]; then skip_next=0; continue; fi
	case "$a" in
		--tags)   skip_next=1; continue ;;
		--tags=*) continue ;;
		--keep)   continue ;;
	esac
	UNIT_ARGS+=("$a")
done

rc=0

if [ "$DO_UNIT" = 1 ]; then
	"$SUITE_DIR/unit/run_unit.sh" "${UNIT_ARGS[@]:-}" || rc=1
	echo
fi

if [ "$DO_INTEGRATION" = 1 ]; then
	"$SUITE_DIR/integration/run_integration.sh" "${PASSTHROUGH[@]:-}" || rc=1
fi

exit $rc

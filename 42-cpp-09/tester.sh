#!/bin/sh

PROGRAM="./ex02"
X_NUMBERS=3000
Y_TIMES=50
ALLOW_REPEATS="false"
RANGE_MIN=-500
RANGE_MAX=500
LOG_FILE="tester_tests.log"
FAIL_FILE="tester_tests_fails.log"

if [ "$1" = "-h" ] || [ "$1" = "--help" ]; then
    echo "Usage: $0 [x_numbers] [y_times] [allow_repeats: true|false]"
    echo "Example: $0 3000 50 true"
    exit 0
fi

if [ -n "$1" ]; then X_NUMBERS=$1; fi
if [ -n "$2" ]; then Y_TIMES=$2; fi
if [ -n "$3" ]; then ALLOW_REPEATS=$3; fi

if [ ! -x "$PROGRAM" ]; then
    echo "Error: '$PROGRAM' not found or is not executable."
    echo "Please run 'make' first."
    exit 1
fi

if [ "$ALLOW_REPEATS" = "false" ] && [ "$X_NUMBERS" -gt $((RANGE_MAX - RANGE_MIN + 1)) ]; then
    echo "Error: X_NUMBERS is greater than the available unique range. Enable repeats or widen range."
    exit 1
fi

> "$LOG_FILE"
> "$FAIL_FILE"

echo "=================================================="
echo " Starting Test: Sorting $X_NUMBERS numbers, $Y_TIMES times (Repeats: $ALLOW_REPEATS)"
echo "=================================================="

success_count=0
failure_count=0

i=1
while [ $i -le $Y_TIMES ]; do
    # could not get shuf to work with negative numbers, so i use seq
    if [ "$ALLOW_REPEATS" = "true" ]; then
        ARGS=$(seq -- "$RANGE_MIN" "$RANGE_MAX" | shuf -n "$X_NUMBERS" -r | tr '\n' ' ')
    else
        ARGS=$(seq -- "$RANGE_MIN" "$RANGE_MAX" | shuf -n "$X_NUMBERS" | tr '\n' ' ')
    fi

    echo "Run $i: $ARGS" >> "$LOG_FILE"

    OUTPUT=$($PROGRAM $ARGS 2>&1)
    EXIT_CODE=$?

    if [ $EXIT_CODE -ne 0 ] || echo "$OUTPUT" | grep -q "FAILED"; then
        echo "[Run $i/$Y_TIMES] FAILED"
        echo "Run $i FAILED with arguments: $ARGS" >> "$FAIL_FILE"
        if [ -n "$OUTPUT" ]; then
            echo "   Error context: $(echo "$OUTPUT" | tail -n 2)"
            echo "Output context:\n$OUTPUT\n---" >> "$FAIL_FILE"
        fi
        failure_count=$((failure_count + 1))
    else
        echo "[Run $i/$Y_TIMES]  SUCCESS"
        success_count=$((success_count + 1))
    fi

    i=$((i + 1))
done

SUCCESS_RATE=$(awk "BEGIN {printf \"%.2f\", ($success_count / $Y_TIMES) * 100}")

echo "--------------------------------------------------"
echo "                      RESULTS                     "
echo "--------------------------------------------------"
echo "Numbers    : $X_NUMBERS"
echo "Total Runs : $Y_TIMES"
echo "Repeats    : $ALLOW_REPEATS"
echo 
echo "Successes  : $success_count"
echo "Failures   : $failure_count"
echo "Success Rate: ${SUCCESS_RATE}%"
echo "--------------------------------------------------"

if [ $failure_count -gt 0 ]; then
    exit 1
fi
exit 0
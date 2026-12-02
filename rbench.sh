#!/bin/bash
# Usage: ./run.sh <day> [runs]
# Default runs = 1

runs=${2:-1}
total_time=0

cd day$1 || exit 1

run_and_accumulate() {
    local output
    output=$("$@")

    echo "$output"

    # Extract numeric time (assumes: "Program Time: X ms")
    local time
    time=$(echo "$output" | grep -oE '[0-9]+\.[0-9]+' | head -n 1)

    # Fallback if parsing fails
    if [[ -z "$time" ]]; then
        echo "Failed to parse time"
        return 1
    fi

    total_time=$(awk -v t1="$total_time" -v t2="$time" 'BEGIN {print t1 + t2}')
}

if (( $1 == 10 )); then
    cd ../build || exit 1
    make 1> /dev/null
    if [ $? -eq 0 ]; then
        for ((i=1; i<=runs; i++)); do
            run_and_accumulate ./day10
        done

        rm -f day10
    fi
else
    g++ -O3 -std=c++23 -Wall day$1.cc -o __program__
    if [ $? -eq 0 ]; then
        for ((i=1; i<=runs; i++)); do
            run_and_accumulate ./__program__
        done

        rm -f __program__
    fi
fi

# Compute average
avg=$(awk -v total="$total_time" -v n="$runs" 'BEGIN {print total / n}')

echo "-----------------------------"
echo "Runs: $runs"
echo "Average Time: $avg ms"

read -n 1 -s -r -p ""
clear
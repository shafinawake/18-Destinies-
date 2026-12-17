#!/bin/sh
set -eu
game=${1:-./discrete_adventure}

# EOF at the name, either kind of prompt, or after the final story choice
# must never award an ending for an unfinished run.
for prefix in '' 'Tester\n' 'Tester\na\n' 'Tester\na\n1\n' \
    'Tester\na\n1\na\n1\na\n26\na\n32\nb\n9\nc\n14\nc\n8\nc\n'; do
    output=$(printf '%b' "$prefix" | "$game" --no-color --fast --no-log)
    case "$output" in *'RUN SUMMARY'*) echo 'Premature ending on EOF' >&2; exit 1;; esac
done

output=$({
    printf '\nabc\n%080d\n A \n1 extra\n4294967297\n h \nH\n0\n1\n' 0
    printf 'a\n1\na\n26\na\n32\nb\n9\nc\n14\nc\n8\nc\n20\n'
    printf 'bad\n Y \nReplay\n'
    puzzle=0
    while [ "$puzzle" -lt 8 ]; do
        printf 'a\n-1\n-1\n'
        puzzle=$((puzzle + 1))
    done
    printf 'n\n'
} | "$game" --no-color --fast --no-log)

require_output() {
    case "$output" in *"$1"*) ;; *) echo "Missing: $1" >&2; exit 1;; esac
}
require_output 'ENDING #18 OF 18'
require_output 'Player: Adventurer | Puzzles: 8/8 | Hints: 1 | Score: 975/1000'
require_output 'Q1=a Q2=a | Q3=a Q4=a | Q5=b Q6=c | Q7=c Q8=c'
require_output 'ENDING #1 OF 18'
require_output 'Player: Replay | Puzzles: 0/8 | Hints: 0 | Score: 0/1000'
echo '[PASS] Terminal input, hints, retries, EOF, and replay verified.'

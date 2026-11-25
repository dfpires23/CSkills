#!/usr/bin/env bash

# set -uo pipefail (Without -e, allowing the loop to continue even if a test fails)
set -uo pipefail

# Ensure we are in the root directory
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"

echo "==============================================="

count=0
passed=0
failed=0
missing=0

# Look for AC01/, AC09/, etc. directories
for directory in AC[0-9][0-9]/; do

    ac_name="${directory%/}"

    # Directories without a Makefile are reported, not run
    if [[ ! -f "$directory/Makefile" ]]; then
        printf " %-6s | --- No Make available ---\n" "$ac_name"
        missing=$((missing + 1))
        count=$((count + 1))
        continue
    fi

    # Start the isolated subshell
    (
        cd -- "$directory"

        # TRAP: Always clean the directory at the end, silently
        trap 'make clean >/dev/null 2>&1 || true' EXIT

        # 1. Try to compile (keep the output to show it on failure)
        if out=$(make 2>&1); then
            comp="OK"

            # 2. If compilation succeeded, try to run the tests
            if out=$(make run 2>&1); then
                result="PASSED"
                exit_code=0
            else
                result="FAILED"
                exit_code=1
            fi
        else
            comp="FAILED"
            result="SKIPPED"
            exit_code=1
        fi

        # Print the table row for this AC
        printf " %-6s | Compilation: %-6s | Tests: %-8s\n" "$ac_name" "$comp" "$result"

        # On failure, show the last lines of the output to see why
        if (( exit_code != 0 )); then
            printf '%s\n' "$out" | tail -n 5 | sed 's/^/      > /'
        fi

        # Pass the result out of the subshell
        exit "$exit_code"
    )

    # Count the result of the subshell
    if [ $? -eq 0 ]; then
        passed=$((passed + 1))
    else
        failed=$((failed + 1))
    fi

    count=$((count + 1))
done

if (( count == 0 )); then
    echo "No AC directory found." >&2
    exit 1
fi

echo "==============================================="
printf " Summary: %d passed, %d failed, %d missing\n" "$passed" "$failed" "$missing"
echo "==============================================="

# Exit with an error only if any criterion failed (so the root make knows)
(( failed == 0 ))
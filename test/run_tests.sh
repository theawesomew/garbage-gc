#!/usr/bin/env bash
set -u

SCRIPT_DIR=$(cd "$(dirname "$0")" && pwd)
PARENT_DIR=$(dirname "$SCRIPT_DIR")
SRC_DIR="$PARENT_DIR/src"

cd "$SCRIPT_DIR"

pass=0
fail=0
failed=()

for src in *.c; do
    test_name="${src%.c}"
    echo "=== Building $test_name ==="
    if ! gcc -g -fsanitize=address \
            -o "$test_name" \
            -I"$SRC_DIR" \
	    "$SRC_DIR/tree.c" \
            "$SRC_DIR/gc.c" \
            "$src"; then
        echo "BUILD FAILED: $test_name"
        fail=$((fail + 1))
        failed+=("$test_name (build)")
        continue
    fi

    echo "=== Running $test_name ==="
    output=$(./"$test_name" 2>&1)
    status=$?

    if echo "$output" | grep -q "AddressSanitizer"; then
        echo "ASAN ERROR in $test_name:"
        echo "$output"
        fail=$((fail + 1))
        failed+=("$test_name (asan)")
    elif [ "$status" -ne 0 ]; then
        echo "NONZERO EXIT ($status) in $test_name:"
        echo "$output"
        fail=$((fail + 1))
        failed+=("$test_name (exit $status)")
    else
        echo "PASS: $test_name"
        pass=$((pass + 1))
    fi
    rm -f "$test_name"
done

echo
echo "Passed: $pass  Failed: $fail"
if [ "$fail" -gt 0 ]; then
    printf 'FAILED: %s\n' "${failed[@]}"
    exit 1
fi
exit 0

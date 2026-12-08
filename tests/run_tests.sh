#!/bin/sh
# Pipes known inputs into series_sum and checks the output. Usage: tests/run_tests.sh ./series_sum
BIN=${1:-./series_sum}
pass=0
fail=0

# expect_ok "<stdin tokens>" "<expected substring>"
expect_ok() {
    out=$(printf '%s\n' "$1" | "$BIN" 2>/dev/null)
    status=$?
    case "$out" in
        *"$2"*) [ "$status" -eq 0 ] && { pass=$((pass + 1)); return; } ;;
    esac
    fail=$((fail + 1))
    echo "FAIL: input '$1' expected '$2' (exit $status)"
    echo "$out" | tail -3
}

# expect_reject "<stdin tokens>": must exit non-zero
expect_reject() {
    printf '%s\n' "$1" | "$BIN" >/dev/null 2>&1
    status=$?
    if [ "$status" -eq 1 ]; then
        pass=$((pass + 1))
    else
        fail=$((fail + 1))
        echo "FAIL: input '$1' should be rejected with exit 1, got $status"
    fi
}

# 1 A.P.: a=2 n=3 d=5 -> 2 + 7 + 12
expect_ok "1 2 3 5" "2 + 7 + 12 = 21"
expect_ok "1 10 4 -3" "10 + 7 + 4 + 1 = 22"
expect_ok "1 5 1 0" "5 = 5"
# 2 G.P.: a=1 n=4 r=2 -> 1+2+4+8
expect_ok "2 1 4 2" "Sum of the G.P.: 15.000000"
expect_ok "2 1 4 2" "Last term of the G.P.: 8.000000"
expect_ok "2 3 5 1" "Sum of the G.P.: 15.000000"
# 3 harmonic H_4 = 25/12
expect_ok "3 4" "= 2.083333"
expect_ok "3 1" "= 1.000000"
# 4 harmonic with terms
expect_ok "4 4" "1 + 1/2 + 1/3 + 1/4"
expect_ok "4 4" "sum of the given series is 2.08"
# 5 squares, 6 cubes
expect_ok "5 3" "1^2 + 2^2 + 3^2 = 14"
expect_ok "5 100" "= 338350"
expect_ok "6 3" "1^3 + 2^3 + 3^3 = 36"
expect_ok "6 100" "= 25502500"
# 7 cosine: terms up to x^4 at 60 degrees, library cos(60) = 0.5
expect_ok "7 4 60" "Sum of the cosine series = 0.501796"
expect_ok "7 20 60" "Sum of the cosine series = 0.500000"
expect_ok "7 20 60" "library function = 0.500000"

# invalid input is rejected, never hangs
expect_reject ""
expect_reject "9"
expect_reject "abc"
expect_reject "1 2 0 5"
expect_reject "1 2 x 5"
expect_reject "1 2 3"
expect_reject "2 1 5000 2"
expect_reject "3 0"
expect_reject "5 -4"
expect_reject "7 4 nan"

echo "passed: $pass, failed: $fail"
[ "$fail" -eq 0 ]

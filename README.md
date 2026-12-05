# Sum of series calculator

A small C program that computes the sum of common series from a text menu. The original program is kept unchanged as `CALCULATION-OF-SUM-OF-SERIES-FOR-QUEING-THEORY-FOR-PATTERN-ANALYSIS-OF-RAW-DATA`; `series_sum.c` is the cleaned version (LF line endings, input validation, no compiler warnings).

## What it computes and the formulas

| Option | Series | Formula used |
|---|---|---|
| 1 | Arithmetic: a, a+d, ..., a+(n-1)d | S = n(2a + (n-1)d) / 2 |
| 2 | Geometric: a, ar, ..., ar^(n-1) | S = a(1 - r^n) / (1 - r); S = n a when r = 1; last term = a r^(n-1) |
| 3 | Harmonic: 1 + 1/2 + ... + 1/n | summed term by term |
| 4 | Same series as 3, with the terms listed | summed term by term |
| 5 | 1^2 + 2^2 + ... + n^2 | n(n+1)(2n+1) / 6 |
| 6 | 1^3 + 2^3 + ... + n^3 | (n(n+1)/2)^2 |
| 7 | cos(x) series: 1 - x^2/2! + x^4/4! - ... up to power n | partial sum, x in degrees converted to radians, compared with the C library `cos` |

Input order per option: 1 asks first term, number of terms, common difference; 2 asks first term, number of terms, common ratio; 3 to 6 ask n; 7 asks the highest even power n, then x in degrees. For example `1 2 3 5` (A.P., a=2, n=3, d=5) gives `2 + 7 + 12 = 21`. Long series are printed abbreviated (more than 20 terms).

Accepted ranges: A.P. |a|, |d| <= 1,000,000 and n <= 100,000; G.P. n <= 1,000 and |a|, |r| <= 1,000,000; harmonic n <= 10,000,000; squares and cubes n <= 50,000 (so the 64-bit result cannot overflow); cosine n in 0..40 and |x| <= 36,000 degrees. Anything else, a non-number, or missing input prints a message on stderr and exits with status 1.

## Differences from the original program

- G.P. sum: the original used r^(n+1) (the sum of n+1 terms); this version uses r^n, matching "n terms".
- A.P. listing: the original looped on the value (`i <= tn`), which never ended for d = 0 and printed nothing for negative d; this version loops over the term index.
- Cubes: the original computed `pow(...)` on an int, truncating; this version uses exact 64-bit integers.
- Cosine: pi is `M_PI` (the original used 3.142), results print with 6 decimals, and the input is the highest even power (the original prompt called it a number of terms).
- Input is validated (the original ignored `scanf` results) and values are wider types (`long long`, `double`).

## Build, run, test

Requires a C compiler (gcc or clang) and make.

```bash
make            # builds ./series_sum with -Wall -Wextra -pedantic
./series_sum    # interactive
echo "1 2 3 5" | ./series_sum
make test       # runs tests/run_tests.sh: 27 checks covering every menu option and invalid input
```

CI (`.github/workflows/ci.yml`) builds with `-Werror` and runs `make test` on every push.

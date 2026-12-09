# Sum of series calculator

A small C program that computes the sum of arithmetic, geometric, harmonic, squares, cubes and cosine series from a text menu, with input validation and exact integer results where possible.

[![CI](https://github.com/RijulBhardwaj/c---project---pattern-analysis-/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/RijulBhardwaj/c---project---pattern-analysis-/actions/workflows/ci.yml)

## Features

- Seven series from one text menu: arithmetic, geometric, harmonic, harmonic with listed terms, sum of squares, sum of cubes and the cosine series.
- Closed-form formulas with exact 64-bit integer results where possible (squares, cubes, A.P.).
- Input validation: out-of-range values, non-numbers and missing input print a message on stderr and exit with status 1.
- Long series are printed abbreviated (more than 20 terms).
- Cosine option compares the partial sum against the C library `cos`.
- Compiles warning-free with `-Wall -Wextra -pedantic`; CI builds with `-Werror`.

## Use cases

- Students learning series formulas or checking homework answers.
- Teaching example of a small, warning-free C program with input validation and a shell test suite.
- Seeing the truncation error of a Maclaurin partial sum against `cos` (see the cosine example above).

Not a numerical library.

## Quick start

Requires a C compiler (gcc or clang) and make.

```bash
make            # builds ./series_sum
./series_sum    # interactive menu
echo "1 2 3 5" | ./series_sum
make test       # runs tests/run_tests.sh
```

## Example output

Captured from the built program (`make`, then piping the answers; prompts run together because stdin is piped):

```
$ echo "1 2 3 5" | ./series_sum        # A.P.: a=2, n=3, d=5
... Sum of the A.P. series is: 2 + 7 + 12 = 21
$ echo "2 1 5 2" | ./series_sum        # G.P.: a=1, n=5, r=2
... Last term of the G.P.: 16.000000
Sum of the G.P.: 31.000000
$ echo "5 10" | ./series_sum           # squares up to n=10
... Sum of the series: 1^2 + 2^2 + 3^2 + 4^2 + 5^2 + 6^2 + 7^2 + 8^2 + 9^2 + 10^2 = 385
$ echo "7 4 60" | ./series_sum         # cosine series, highest power 4, x=60 deg
... Sum of the cosine series = 0.501796
The value of cos(60) using the library function = 0.500000
```

## Series and formulas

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

## Tests and CI

`make test` runs `tests/run_tests.sh`: 27 checks covering every menu option and invalid input (27 passed, 0 failed locally). CI (`.github/workflows/ci.yml`) builds with `-Werror` and runs the same on every push and pull request. There is no web UI, so there is no deploy step.

## Limitations

- Fixed input ranges (see "Accepted ranges" above); results use `long long` and `double`, so very large inputs are rejected rather than computed.
- Interactive text menu only.
- No performance or accuracy benchmark; the cosine example shows the truncation error of a 4th-power partial sum (0.501796 vs 0.500000).

## Differences from the original program

- G.P. sum: the original used r^(n+1) (the sum of n+1 terms); this version uses r^n, matching "n terms".
- A.P. listing: the original looped on the value (`i <= tn`), which never ended for d = 0 and printed nothing for negative d; this version loops over the term index.
- Cubes: the original computed `pow(...)` on an int, truncating; this version uses exact 64-bit integers.
- Cosine: pi is `M_PI` (the original used 3.142), results print with 6 decimals, and the input is the highest even power (the original prompt called it a number of terms).
- Input is validated (the original ignored `scanf` results) and values are wider types (`long long`, `double`).

The original program is kept unchanged as `CALCULATION-OF-SUM-OF-SERIES-FOR-QUEING-THEORY-FOR-PATTERN-ANALYSIS-OF-RAW-DATA`; `series_sum.c` is the cleaned version (LF line endings, input validation, no compiler warnings).

## Project structure

```text
series_sum.c        # cleaned program
Makefile            # build and test targets
tests/run_tests.sh  # 27 shell checks
CALCULATION-OF-SUM-OF-SERIES-...  # original program, unchanged
.github/workflows/ci.yml
```

No data files and no LICENSE file yet.

<!-- ai-profile:start -->
## Author

Built by **Rijul Bhardwaj**, AI Engineer at Accion Labs (Bengaluru, India).

[Portfolio](https://personal-website.rijul-ec21.workers.dev/) · [GitHub](https://github.com/RijulBhardwaj) · [LinkedIn](https://www.linkedin.com/in/rijul-bhardwaj-22206629a)

To cite this project, use **Cite this repository** on the GitHub page (from `CITATION.cff`).
<!-- ai-profile:end -->

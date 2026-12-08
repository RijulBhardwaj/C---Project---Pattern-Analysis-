/*
 * series_sum.c - sums of common series (arithmetic, geometric, harmonic,
 * squares, cubes, cosine Taylor series) chosen from a text menu.
 *
 * Cleaned version of the original program in this repository
 * (CALCULATION-OF-SUM-OF-SERIES-FOR-QUEING-THEORY-FOR-PATTERN-ANALYSIS-OF-RAW-DATA).
 * Differences from the original are listed in README.md.
 *
 * Build: make     Run: ./series_sum     Test: make test
 * Exit status: 0 on success, 1 on invalid or missing input.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TERMS_SHOWN 20

static int fail(const char *msg)
{
    fprintf(stderr, "Invalid input: %s\n", msg);
    return 1;
}

/* Read one whitespace-separated token and parse it as a whole number in [lo, hi]. */
static int read_long(const char *prompt, long lo, long hi, long *out)
{
    char tok[64];
    char *end;
    long v;

    printf("%s", prompt);
    fflush(stdout);
    if (scanf("%63s", tok) != 1) {
        return fail("missing value");
    }
    v = strtol(tok, &end, 10);
    if (*end != '\0') {
        return fail("expected a whole number");
    }
    if (v < lo || v > hi) {
        fprintf(stderr, "Invalid input: value must be between %ld and %ld\n", lo, hi);
        return 1;
    }
    *out = v;
    return 0;
}

/* Read one token and parse it as a finite real number in [lo, hi]. */
static int read_double(const char *prompt, double lo, double hi, double *out)
{
    char tok[64];
    char *end;
    double v;

    printf("%s", prompt);
    fflush(stdout);
    if (scanf("%63s", tok) != 1) {
        return fail("missing value");
    }
    v = strtod(tok, &end);
    if (*end != '\0' || !isfinite(v)) {
        return fail("expected a finite number");
    }
    if (v < lo || v > hi) {
        fprintf(stderr, "Invalid input: value must be between %g and %g\n", lo, hi);
        return 1;
    }
    *out = v;
    return 0;
}

/* 1: a, a+d, ..., a+(n-1)d.  Sum = n(2a + (n-1)d) / 2. */
static int arithmetic(void)
{
    long a, n, d, i;
    long long sum;

    if (read_long("Enter the first term of the A.P. series: ", -1000000, 1000000, &a) ||
        read_long("Enter the number of terms in the A.P. series: ", 1, 100000, &n) ||
        read_long("Enter the common difference of the A.P. series: ", -1000000, 1000000, &d)) {
        return 1;
    }
    sum = (long long)n * (2LL * a + (long long)(n - 1) * d) / 2;
    printf("Sum of the A.P. series is: ");
    for (i = 0; i < n; i++) {
        if (n > MAX_TERMS_SHOWN && i == 3) {
            printf("... + ");
            i = n - 2;
        }
        printf("%lld%s", (long long)a + (long long)i * d, i == n - 1 ? "" : " + ");
    }
    printf(" = %lld\n", sum);
    return 0;
}

/* 2: a, ar, ..., ar^(n-1).  Sum = a(1 - r^n)/(1 - r), or n*a when r == 1. */
static int geometric(void)
{
    double a, r, sum, last;
    long n;

    if (read_double("Enter the first term of the G.P. series: ", -1e6, 1e6, &a) ||
        read_long("Enter the number of terms in the G.P. series: ", 1, 1000, &n) ||
        read_double("Enter the common ratio of the G.P. series: ", -1e6, 1e6, &r)) {
        return 1;
    }
    last = a * pow(r, (double)(n - 1));
    sum = (r == 1.0) ? a * (double)n : a * (1.0 - pow(r, (double)n)) / (1.0 - r);
    if (!isfinite(last) || !isfinite(sum)) {
        return fail("result is too large to represent");
    }
    printf("Last term of the G.P.: %.6f\n", last);
    printf("Sum of the G.P.: %.6f\n", sum);
    return 0;
}

/* 3 and 4: H_n = 1 + 1/2 + ... + 1/n. Option 4 also lists the terms. */
static int harmonic(int list_terms)
{
    long n, i;
    double sum = 0.0;

    if (read_long("Enter the value of n: ", 1, 10000000, &n)) {
        return 1;
    }
    for (i = 1; i <= n; i++) {
        sum += 1.0 / (double)i;
    }
    if (list_terms) {
        printf("Series: ");
        for (i = 1; i <= n; i++) {
            if (n > MAX_TERMS_SHOWN && i == 4) {
                printf("... + ");
                i = n;
            }
            if (i == 1) {
                printf("1");
            } else {
                printf("1/%ld", i);
            }
            if (i != n) {
                printf(" + ");
            }
        }
        printf("\n");
        printf("The sum of the given series is %.2f\n", sum);
    } else {
        printf("The sum of the H.P. series is = %.6f\n", sum);
    }
    return 0;
}

/* 5 and 6: sum of k^p for k = 1..n, p = 2 or 3, in closed form. */
static int powers(int p)
{
    long n, i;
    long long sum;

    if (read_long("Enter the maximum value n of the series: ", 1, 50000, &n)) {
        return 1;
    }
    if (p == 2) {
        sum = (long long)n * (n + 1) * (2LL * n + 1) / 6;
    } else {
        long long t = (long long)n * (n + 1) / 2;
        sum = t * t;
    }
    printf("Sum of the series: ");
    for (i = 1; i <= n; i++) {
        if (n > MAX_TERMS_SHOWN && i == 4) {
            printf("... + ");
            i = n;
        }
        printf("%ld^%d%s", i, p, i == n ? "" : " + ");
    }
    printf(" = %lld\n", sum);
    return 0;
}

/* 7: cos(x) ~ sum of (-1)^k x^(2k)/(2k)! for even powers 0, 2, ..., up to n. */
static int cosine(void)
{
    long n, i;
    double deg, x, term, cosx;

    if (read_long("Enter the highest even power n of the series: ", 0, 40, &n) ||
        read_double("Enter the value of x (in degrees): ", -36000.0, 36000.0, &deg)) {
        return 1;
    }
    x = fmod(deg, 360.0) * (M_PI / 180.0);
    term = 1.0;
    cosx = 1.0;
    for (i = 2; i <= n; i += 2) {
        term *= -(x * x) / ((double)(i - 1) * (double)i);
        cosx += term;
    }
    printf("Sum of the cosine series = %.6f\n", cosx);
    printf("The value of cos(%g) using the library function = %.6f\n", deg, cos(deg * (M_PI / 180.0)));
    return 0;
}

int main(void)
{
    long choice;

    printf("Series sum calculator\n"
           "  1  arithmetic progression (A.P.)\n"
           "  2  geometric progression (G.P.)\n"
           "  3  harmonic series 1 + 1/2 + ... + 1/n\n"
           "  4  harmonic series, listing the terms\n"
           "  5  squares 1^2 + 2^2 + ... + n^2\n"
           "  6  cubes 1^3 + 2^3 + ... + n^3\n"
           "  7  cosine series of x\n");
    if (read_long("Please enter your choice (1-7): ", 1, 7, &choice)) {
        return 1;
    }
    switch (choice) {
    case 1: return arithmetic();
    case 2: return geometric();
    case 3: return harmonic(0);
    case 4: return harmonic(1);
    case 5: return powers(2);
    case 6: return powers(3);
    default: return cosine();
    }
}

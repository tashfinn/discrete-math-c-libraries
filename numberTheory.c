/*
 * numberTheory.c
 * Bodies of the functions declared in numberTheory.h.
 * Author : Miftahul Islam Tashfin (2022-3-60-034)
 */
#include "numberTheory.h"

#define NPR_MAX_N 20
#define NCR_MAX_N 60

/* Euclidean algorithm, iterative form: gcd(a, b) = gcd(b, a mod b).
 * The work is done on unsigned magnitudes, so even a negative input
 * (outside the stated limits) cannot overflow or crash. */
long long GCD(long long a, long long b)
{
    unsigned long long x = (a < 0) ? 0ULL - (unsigned long long)a : (unsigned long long)a;
    unsigned long long y = (b < 0) ? 0ULL - (unsigned long long)b : (unsigned long long)b;

    while (y != 0) {
        unsigned long long rem = x % y;
        x = y;
        y = rem;
    }
    return (long long)x;        /* GCD(0, 0) = 0, GCD(a, 0) = a */
}

/*
 * Trial division by 2, 3 and then numbers of the form 6k - 1 and 6k + 1
 * up to sqrt(n). For n <= 10^12 that is at most about 333,000 divisions.
 */
bool isPrime(long long n)
{
    if (n < 2) return false;
    if (n < 4) return true;                 /* 2 and 3 */
    if (n % 2 == 0 || n % 3 == 0) return false;

    for (long long d = 5; d <= n / d; d += 6) {   /* d <= n/d avoids d*d overflow */
        if (n % d == 0 || n % (d + 2) == 0)
            return false;
    }
    return true;
}

/* nPr = n * (n-1) * ... * (n-r+1). Largest value 20! < 2^63, so no overflow. */
long long nPr(int n, int r)
{
    if (n < 0 || r < 0 || n > NPR_MAX_N) return -1;
    if (r > n) return 0;

    long long result = 1;
    for (int i = 0; i < r; i++)
        result *= (long long)(n - i);
    return result;
}

/*
 * Multiplicative formula, using the smaller of r and n-r:
 *     C(n, k) = C(n, k-1) * (n - k + i) / i   for i = 1..k.
 * Before each multiplication the common factor g = GCD(result, i) is
 * cancelled, so the division is exact and the intermediate value never
 * grows beyond the final answer times a small factor. Every step stays
 * an exact integer and fits in a long long for n <= 60.
 */
long long nCr(int n, int r)
{
    if (n < 0 || r < 0 || n > NCR_MAX_N) return -1;
    if (r > n) return 0;

    int k = (r < n - r) ? r : n - r;        /* C(n, r) = C(n, n-r) */
    long long result = 1;

    for (int i = 1; i <= k; i++) {
        long long g = GCD(result, i);
        result /= g;                         /* result and i/g are now coprime */
        long long top = (long long)(n - k + i) / (i / g);   /* exact division */
        result *= top;
    }
    return result;
}

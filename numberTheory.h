/*
 * numberTheory.h
 * Number-theory library for CSE106 (Discrete Mathematics).
 * Author : Miftahul Islam Tashfin (2022-3-60-034)
 *
 * Declares four functions. Bodies are in numberTheory.c.
 */
#ifndef NUMBER_THEORY_H
#define NUMBER_THEORY_H

#include <stdbool.h>   /* for bool, true, false */

/*
 * GCD - greatest common divisor (Euclidean algorithm).
 * Parameters : a, b - the two numbers.
 * Returns    : gcd(a, b) as long long. GCD(0, 0) returns 0.
 * Limits     : 0 <= a, b <= 10^18. A negative input is treated as its
 *              absolute value, so the function never fails.
 */
long long GCD(long long a, long long b);

/*
 * isPrime - primality test.
 * Parameter  : n - the number to test.
 * Returns    : true if n is prime, otherwise false.
 * Limits     : 0 <= n <= 10^12. Any n < 2 (including negatives) is false.
 */
bool isPrime(long long n);

/*
 * nPr - number of permutations of r items chosen from n.
 * Parameters : n - number of items; r - number of items arranged.
 * Returns    : n! / (n - r)!  as long long.
 *              0  if r > n.
 *              -1 if n or r is negative, or n > 20.
 * Limits     : 0 <= r <= n <= 20.
 */
long long nPr(int n, int r);

/*
 * nCr - number of combinations of r items chosen from n.
 * Parameters : n - number of items; r - number of items chosen.
 * Returns    : n! / (r! (n - r)!)  as long long.
 *              0  if r > n.
 *              -1 if n or r is negative, or n > 60.
 * Limits     : 0 <= r <= n <= 60.
 */
long long nCr(int n, int r);

#endif /* NUMBER_THEORY_H */

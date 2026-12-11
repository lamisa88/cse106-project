#ifndef NUMBERTHEORY_H
#define NUMBERTHEORY_H

#include <stdbool.h>   /* defines the type bool used by isPrime */

/*
 * GCD - greatest common divisor (Euclidean algorithm).
 * Parameters : a, b - the two numbers.
 * Returns    : the greatest common divisor of a and b.
 *              GCD(0, 0) returns 0 by convention.
 *              Returns -1 if a or b is outside the limits.
 * Limits     : 0 <= a, b <= 10^18
 */
long long GCD(long long a, long long b);

/*
 * isPrime - tests whether a number is prime.
 * Parameters : n - the number to test.
 * Returns    : true if n is prime, otherwise false.
 *              Any n less than 2 (including negatives) gives false.
 *              n above the limit also gives false (it is not tested).
 * Limits     : 0 <= n <= 10^12
 */
bool isPrime(long long n);

/*
 * nPr - number of permutations of r items taken from n items.
 * Parameters : n - total items, r - items picked.
 * Returns    : n! / (n-r)!
 *              0 if r > n, and -1 if n or r is negative or n > 20.
 * Limits     : 0 <= r <= n <= 20
 */
long long nPr(int n, int r);

/*
 * nCr - number of combinations of r items taken from n items.
 * Parameters : n - total items, r - items picked.
 * Returns    : n! / (r! * (n-r)!)
 *              0 if r > n, and -1 if n or r is negative or n > 60.
 * Limits     : 0 <= r <= n <= 60
 */
long long nCr(int n, int r);

#endif /* NUMBERTHEORY_H */

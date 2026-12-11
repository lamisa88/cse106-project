#include "numberTheory.h"

#define GCD_MAX    1000000000000000000LL   /* 10^18 */
#define PRIME_MAX  1000000000000LL         /* 10^12 */
#define NPR_MAX    20
#define NCR_MAX    60

long long GCD(long long a, long long b)
{
    if (a < 0 || b < 0 || a > GCD_MAX || b > GCD_MAX)
        return -1;                 /* outside the limits */

    /* Euclidean algorithm: gcd(a, b) = gcd(b, a mod b) */
    while (b != 0) {
        long long r = a % b;
        a = b;
        b = r;
    }
    return a;                      /* GCD(0, 0) gives 0 here */
}

bool isPrime(long long n)
{
    long long d;

    if (n < 2 || n > PRIME_MAX)
        return false;
    if (n < 4)
        return true;               /* 2 and 3 */
    if (n % 2 == 0)
        return false;

    /* Try odd divisors up to sqrt(n). For n = 10^12 that is only
       500,000 steps. d <= n / d avoids computing d*d. */
    for (d = 3; d <= n / d; d += 2) {
        if (n % d == 0)
            return false;
    }
    return true;
}

long long nPr(int n, int r)
{
    long long result = 1;
    int i;

    if (n < 0 || r < 0 || n > NPR_MAX)
        return -1;
    if (r > n)
        return 0;

    /* n * (n-1) * ... * (n-r+1): r multiplications, never above 20! */
    for (i = 0; i < r; i++)
        result *= (n - i);
    return result;
}

long long nCr(int n, int r)
{
    long long result = 1;
    int i;

    if (n < 0 || r < 0 || n > NCR_MAX)
        return -1;
    if (r > n)
        return 0;

    if (r > n - r)                 /* C(n, r) = C(n, n-r): fewer steps */
        r = n - r;

    /* After step i, result equals C(n-r+i, i), which is always a whole
       number, so the division is exact. The biggest value of
       result * (n-r+i) is about 3.5 * 10^18, which still fits. */
    for (i = 1; i <= r; i++) {
        result = result * (n - r + i) / i;
    }
    return result;
}

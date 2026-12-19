#ifndef numberTheory_h
#define numberTheory_h

#include <stdbool.h>

/* GCD: greatest common divisor of a and b (Euclidean algorithm).
 * Parameters: a, b - non-negative, 0 <= a,b <= 10^18
 * Returns: GCD(a,b); GCD(0,0) = 0 */
long long GCD(long long a, long long b);

/* isPrime: checks whether n is prime.
 * Parameters: n - 0 <= n <= 10^12
 * Returns: true if prime; false for n < 2 (incl. negatives).
 * Method: trial division up to sqrt(n). */
bool isPrime(long long n);

/* nPr: permutations of r items from n.
 * Parameters: n, r - 0 <= r <= n <= 20
 * Returns: n!/(n-r)!; 0 if r>n; -1 if n<0 or r<0 or n>20 */
long long nPr(int n, int r);

/* nCr: combinations of r items from n.
 * Parameters: n, r - 0 <= r <= n <= 60
 * Returns: C(n,r); 0 if r>n; -1 if n<0 or r<0 or n>60
 * Method: multiplicative formula C(n-r+i, i) per step. */
long long nCr(int n, int r);

#endif /* numberTheory_h */

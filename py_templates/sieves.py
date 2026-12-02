# Contents
#   np_soe          Sieve of Eratosthenes as a numpy bool array: s[i] is True iff i is prime, for 0 <= i < n
#   np_primes       the primes < n as a numpy int64 array
#   np_spf          smallest prime factor of every i < n (spf[0] = spf[1] = 0)
#   np_totient      phi(i) for every i < n
#   np_mobius       mu(i) for every i < n (mu[0] = 0)
#   np_sigma        sum of d^k over the divisors d of every i < n (k = 0 counts them; s[0] = 0)
# numpy versions of the sieves in primes.py and number_theory.py: about 10x faster, and int64 arrays instead of
# lists (n = 1e8 is 800 MB as int64, 100 MB for np_soe); each is one slice operation per prime, O(n log log n)

import numpy as np


# Sieve of Eratosthenes: s[i] is True iff i is prime, for 0 <= i < n, O(n log log n)
def np_soe(n: int) -> np.ndarray:
    s = np.ones(max(n, 2), dtype=bool)
    s[:2] = False
    for p in range(2, int(n ** 0.5) + 2):
        if p * p < n and s[p]:
            s[p * p::p] = False
    return s[:n]


# the primes < n, increasing, as int64, O(n log log n)
def np_primes(n: int) -> np.ndarray:
    return np.flatnonzero(np_soe(n)).astype(np.int64)


# smallest prime factor of every i < n, spf[0] = spf[1] = 0: the primes up to sqrt(n) overwrite their multiples from
# p^2 on, largest first, so the smallest one is left; factorize x < n by dividing by spf[x], O(n log log n)
def np_spf(n: int) -> np.ndarray:
    spf = np.arange(n, dtype=np.int64)
    spf[:2] = 0
    for p in np_primes(int(n ** 0.5) + 2)[::-1]:
        if p * p < n:
            spf[p * p::p] = p
    return spf


# phi(i) for every i < n: each prime p takes 1/p away from its multiples, O(n log log n)
def np_totient(n: int) -> np.ndarray:
    phi = np.arange(n, dtype=np.int64)
    for p in np_primes(n):
        phi[p::p] -= phi[p::p] // p
    return phi


# mu(i) for every i < n, mu[0] = 0: each prime flips the sign of its multiples and zeroes those of p^2,
# O(n log log n)
def np_mobius(n: int) -> np.ndarray:
    mu = np.ones(n, dtype=np.int64)
    mu[:1] = 0
    for p in np_primes(n):
        mu[p::p] *= -1
        mu[p * p::p * p] = 0
    return mu


# sum of d^k over the divisors d of every i < n (k = 0: number of divisors, k = 1: sum of divisors), s[0] = 0;
# multiplicative, so each prime p multiplies its multiples by sigma_k(p^e) for their exact exponent e (written for
# e = 1, 2, ... in turn, so the largest e that divides sticks); int64, so sigma_k(i) must stay below 9.2e18,
# O(n log log n)
def np_sigma(n: int, k: int = 1) -> np.ndarray:
    s = np.ones(n, dtype=np.int64)
    s[:1] = 0
    f = np.ones(n, dtype=np.int64)
    for p in map(int, np_primes(n)):
        pe, term, total = p, p ** k, 1
        while pe < n:
            total += term
            f[pe::pe] = total
            term *= p ** k
            pe *= p
        s[p::p] *= f[p::p]
    return s

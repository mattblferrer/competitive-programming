# Contents
#   fib               (F(n), F(n + 1)) by fast doubling, exact or mod m, O(log n)
#   lucas_uv          Lucas sequences (U(n), V(n)) for X(k) = P X(k - 1) - Q X(k - 2), exact or mod m, O(log n)
#   pisano            Pisano period: the period of the Fibonacci numbers mod m; uses factorize
#   zeckendorf        Zeckendorf representation: nonconsecutive Fibonacci numbers summing to n, O(log n)
#   mat_mul           product of two matrices (lists of rows), exact or mod m
#   mat_pow           A^e for a square matrix, exact or mod m, O(k^3 log e)
#   berlekamp_massey  shortest linear recurrence of s, mod a prime p or exactly over the rationals, O(n^2)
#   kth_term          k-th term (0-indexed) of a linear recurrence, exact or mod any m, O(L^2 log k)

from fractions import Fraction
from math import lcm

from primes import factorize


# (F(n), F(n + 1)) for n >= 0 (F(0) = 0, F(1) = 1), exact or mod m, by fast doubling:
# F(2k) = F(k) (2 F(k + 1) - F(k)) and F(2k + 1) = F(k)^2 + F(k + 1)^2, O(log n)
def fib(n: int, m: int | None = None) -> tuple[int, int]:
    a, b = 0, 1
    for bit in bin(n)[2:]:
        a, b = a * (2 * b - a), a * a + b * b
        if bit == "1":
            a, b = b, a + b
        if m:
            a, b = a % m, b % m
    return (a % m, b % m) if m else (a, b)


# Lucas sequences (U(n), V(n)) with U(0) = 0, U(1) = 1, V(0) = 2, V(1) = P and X(k) = P X(k - 1) - Q X(k - 2) for
# both (P = 1, Q = -1: Fibonacci and Lucas numbers; ((P + sqrt(D)) / 2)^n = (V(n) + U(n) sqrt(D)) / 2 with
# D = P^2 - 4Q, as in Pell equations), exact or mod m: [[P, -Q], [1, 0]]^n = [[U(n + 1), -Q U(n)], [U(n), ...]]
# and V(n) = 2 U(n + 1) - P U(n), O(log n)
def lucas_uv(P: int, Q: int, n: int, m: int | None = None) -> tuple[int, int]:
    M = mat_pow([[P, -Q], [1, 0]], n, m)
    u1, u = M[0][0], M[1][0]
    v = 2 * u1 - P * u
    return (u % m, v % m) if m else (u, v)


# Pisano period pi(m), the period of F(n) mod m, m >= 1: pi(p^e) divides p^(e - 1) pi(p), and pi(p) divides p - 1
# if p = +-1 (mod 5), 2 (p + 1) if p = +-2 (mod 5), with pi(2) = 3 and pi(5) = 20; start from that multiple, strip
# each prime factor q while c / q is still a period, then take the lcm over the prime powers; uses factorize
def pisano(m: int) -> int:
    res = 1
    for p, e in factorize(m).items():
        pe = p ** e
        c = (3 if p == 2 else 20 if p == 5 else p - 1 if p % 5 in (1, 4) else 2 * (p + 1)) * p ** (e - 1)
        for q in factorize(c):
            while c % q == 0 and fib(c // q, pe) == (0, 1 % pe):
                c //= q
        res = lcm(res, c)
    return res


# Zeckendorf representation of n >= 1: the Fibonacci numbers 1, 2, 3, 5, 8, ... (no two consecutive) that sum to n,
# largest first; greedy, O(log n)
def zeckendorf(n: int) -> list[int]:
    f = [1, 2]
    while f[-1] + f[-2] <= n:
        f.append(f[-1] + f[-2])
    res = []
    for x in reversed(f):
        if x <= n:
            res.append(x)
            n -= x
    return res


# product of an n x k and a k x l matrix (lists of rows), exact or mod m, O(n k l)
def mat_mul(A: list[list[int]], B: list[list[int]], m: int | None = None) -> list[list[int]]:
    Bt = list(zip(*B))
    if m:
        return [[sum(x * y for x, y in zip(row, col)) % m for col in Bt] for row in A]
    return [[sum(x * y for x, y in zip(row, col)) for col in Bt] for row in A]


# A^e for a square matrix A and e >= 0, exact or mod m, by squaring, O(k^3 log e)
def mat_pow(A: list[list[int]], e: int, m: int | None = None) -> list[list[int]]:
    k = len(A)
    R = [[int(i == j) % m if m else int(i == j) for j in range(k)] for i in range(k)]
    while e:
        if e & 1:
            R = mat_mul(R, A, m)
        A = mat_mul(A, A, m)
        e >>= 1
    return R


# shortest linear recurrence s[i] = c[0] s[i - 1] + ... + c[L - 1] s[i - L] that fits s (Berlekamp-Massey):
# mod the prime p, or exactly over the rationals when p is None (coefficients are ints when they are integers, else
# Fractions); give 2L terms or more, plus a few to guard against a false fit, O(n^2)
def berlekamp_massey(s: list[int], p: int | None = None) -> list:
    one = 1 if p else Fraction(1)
    cur, prev, L, shift, b = [one], [one], 0, 0, one
    for i in range(len(s)):
        shift += 1
        d = s[i] + sum(cur[j] * s[i - j] for j in range(1, L + 1))
        if p:
            d %= p
        if d == 0:
            continue
        coef = d * pow(b, -1, p) % p if p else d / b
        saved = cur[:]
        cur += [0] * max(0, len(prev) + shift - len(cur))
        for j, x in enumerate(prev):
            cur[j + shift] = (cur[j + shift] - coef * x) % p if p else cur[j + shift] - coef * x
        if 2 * L > i:
            continue
        L, prev, b, shift = i + 1 - L, saved, d, 0
    cur += [0] * (L + 1 - len(cur))
    c = [(-cur[j]) % p if p else -cur[j] for j in range(1, L + 1)]
    if not p and all(x.denominator == 1 for x in c):
        c = [int(x) for x in c]
    return c


# k-th term (0-indexed) of s[i] = c[0] s[i - 1] + ... + c[L - 1] s[i - L], init = the first L terms, exact or mod any
# m: x^k mod the characteristic polynomial by squaring, then dotted with init (Kitamasa), O(L^2 log k)
def kth_term(c: list[int], init: list[int], k: int, m: int | None = None) -> int:
    L = len(c)
    if L == 0:
        return 0
    if k < L:
        return init[k] % m if m else init[k]

    def mulmod(a, b):  # a * b mod (x^L - c[0] x^(L - 1) - ... - c[L - 1])
        res = [0] * (2 * L - 1)
        for i, x in enumerate(a):
            if x:
                for j, y in enumerate(b):
                    res[i + j] += x * y
        for i in range(2 * L - 2, L - 1, -1):
            t = res[i]
            if t:
                for j in range(1, L + 1):
                    res[i - j] += t * c[j - 1]
        res = res[:L]
        return [x % m for x in res] if m else res

    r, base = [1] + [0] * (L - 1), [0] * L
    if L == 1:
        base = [c[0]]
    else:
        base[1] = 1
    while k:
        if k & 1:
            r = mulmod(r, base)
        base = mulmod(base, base)
        k >>= 1
    ans = sum(x * y for x, y in zip(r, init))
    return ans % m if m else ans

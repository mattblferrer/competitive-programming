# Contents
#   floor_blocks         (q, l, r) for each block [l, r] of i with floor(n / i) = q, O(sqrt(n))
#   FloorTable           values of a function at every v = n // i, read with t(v)
#   prime_sums           sum of p^k over the primes p <= v for every v = n // i (Lucy, numpy), exact or mod
#   prime_count          number of primes <= n (Lucy, numpy), n up to ~1e11 in seconds
#   prime_residue_sums   count or sum of the primes p <= v with p = a (mod m), every a and v = n // i (Lucy)
#   du_sieve             prefix sums of f at every n // i from easy prefix sums of g and f * g (Du's sieve)
#   mertens              Mertens function M(x) at every x = n // i, as a du_sieve; uses np_mobius
#   totient_sum          sum of phi(i) for i <= x at every x = n // i, as a du_sieve; uses np_totient
#   divisor_summatory    sum of floor(n / i) for i in [1, n] (= sum of d(k), k <= n), O(n^(1/3) log n)
#   segmented_factorize  {prime: exponent} of every x in [L, R], R up to ~1e12, O((R - L) log log R)
# Python is ~50x slower than C++ here: these are fine up to n ~ 1e10-1e11; use the C++ versions beyond that

from math import isqrt

import numpy as np

from primes import primes_below
from sieves import np_mobius, np_totient


# (q, l, r) for each maximal block [l, r] of i in [1, n] with floor(n / i) = q, increasing l; there are at most
# 2 sqrt(n) blocks and the q are exactly the distinct values of n // i, O(sqrt(n))
def floor_blocks(n: int):
    l = 1
    while l <= n:
        q = n // l
        r = n // q
        yield q, l, r
        l = r + 1


# values of a function at every v = n // i: lo[v] for v <= r = isqrt(n) and hi[i] = value at n // i for i <= r;
# t(v) reads either one (v must be n // i for some i, or at most r)
class FloorTable:
    def __init__(self, n, lo, hi):
        self.n, self.r, self.lo, self.hi = n, isqrt(n), lo, hi

    def __call__(self, v):
        return int(self.lo[v] if v <= self.r else self.hi[self.n // v])


def _power_sum(v, k):  # sum of x^k over x in [1, v], k <= 3
    return (v, v * (v + 1) // 2, v * (v + 1) * (2 * v + 1) // 6, (v * (v + 1) // 2) ** 2)[k]


# sum of p^k (k <= 3) over the primes p <= v for every v = n // i, exactly or mod mod (mod below ~3e9), as a
# FloorTable (Lucy's sieve: g(v) starts as the sum of x^k over x in [2, v] and each prime p <= sqrt(n) removes the x
# with smallest prime factor p, g(v) -= p^k (g(v // p) - g(p - 1)) for v >= p^2), one numpy slice per prime and
# side, so O(n^(3/4) / log n) element operations; exact sums that could pass 2^62 switch to Python ints (slow)
def prime_sums(n: int, k: int = 0, mod: int | None = None) -> FloorTable:
    r = isqrt(n)
    big = not mod and n ** (k + 1) // (k + 1) >= 1 << 62
    dt = object if big else np.int64
    red = (lambda x: x % mod) if mod else (lambda x: x)
    lo = np.array([0] + [red(_power_sum(v, k) - 1) for v in range(1, r + 1)], dtype=dt)
    hi = np.array([0] + [red(_power_sum(n // i, k) - 1) for i in range(1, r + 1)], dtype=dt)
    for p in primes_below(r + 1):
        sp, w = lo[p - 1], red(p ** k)
        top = min(r, n // (p * p))
        k1 = min(top, r // p)  # for i <= k1 the source n // (i p) is in hi, after that in lo
        new1 = hi[1:k1 + 1] - w * red(hi[p:k1 * p + 1:p] - sp)
        idx = n // (np.arange(k1 + 1, top + 1, dtype=np.int64) * p)
        new2 = hi[k1 + 1:top + 1] - w * red(lo[idx] - sp)
        hi[1:k1 + 1], hi[k1 + 1:top + 1] = red(new1), red(new2)
        if p * p <= r:
            v = np.arange(p * p, r + 1, dtype=np.int64)
            lo[p * p:] = red(lo[p * p:] - w * red(lo[v // p] - sp))
    return FloorTable(n, lo, hi)


# number of primes <= n by Lucy's sieve in numpy, O(n^(3/4) / log n) (1e10 in about a second, 1e11 in a few)
def prime_count(n: int) -> int:
    return prime_sums(n, 0)(n) if n >= 2 else 0


# count (k = 0) or sum (k = 1) of the primes p <= v with p = a (mod m), for every residue a and every v = n // i:
# Lucy's sieve with one column per residue, where removing x = p y (smallest prime factor p) moves the class s of y
# to the class p s (mod m), so primes dividing m need no special case; returns f with f(v, a), exact (int64, so
# n up to ~4e9 for sums) or mod mod, O(m n^(3/4) / log n)
def prime_residue_sums(n: int, m: int, k: int = 0, mod: int | None = None):
    r = isqrt(n)
    red = (lambda x: x % mod) if mod else (lambda x: x)

    def init(v):  # sum of x^k over x in [2, v], by class
        row = []
        for a in range(m):
            first = a or m
            K = (v - first) // m + 1 if v >= first else 0
            row.append(K * first + m * (K * (K - 1) // 2) if k else K)
        row[1 % m] -= 1 if v >= 1 else 0
        return [red(x) for x in row]

    lo = np.array([[0] * m] + [init(v) for v in range(1, r + 1)], dtype=np.int64)
    hi = np.array([[0] * m] + [init(n // i) for i in range(1, r + 1)], dtype=np.int64)
    for p in primes_below(r + 1):
        sp, w = lo[p - 1].copy(), red(p ** k)
        top = min(r, n // (p * p))
        k1 = min(top, r // p)
        src_hi = hi[p:k1 * p + 1:p].copy()
        src_lo = lo[n // (np.arange(k1 + 1, top + 1, dtype=np.int64) * p)]
        v = np.arange(p * p, r + 1, dtype=np.int64)
        src_small = lo[v // p] if p * p <= r else None
        for s in range(m):
            t = p * s % m
            hi[1:k1 + 1, t] = red(hi[1:k1 + 1, t] - w * red(src_hi[:, s] - sp[s]))
            hi[k1 + 1:top + 1, t] = red(hi[k1 + 1:top + 1, t] - w * red(src_lo[:, s] - sp[s]))
            if src_small is not None:
                lo[p * p:, t] = red(lo[p * p:, t] - w * red(src_small[:, s] - sp[s]))

    def f(v, a):
        if v < 2:
            return 0
        return int(lo[v, a] if v <= r else hi[n // v, a])
    return f


# Du's sieve: S(x) = f(1) + ... + f(x) at every x = n // i, returned as a function, O(n^(2/3)) Python steps
#   small    [S(0), S(1), ..., S(K)] from a sieve, K ~ n^(2/3)
#   G(x)     prefix sums of some g with g(1) = 1
#   H(x)     prefix sums of the Dirichlet convolution f * g
#   mod      give a modulus, or leave it out for exact values
# how it works: S(x) = H(x) - sum over d in [2, x] of g(d) S(x // d), in blocks of equal x // d
def du_sieve(n: int, small, G, H, mod: int | None = None):
    K = len(small) - 1
    L = n // (K + 1)
    big = [0] * (L + 1)
    for i in range(L, 0, -1):
        x = n // i
        s, d = H(x), 2
        while d <= x:
            q = x // d
            e = x // q
            s -= (G(e) - G(d - 1)) * (int(small[q]) if q <= K else big[i * d])
            d = e + 1
        big[i] = s % mod if mod else s
    return lambda x: int(small[x]) if x <= K else big[n // x]


def _du_size(n):
    return max(1, min(n, int(round(n ** (2 / 3)))))


# Mertens function M(x) = sum of mu(i) for i <= x, at every x = n // i (mertens(n)(n) is M(n)): mu * 1 is 1 at 1 and
# 0 elsewhere, so G(x) = x and H(x) = 1; uses np_mobius, du_sieve
def mertens(n: int):
    K = _du_size(n)
    small = np.cumsum(np_mobius(K + 1))
    return du_sieve(n, small, lambda x: x, lambda x: 1)


# sum of phi(i) for i <= x, at every x = n // i, exact or mod mod: phi * 1 = id, so G(x) = x and H(x) = x (x + 1) / 2;
# uses np_totient, du_sieve
def totient_sum(n: int, mod: int | None = None):
    K = _du_size(n)
    small = np.cumsum(np_totient(K + 1))
    if mod:
        small %= mod
    return du_sieve(n, small, lambda x: x, lambda x: x * (x + 1) // 2, mod)


# sum of floor(n / i) for i in [1, n]: the lattice points x, y >= 1 with x y <= n, i.e. the sum of d(k) for k <= n;
# walks the convex hull of the points under y = n / x with slopes from a Stern-Brocot stack, adds the columns below
# cbrt(n) one at a time, then doubles by symmetry (min_25's algorithm), O(n^(1/3) log n)
def divisor_summatory(n: int) -> int:
    if n < 1:
        return 0
    sn = isqrt(n)
    cn = int(round(n ** (1 / 3)))
    while cn ** 3 > n:
        cn -= 1
    while (cn + 1) ** 3 <= n:
        cn += 1
    x = n // sn
    y = n // x + 1
    res = 0
    st = [(1, 0), (1, 1)]
    while True:
        lx, ly = st.pop()
        while (x + lx) * (y - ly) > n:
            res += x * ly + (ly + 1) * (lx - 1) // 2
            x, y = x + lx, y - ly
        if y <= cn:
            break
        rx, ry = lx, ly
        while True:
            lx, ly = st[-1]
            if (x + lx) * (y - ly) > n:
                break
            rx, ry = lx, ly
            st.pop()
        while True:
            mx, my = lx + rx, ly + ry
            if (x + mx) * (y - my) > n:
                lx, ly = mx, my
                st.append((lx, ly))
            else:
                if (x + mx) * (x + mx) * ly >= n * lx:
                    break
                rx, ry = mx, my
    for yy in range(y - 1, 0, -1):
        res += n // yy
    return res * 2 - sn * sn


# {prime: exponent} of every x in [L, R], in order (L >= 1, {} for 1), R up to ~1e12 or more (R - L is what costs):
# every multiple of each prime p <= sqrt(R) in the window is divided by p, and what is left is 1 or one prime;
# a multiplicative f(x) is the product of f(p^e) over the dict, O((R - L) log log R + sqrt(R))
def segmented_factorize(L: int, R: int) -> list[dict[int, int]]:
    L = max(L, 1)
    if L > R:
        return []
    rem = list(range(L, R + 1))
    fac = [{} for _ in rem]
    for p in primes_below(isqrt(R) + 1):
        for j in range((L + p - 1) // p * p - L, R - L + 1, p):
            e, x = 0, rem[j]
            while x % p == 0:
                x //= p
                e += 1
            rem[j] = x
            fac[j][p] = e
    for j, x in enumerate(rem):
        if x > 1:
            fac[j][x] = 1
    return fac

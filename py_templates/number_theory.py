# Contents
#   totient              Euler's totient phi(n); uses factorize
#   totient_sieve        phi(i) for every i < n, O(n log log n)
#   mobius               Mobius function mu(n); uses factorize
#   mobius_sieve         mu(i) for every i < n, O(n log log n)
#   divisors             sorted divisors of n >= 1; uses factorize
#   sigma                sum of d^k over the divisors d of n (k = 0 counts them); uses factorize
#   divisor_sieve        sum of d^k over the divisors of every i < n, O(n log n)
#   ext_gcd              (g, x, y) with a x + b y = g = gcd(a, b), O(log)
#   mod_inv              inverse of a mod m, None if gcd(a, m) != 1, O(log m)
#   crt                  x with x = r[i] (mod m[i]) for all i, moduli need not be coprime: (x, lcm) or None
#   carmichael           Carmichael function lambda(n), the largest multiplicative order mod n; uses factorize
#   mult_order           multiplicative order of a mod n, None if gcd(a, n) != 1; uses carmichael, factorize
#   floor_sum            sum of floor((a i + b) / m) for i in [0, n), any integers a, b, O(log m)
#   mod_sqrt             a square root of a mod an odd prime p (Tonelli-Shanks), the smaller one, None if none
#   discrete_log         smallest x >= 0 with a^x = b (mod m), None if none; baby-step giant-step, O(sqrt(m))
#   primitive_root       smallest primitive root mod a prime p; uses factorize
#   jacobi               Jacobi symbol (a / n) for odd n (Legendre symbol for prime n), O(log)
#   cornacchia           all (x, y) >= 0 with x^2 + d y^2 = m (Cornacchia over every root of -d); uses factorize, crt
#   r_eisenstein         number of (x, y) in Z^2 with x^2 + xy + y^2 = n; uses factorize
#   factorial_valuation  exponent of the prime p in n! (Legendre's formula), O(log n)
# mod_mult_inv(num, x) is an alias of mod_inv, for the old Project Euler helper

from math import gcd, isqrt, lcm, prod

from primes import factorize, primes_below


# Euler's totient phi(n) for n >= 1: n times the product of (1 - 1/p) over its primes; uses factorize
def totient(n: int) -> int:
    for p in factorize(n):
        n = n // p * (p - 1)
    return n


# phi(i) for every i < n: each prime p takes away 1/p of every multiple, one slice at a time, O(n log log n)
def totient_sieve(n: int) -> list[int]:
    phi = list(range(n))
    for p in primes_below(n):
        phi[p::p] = [x - x // p for x in phi[p::p]]
    return phi


# Mobius function mu(n) for n >= 1: 0 if a square divides n, else (-1)^(number of primes); uses factorize
def mobius(n: int) -> int:
    f = factorize(n)
    return 0 if any(e > 1 for e in f.values()) else (-1) ** len(f)


# mu(i) for every i < n (mu[0] = 0): each prime p flips the sign of its multiples and zeroes those of p^2,
# O(n log log n)
def mobius_sieve(n: int) -> list[int]:
    mu = [1] * n
    mu[:1] = [0] * min(n, 1)
    for p in primes_below(n):
        mu[p::p] = [-x for x in mu[p::p]]
        mu[p * p::p * p] = [0] * len(range(p * p, n, p * p))
    return mu


# sorted divisors of n >= 1, built prime by prime from factorize, O(number of divisors * log)
def divisors(n: int) -> list[int]:
    divs = [1]
    for p, e in factorize(n).items():
        divs = [d * p ** i for d in divs for i in range(e + 1)]
    return sorted(divs)


# sum of d^k over the divisors d of n >= 1 (k = 0: number of divisors, k = 1: sum of divisors); uses factorize
def sigma(n: int, k: int = 1) -> int:
    if k == 0:
        return prod(e + 1 for e in factorize(n).values())
    return prod((p ** (k * (e + 1)) - 1) // (p ** k - 1) for p, e in factorize(n).items())


# sum of d^k over the divisors d of every i < n (s[0] = 0), O(n log n)
def divisor_sieve(n: int, k: int = 1) -> list[int]:
    s = [0] * n
    for d in range(1, n):
        dk = d ** k
        s[d::d] = [x + dk for x in s[d::d]]
    return s


# (g, x, y) with a x + b y = g = gcd(a, b), O(log)
def ext_gcd(a: int, b: int) -> tuple[int, int, int]:
    x0, y0, x1, y1 = 1, 0, 0, 1
    while b:
        q = a // b
        a, b = b, a - q * b
        x0, x1 = x1, x0 - q * x1
        y0, y1 = y1, y0 - q * y1
    return a, x0, y0


# inverse of a mod m in [0, m), None if gcd(a, m) != 1, O(log m)
def mod_inv(a: int, m: int) -> int | None:
    g, x, _ = ext_gcd(a % m, m)
    return x % m if g == 1 else None


# x with x = r[i] (mod m[i]) for every i, the moduli need not be coprime: (x, M) with 0 <= x < M = lcm(m),
# meaning every solution is x mod M, or None if the congruences contradict each other, O(k log)
def crt(r: list[int], m: list[int]) -> tuple[int, int] | None:
    x, M = 0, 1
    for ri, mi in zip(r, m):
        g, p, _ = ext_gcd(M, mi)  # p M = g (mod mi)
        if (ri - x) % g:
            return None
        x += (ri - x) // g * p % (mi // g) * M
        M = M // g * mi
        x %= M
    return x, M


# Carmichael function lambda(n): lambda(p^k) = phi(p^k), except lambda(2^k) = 2^(k - 2) for k >= 3, and the lcm over
# the prime powers of n; uses factorize
def carmichael(n: int) -> int:
    res = 1
    for p, e in factorize(n).items():
        res = lcm(res, 2 ** (e - 2) if p == 2 and e >= 3 else p ** (e - 1) * (p - 1))
    return res


# multiplicative order of a mod n: the smallest k > 0 with a^k = 1 (mod n), None if gcd(a, n) != 1; k divides
# lambda(n), so strip each prime factor of lambda(n) while a^(k / q) stays 1; uses carmichael, factorize
def mult_order(a: int, n: int) -> int | None:
    if gcd(a, n) != 1:
        return None
    k = carmichael(n)
    for q in factorize(k):
        while k % q == 0 and pow(a, k // q, n) == 1 % n:
            k //= q
    return k



# sum of floor((a i + b) / m) for i in [0, n), m > 0, any integers a and b: take the whole parts of a / m and b / m
# out, then swap the roles of a and m (the lattice points under a line, counted along the other axis), O(log m)
def floor_sum(n: int, m: int, a: int, b: int) -> int:
    ans = 0
    while True:
        q, a = divmod(a, m)
        ans += n * (n - 1) // 2 * q
        q, b = divmod(b, m)
        ans += n * q
        y = a * n + b
        if y < m:
            return ans
        n, b = divmod(y, m)
        m, a = a, m


# a square root of a mod the prime p (Tonelli-Shanks), the smaller of the two, None if a is not a square mod p;
# any size of p, O(log^2 p) multiplications
def mod_sqrt(a: int, p: int) -> int | None:
    a %= p
    if a == 0 or p == 2:
        return a
    if pow(a, (p - 1) // 2, p) != 1:
        return None
    q, s = p - 1, 0
    while q % 2 == 0:
        q, s = q // 2, s + 1
    z = 2
    while pow(z, (p - 1) // 2, p) != p - 1:
        z += 1
    c, t, x = pow(z, q, p), pow(a, q, p), pow(a, (q + 1) // 2, p)
    while t != 1:
        i, u = 0, t
        while u != 1:
            u, i = u * u % p, i + 1
        b = pow(c, 1 << (s - i - 1), p)
        s, c = i, b * b % p
        t, x = t * c % p, x * b % p
    return min(x, p - x)


# smallest x >= 0 with a^x = b (mod m), m >= 1 not necessarily prime, None if there is none: common factors of a and
# m are divided out first (each costs one step of x), then baby-step giant-step on b a^q = k a^(n p), O(sqrt(m))
def discrete_log(a: int, b: int, m: int) -> int | None:
    a, b, k, add = a % m, b % m, 1 % m, 0
    while (g := gcd(a, m)) > 1:
        if b == k:
            return add
        if b % g:
            return None
        b, m, add = b // g, m // g, add + 1
        k = k * a // g % m
    n = isqrt(m) + 1
    an, vals, cur = pow(a, n, m), {}, b
    for q in range(n + 1):  # baby steps: b a^q -> q (the largest q wins, so x = n p - q is the smallest)
        vals[cur] = q
        cur = cur * a % m
    cur = k
    for p in range(1, n + 1):  # giant steps: k a^(n p)
        cur = cur * an % m
        if cur in vals:
            return n * p - vals[cur] + add
    return None


# smallest primitive root mod the prime p: g with g^((p - 1) / q) != 1 for every prime q | p - 1; uses factorize
def primitive_root(p: int) -> int:
    if p == 2:
        return 1
    qs = list(factorize(p - 1))
    g = 2
    while any(pow(g, (p - 1) // q, p) == 1 for q in qs):
        g += 1
    return g


# Jacobi symbol (a / n) for odd n >= 1; for a prime n it is the Legendre symbol: 1 if a is a nonzero square mod n,
# -1 if not, 0 if n | a; by quadratic reciprocity, O(log)
def jacobi(a: int, n: int) -> int:
    a, s = a % n, 1
    while a:
        while a % 2 == 0:
            a //= 2
            if n % 8 in (3, 5):
                s = -s
        a, n = n, a
        if a % 4 == 3 and n % 4 == 3:
            s = -s
        a %= n
    return s if n == 1 else 0


# all (x, y) with x, y >= 0 and x^2 + d y^2 = m, sorted, for d >= 1 and m >= 1: for each g with g^2 | m, the primitive
# solutions (gcd(x, y) = 1) of m' = m / g^2 come from the square roots r <= m' / 2 of -d mod m', at most one each
# (Cornacchia: Euclid on m' and r until the remainder x is below sqrt(m'), then y^2 = (m' - x^2) / d); the roots
# come from each prime power of m' (mod_sqrt then Newton, or Hensel lifting from brute force mod p when p | 2d)
# joined by crt; uses factorize, mod_sqrt, crt
def cornacchia(d: int, m: int) -> list[tuple[int, int]]:
    def roots_pk(p, e):  # roots of x^2 + d mod p^e
        pe = p ** e
        if p != 2 and d % p:
            x = mod_sqrt(-d, p)
            if x is None:
                return []
            for _ in range(e.bit_length() + 1):  # Newton: the precision doubles each step
                x = (x - (x * x + d) * pow(2 * x, -1, pe)) % pe
            return sorted({x, -x % pe})
        rs, pj = [x for x in range(p) if (x * x + d) % p == 0], p
        for _ in range(e - 1):
            nxt = []
            for r in rs:
                v = (r * r + d) % (pj * p) // pj
                if 2 * r % p:
                    nxt.append(r + (-v * pow(2 * r, -1, p) % p) * pj)
                elif v == 0:
                    nxt.extend(r + t * pj for t in range(p))
            rs, pj = nxt, pj * p
        return rs

    res = set()

    def solve(g, f):
        mm = prod(p ** e for p, e in f)
        if mm == 1:
            res.add((g, 0))
            if d == 1:
                res.add((0, g))
            return
        roots = [(0, 1)]
        for p, e in f:
            if e:
                rs = roots_pk(p, e)
                roots = [(crt([r0, x], [m0, p ** e])[0], m0 * p ** e) for r0, m0 in roots for x in rs]
        for r, _ in roots:
            if r > mm // 2:
                continue
            a, b = mm, r
            while b * b >= mm:
                a, b = b, a % b
            rest = mm - b * b
            if rest % d == 0:
                y = isqrt(rest // d)
                if y * y == rest // d and gcd(b, y) == 1:
                    res.add((g * b, g * y))
                    if d == 1:  # Cornacchia gives x > y; for d = 1 the swap solves too
                        res.add((g * y, g * b))

    items = sorted(factorize(m).items())

    def dfs(i, g, f):  # choose g with g^2 | m
        if i == len(items):
            return solve(g, f)
        p, e = items[i]
        for k in range(e // 2 + 1):
            dfs(i + 1, g * p ** k, f + [(p, e - 2 * k)])

    dfs(0, 1, [])
    return sorted(res)


# number of (x, y) in Z^2 with x^2 + x y + y^2 = n, n >= 1: 6 times the product of (e + 1) over the primes
# p = 1 (mod 3) with exponent e, or 0 if some p = 2 (mod 3) has an odd exponent; uses factorize
def r_eisenstein(n: int) -> int:
    res = 6
    for p, e in factorize(n).items():
        if p % 3 == 1:
            res *= e + 1
        elif p % 3 == 2 and e % 2:
            return 0
    return res


# exponent of the prime p in n! (Legendre's formula): the sum of floor(n / p^i) for i >= 1, O(log_p n)
def factorial_valuation(n: int, p: int) -> int:
    e = 0
    while n:
        n //= p
        e += n
    return e


mod_mult_inv = mod_inv

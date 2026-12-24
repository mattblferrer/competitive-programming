"""Looks for a pattern in the first terms of a sequence, e.g. the answers of a brute force for n = 1, 2, 3, ...

usage: python find_pattern.py TERM [TERM ...] [--start N] [--mod P]    (without terms, it reads them from stdin)
e.g.   python find_pattern.py 1 2 5 14 42 132 429 1430    (more examples in tools/README.md)

--start is the n of the first term (default 1). --mod says that the terms are only known mod the prime P.

It tries constant and periodic sequences, a * f(n) + b for many known f (popcount, divisors, primes, sqrt, ...), n XOR
something, polynomials (also a different one for each n mod m), linear recurrences and recurrences whose coefficients
are polynomials in n (factorials, Catalan numbers, ...). With only two different values (win / lose), it also looks at
the positions of the rarer one. "k to spare" is how many terms agreed beyond the ones needed to find the rule: a small k
can be a coincidence, so check the predicted next terms. Give 15 terms or more if you can.
"""

import argparse
import sys
from fractions import Fraction
from math import comb, gcd, isqrt, lcm
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "py_templates"))
from number_theory import sigma, totient  # noqa: E402
from primes import factorize, is_prime  # noqa: E402
from recurrences import berlekamp_massey  # noqa: E402

SPARE = 2  # terms that must agree beyond the ones needed to find a rule
NEXT = 3  # predicted terms to print


def xor_up_to(n):
    return [n, 1, n + 1, 0][n % 4]


# name -> (function, smallest n it is defined for)
KNOWN = {
    "popcount(n)": (int.bit_count, 0),
    "popcount(n) mod 2": (lambda n: n.bit_count() % 2, 0),
    "number of binary digits of n": (int.bit_length, 0),
    "lowest set bit of n": (lambda n: n & -n, 1),
    "highest power of 2 <= n": (lambda n: 1 << (n.bit_length() - 1), 1),
    "exponent of 2 in n": (lambda n: (n & -n).bit_length() - 1, 1),
    "odd part of n": (lambda n: n // (n & -n), 1),
    "n XOR (n >> 1)": (lambda n: n ^ n >> 1, 0),
    "0 XOR 1 XOR ... XOR n": (xor_up_to, 0),
    "floor(sqrt(n))": (isqrt, 0),
    "ceil(sqrt(n))": (lambda n: isqrt(n - 1) + 1, 1),
    "n is a square": (lambda n: int(isqrt(n) ** 2 == n), 0),
    "n is a power of 2": (lambda n: int(n & (n - 1) == 0), 1),
    "n is prime": (lambda n: int(is_prime(n)), 0),
    "number of divisors of n": (lambda n: sigma(n, 0), 1),
    "sum of divisors of n": (sigma, 1),
    "phi(n)": (totient, 1),
    "number of distinct primes of n": (lambda n: len(factorize(n)), 1),
    "number of primes of n with multiplicity": (lambda n: sum(factorize(n).values()), 1),
    "smallest prime factor of n": (lambda n: min(factorize(n)), 2),
    "largest prime factor of n": (lambda n: max(factorize(n)), 2),
    "largest proper divisor of n": (lambda n: n // min(factorize(n)), 2),
    "digit sum of n": (lambda n: sum(map(int, str(n))), 0),
    "n with its digits reversed": (lambda n: int(str(n)[::-1]), 0),
    "C(n, floor(n / 2))": (lambda n: comb(n, n // 2), 0),
}


def signed(c, text):
    """The term c * text of a sum, with its sign in front."""
    sign, c = ("- " if c < 0 else "+ "), abs(c)
    if not text:
        return f"{sign}{c}"
    return sign + (text if c == 1 else f"{c} {text}" if c.denominator == 1 else f"({c}) {text}")


def join(terms):
    s = " ".join(terms) or "0"
    return s[2:] if s.startswith("+ ") else "-" + s[2:] if s.startswith("- ") else s


def poly_text(c):  # c[i] is the coefficient of n^i
    power = ["", "n"] + [f"n^{i}" for i in range(2, len(c))]
    d = lcm(*(Fraction(x).denominator for x in c))
    s = join([signed(x * d, power[i]) for i, x in reversed(list(enumerate(c))) if x])
    return s if d == 1 else f"({s}) / {d}" if " " in s else f"{s} / {d}"


def factor(c):  # the polynomial c as a coefficient in front of something
    s = poly_text(c)
    return "" if s == "1" else f"({s}) " if " " in s or s[0] == "-" else f"{s} "


def poly_eval(c, n):
    return sum(x * n ** i for i, x in enumerate(c))


def interpolate(xs, ys, spare=SPARE):
    """The lowest degree polynomial through all the points, or None if fewer than spare of them confirm it."""
    diff, coef, basis = [Fraction(y) for y in ys], [Fraction(0)] * len(xs), [Fraction(1)]
    degree = -1
    for k in range(len(xs)):  # Newton's divided differences; diff[i] is over xs[i..i + k]
        if diff[0]:
            degree = k
            if len(xs) - k - 1 < spare:
                return None
        for i, b in enumerate(basis):
            coef[i] += diff[0] * b
        basis = [(basis[i - 1] if i else 0) - xs[k] * (basis[i] if i < len(basis) else 0) for i in range(len(basis) + 1)]
        diff = [(diff[i + 1] - diff[i]) / (xs[i + k + 1] - xs[i]) for i in range(len(diff) - 1)]
    return coef[:max(degree, 0) + 1]


def null_vector(rows, k, p):
    """A nonzero v of length k with row . v = 0 for every row (mod p, or exactly if p is None), or None."""
    rows, pivots = [r[:] for r in rows], []
    for col in range(k):
        r = len(pivots)
        i = next((i for i in range(r, len(rows)) if rows[i][col]), None)
        if i is None:  # a free column: solve for the pivots with this one set to 1
            v = [0] * k
            v[col] = 1
            for row, c in zip(rows, pivots):
                v[c] = -row[col] % p if p else -row[col]
            return v
        rows[r], rows[i] = rows[i], rows[r]
        inv = pow(rows[r][col], -1, p) if p else 1 / Fraction(rows[r][col])
        rows[r] = [x * inv % p if p else x * inv for x in rows[r]]
        for i in range(len(rows)):
            if i != r and rows[i][col]:
                f = rows[i][col]
                rows[i] = [(x - f * y) % p if p else x - f * y for x, y in zip(rows[i], rows[r])]
        pivots.append(col)
    return None


# Every finder takes (terms, n of the first term, p) and yields (rule, terms to spare, next terms or None).

def find_periodic(s, start, p):
    n = len(s)
    options = [(pre + per, pre, per) for per in range(1, n // 2 + 1) for pre in range(n - 2 * per + 1)
               if all(s[i] == s[i + per] for i in range(pre, n - per))]
    if options:
        _, pre, per = min(options)
        if n - pre - per < pre + SPARE:  # the terms before the period fit nothing, so they count against the rule
            return
        block = s[pre:pre + per]
        after = f" from n = {start + pre} on" if pre else ""
        text = f"always {block[0]}" if per == 1 else f"repeats every {per}: {', '.join(map(str, block))}"
        yield text + after, n - pre - per, [block[(n - pre + i) % per] for i in range(NEXT)]


def find_known(s, start, p):
    for name, (f, lo) in KNOWN.items():
        skip = max(0, lo - start)
        t = s[skip:]
        if start < 0 or len(t) < 2 + SPARE:
            continue
        v = [f(start + skip + i) for i in range(len(t) + NEXT)]
        j = next((j for j in range(len(t)) if v[j] != v[0]), None)
        if j is None or p and (v[j] - v[0]) % p == 0:
            continue
        if p:
            a = (t[j] - t[0]) * pow(v[j] - v[0], -1, p) % p
        else:
            a = Fraction(t[j] - t[0], v[j] - v[0])
        b = t[0] - a * v[0]
        fit = [(a * x + b) % p if p else a * x + b for x in v]
        # a function that is the same almost everywhere (like "n is a square" for few n) proves little
        spare = min(len(t) - 2, 2 * (len(t) - max(map(v[:len(t)].count, v[:len(t)]))) - 1)
        if a and fit[:len(t)] == t and spare >= SPARE:
            b = b % p if p else b
            text = name if a == 1 and b == 0 else join([signed(a, f"[{name}]")] + ([signed(b, "")] if b else []))
            yield text + (f" from n = {start + skip} on" if skip else ""), spare, fit[len(t):]


def find_xor(s, start, p):
    if p or start < 0 or min(s) < 0:
        return
    for rule, spare, after in find_periodic([x ^ (start + i) for i, x in enumerate(s)], start, p):
        text = f"n XOR c, where c {rule}" if "repeats" in rule else rule.replace("always", "n XOR")
        yield text, spare, [x ^ (start + len(s) + i) for i, x in enumerate(after)]


def find_polynomial(s, start, p):
    if p:
        return  # reported as a recurrence instead
    n = len(s)
    for m in range(1, n // (SPARE + 1) + 1):
        polys = [interpolate(range(start + r, start + n, m), s[r::m]) for r in range(m)]
        if None in polys:
            continue
        after = [poly_eval(polys[i % m], start + i) for i in range(n, n + NEXT)]
        spare = min(len(s[r::m]) - len(c) for r, c in enumerate(polys))
        if m == 1:
            yield poly_text(polys[0]), spare, after
        else:
            order = sorted(range(m), key=lambda r: (start + r) % m)
            yield "; ".join(f"{poly_text(polys[r])} if n mod {m} = {(start + r) % m}" for r in order), spare, after
        return


def find_linear(s, start, p):
    c = berlekamp_massey(s, p)
    spare = len(s) - 2 * len(c)
    if not c or spare < SPARE:
        return
    t = s[:]
    for _ in range(NEXT):
        x = sum(a * b for a, b in zip(c, reversed(t)))
        t.append(x % p if p else x)
    if p:
        c = [x - p if x > p // 2 else x for x in c]  # -1 reads better than p - 1
    terms = [signed(x, f"s[n-{i}]") for i, x in enumerate(c, 1) if x]
    yield "s[n] = " + join(terms), spare, t[len(s):]


def find_holonomic(s, start, p):
    n = len(s)
    options = [(r, d) for r in range(1, 5) for d in range(1, 5)]
    for r, d in sorted(options, key=lambda o: ((o[0] + 1) * (o[1] + 1), o)):
        k = (r + 1) * (d + 1)  # sum over i <= r of (polynomial of degree d in n) * s[n - i] = 0
        rows = [[m ** e * s[m - start - i] for i in range(r + 1) for e in range(d + 1)]
                for m in range(start + r, start + n)]
        rows = [row for row in rows if any(row)]  # where s is 0, any rule fits
        spare = len(rows) - (k - 1)
        if spare < SPARE:
            continue
        v = null_vector([[x % p for x in row] for row in rows] if p else rows, k, p)
        if v is None or not any(v[:d + 1]) or not any(v[d + 1:]):
            continue
        if any(poly_eval(v[:d + 1], m) % (p or 10 ** 30) == 0 for m in range(start + r, start + n)):
            continue  # says nothing about s[m] there
        if p:  # scale it to small coefficients
            v = min(([(x * f + p // 2) % p - p // 2 for x in v] for f in range(1, min(p, 1000))),
                    key=lambda v: max(map(abs, v)))
        else:
            m = lcm(*(Fraction(x).denominator for x in v))
            v = [int(x * m) for x in v]
            g = gcd(*v)
            v = [x // g for x in v]
        polys = [v[i * (d + 1):(i + 1) * (d + 1)] for i in range(r + 1)]
        lead = next(x for x in reversed(polys[0]) if x)
        if lead < 0:
            polys = [[-x for x in c] for c in polys]
        t, after = s[:], []
        for m in range(start + n, start + n + NEXT):
            a = poly_eval(polys[0], m)
            b = -sum(poly_eval(c, m) * t[-i] for i, c in enumerate(polys[1:], 1))
            if (a % p if p else a) == 0:
                break
            t.append(b * pow(a, -1, p) % p if p else Fraction(b, a) if b % a else b // a)
            after.append(t[-1])
        right = [f"{factor([-x for x in c])}s[n-{i}]" for i, c in enumerate(polys[1:], 1) if any(c)]
        yield f"{factor(polys[0])}s[n] = " + " + ".join(right), spare, after
        return


def find_all(s, start, p):
    """(rule, spare, next terms) of everything that fits, without the general rules that a simpler one implies."""
    found = [rule for find in (find_periodic, find_known, find_xor) for rule in find(s, start, p)]
    for find in find_polynomial, find_linear, find_holonomic:
        found = found or list(find(s, start, p))
    return found


def show(found):
    for rule, spare, after in found:
        print(f"  {rule}")
        print(f"      {spare} to spare" + (f", next: {', '.join(map(str, after))}" if after else ""))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("terms", nargs="*", metavar="TERM")
    ap.add_argument("--start", type=int, default=1)
    ap.add_argument("--mod", type=int)
    args = ap.parse_args()
    if not args.terms and sys.stdin.isatty():
        print("terms, on one line:")
        args.terms = input().split()
    words = " ".join(args.terms or [sys.stdin.read()]).replace(",", " ").split()
    try:
        s = [int(x) for x in words]
    except ValueError:
        sys.exit("error: the terms must be integers")
    start, p = args.start, args.mod
    if p is not None:
        if not is_prime(p):
            sys.exit("error: --mod must be a prime")
        s = [x % p for x in s]
    if len(s) < 4:
        sys.exit("error: give at least 4 terms")

    print(f"s[{start}..{start + len(s) - 1}] = {', '.join(map(str, s))}")
    found = find_all(s, start, p)
    show(found)
    if not found:
        print("  no rule found")
        diff = [b - a for a, b in zip(s, s[1:])]
        parts = [("s[n] - s[n-1]", find_all([x % p for x in diff] if p else diff, start + 1, p))]
        if not p:
            parts += [(f"s[n] mod {m}", [f for f in find_periodic([x % m for x in s], start, None) if f[1] >= 4])
                      for m in (2, 3, 4)]
        for name, sub in parts:
            if sub:
                print(f"{name}:")
                show(sub)
    values = sorted(set(s), key=s.count)
    if not found and len(values) == 2 and s.count(values[0]) >= 4:
        pos = [start + i for i, x in enumerate(s) if x == values[0]]
        print(f"the values of n with s[n] = {values[0]}, as a sequence t[1..{len(pos)}] = {', '.join(map(str, pos))}")
        show([(rule.replace("s[", "t["), spare, after) for rule, spare, after in find_all(pos, 1, None)])
    if not p:
        print(f"look it up: https://oeis.org/search?q={','.join(map(str, s[:20]))}")


if __name__ == "__main__":
    main()

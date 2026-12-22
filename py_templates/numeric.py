# Contents
#   solve_exact       solves A x = b exactly over the rationals (Gauss-Jordan on Fractions), None if no solution
#   markov_solve      exact expected steps / costs / absorption probabilities of a Markov chain (Fractions)
#   adaptive_simpson  integral of a smooth f over [a, b] to absolute error ~eps (adaptive Simpson)
#   gauss_legendre    integral of f over [a, b] by n-point Gauss-Legendre on equal pieces
# for many-digit answers: math.fsum adds floats with no rounding build-up, fractions.Fraction keeps probabilities
# exact, and decimal.Decimal with getcontext().prec = 50 gives 50-digit sqrt / exp / ln

from fractions import Fraction
from math import cos, fabs, pi


# solves A x = b exactly (entries int or Fraction): x as a list of Fractions with free variables 0, or None if there
# is no solution; Gauss-Jordan elimination, O(n m min(n, m)) Fraction operations
def solve_exact(A, b) -> list[Fraction] | None:
    n, m = len(A), len(A[0]) if A else 0
    M = [[Fraction(x) for x in row] + [Fraction(bi)] for row, bi in zip(A, b)]
    where, row = [], 0
    for col in range(m):
        piv = next((i for i in range(row, n) if M[i][col] != 0), None)
        if piv is None:
            continue
        M[row], M[piv] = M[piv], M[row]
        inv = 1 / M[row][col]
        M[row] = [x * inv for x in M[row]]
        for i in range(n):
            if i != row and M[i][col] != 0:
                f = M[i][col]
                M[i] = [x - f * y for x, y in zip(M[i], M[row])]
        where.append(col)
        row += 1
        if row == n:
            break
    if any(M[i][m] != 0 for i in range(row, n)):
        return None
    x = [Fraction(0)] * m
    for i, col in enumerate(where):
        x[col] = M[i][m]
    return x


# exact expected values on a random process with n states, even if it has cycles; P[i][j] = probability of i -> j (ints
# or Fractions). Finds x with x[i] = fixed[i] for the states in the dict fixed, and x[i] = c[i] + sum over j of
# P[i][j] x[j] elsewhere; uses solve_exact
#   expected number of steps until it stops:   c = all 1, fixed = 0 at the stopping states
#   expected total cost:                       c[i] = cost of a step from i, fixed = 0 at the stopping states
#   probability of stopping at a target state: c = all 0, fixed = 1 at the target and 0 at the other stopping states
def markov_solve(P, c, fixed: dict) -> list[Fraction] | None:
    n = len(P)
    A = [[Fraction(int(i == j)) - (0 if i in fixed else Fraction(P[i][j])) for j in range(n)] for i in range(n)]
    b = [Fraction(fixed[i]) if i in fixed else Fraction(c[i]) for i in range(n)]
    return solve_exact(A, b)


# integral of f over [a, b] to absolute error about eps, by adaptive Simpson: an interval is split in half until
# Simpson's rule on the halves agrees with the whole to 15 eps (Richardson correction added); smooth f only
# (put the breakpoints of a piecewise f at interval ends), depth capped at 50
def adaptive_simpson(f, a: float, b: float, eps: float = 1e-12) -> float:
    def rec(l, r, fl, fm, fr, whole, e, depth):
        m = (l + r) / 2
        flm, frm = f((l + m) / 2), f((m + r) / 2)
        left, right = (m - l) / 6 * (fl + 4 * flm + fm), (r - m) / 6 * (fm + 4 * frm + fr)
        d = left + right - whole
        if depth <= 0 or fabs(d) <= 15 * e:
            return left + right + d / 15
        return rec(l, m, fl, flm, fm, left, e / 2, depth - 1) + rec(m, r, fm, frm, fr, right, e / 2, depth - 1)

    fa, fb, fm = f(a), f(b), f((a + b) / 2)
    return rec(a, b, fa, fm, fb, (b - a) / 6 * (fa + 4 * fm + fb), eps, 50)


# integral of f over [a, b] by n-point Gauss-Legendre quadrature on each of pieces equal subintervals: exact for
# polynomials of degree < 2n, and for smooth f the error falls very fast with n; the nodes are the roots of the
# Legendre polynomial P_n by Newton's method from cos(pi (i + 3/4) / (n + 1/2)), O(n^2 + n pieces)
def gauss_legendre(f, a: float, b: float, n: int = 20, pieces: int = 1) -> float:
    nodes = []
    for i in range(n):
        z = cos(pi * (i + 0.75) / (n + 0.5))
        for _ in range(100):
            p0, p1 = 1.0, z  # Bonnet's recursion up to P_n
            for k in range(2, n + 1):
                p0, p1 = p1, ((2 * k - 1) * z * p1 - (k - 1) * p0) / k
            if n == 1:
                p0 = 1.0
            dp = n * (z * p1 - p0) / (z * z - 1)
            dz = p1 / dp
            z -= dz
            if abs(dz) < 1e-16:
                break
        nodes.append((z, 2 / ((1 - z * z) * dp * dp)))
    h, s = (b - a) / pieces, 0.0
    for k in range(pieces):
        mid = a + k * h + h / 2
        s += sum(w * f(mid + h / 2 * x) for x, w in nodes)
    return s * h / 2

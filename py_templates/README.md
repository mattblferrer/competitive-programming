# Python Templates

Modules for Project Euler, taken from the `# Contents` block at the top of each file. They import each other by
module name (`number_theory.py` uses `primes.py`), so this folder must be on `sys.path`: run
`python py_templates/install_pth.py` once to write a `py_templates.pth` into the user site-packages, after which
any script can `from primes import is_prime`. Delete that file to undo it.

- [`primes.py`](primes.py), [`number_theory.py`](number_theory.py), [`figurate.py`](figurate.py), [`digits.py`](digits.py), [`fractions_cf.py`](fractions_cf.py), [`recurrences.py`](recurrences.py), [`summatory.py`](summatory.py), [`sieves.py`](sieves.py), [`combinatorics.py`](combinatorics.py), [`numeric.py`](numeric.py), [`new_file.py`](new_file.py)

## [`primes.py`](primes.py)

Primes, primality and factorization.

| Name | Description |
| --- | --- |
| `soe` | Sieve of Eratosthenes: s[i] is truthy iff i is prime, for 0 <= i < n, O(n log log n) |
| `primes_below` | list of the primes < n, O(n log log n) |
| `spf_sieve` | smallest prime factor of every i < n (spf[0] = spf[1] = 0), O(n log log n) |
| `is_prime` | deterministic Miller-Rabin for n < 3.3e24, a strong probable-prime test above that |
| `factorize` | {prime: exponent} of n >= 1 (trial division, then Pollard's rho) |
| `prime_factors` | distinct prime factors of n >= 1, increasing |
| `next_prime` | smallest prime > n |
| `prev_prime` | largest prime < n, None if n <= 2 |

`isprime` and `prime_factorize` are aliases of `is_prime` and `factorize`, so old Project Euler code can import them unchanged.

## [`number_theory.py`](number_theory.py)

Arithmetic functions, CRT and orders.

| Name | Description |
| --- | --- |
| `totient` | Euler's totient phi(n); uses factorize |
| `totient_sieve` | phi(i) for every i < n, O(n log log n) |
| `mobius` | Mobius function mu(n); uses factorize |
| `mobius_sieve` | mu(i) for every i < n, O(n log log n) |
| `divisors` | sorted divisors of n >= 1; uses factorize |
| `sigma` | sum of d^k over the divisors d of n (k = 0 counts them); uses factorize |
| `divisor_sieve` | sum of d^k over the divisors of every i < n, O(n log n) |
| `ext_gcd` | (g, x, y) with a x + b y = g = gcd(a, b), O(log) |
| `mod_inv` | inverse of a mod m, None if gcd(a, m) != 1, O(log m) |
| `crt` | x with x = r[i] (mod m[i]) for all i, moduli need not be coprime: (x, lcm) or None |
| `carmichael` | Carmichael function lambda(n), the largest multiplicative order mod n; uses factorize |
| `mult_order` | multiplicative order of a mod n, None if gcd(a, n) != 1; uses carmichael, factorize |
| `floor_sum` | sum of floor((a i + b) / m) for i in [0, n), any integers a, b, O(log m) |
| `mod_sqrt` | a square root of a mod an odd prime p (Tonelli-Shanks), the smaller one, None if none |
| `discrete_log` | smallest x >= 0 with a^x = b (mod m), None if none; baby-step giant-step, O(sqrt(m)) |
| `primitive_root` | smallest primitive root mod a prime p; uses factorize |
| `jacobi` | Jacobi symbol (a / n) for odd n (Legendre symbol for prime n), O(log) |
| `cornacchia` | all (x, y) >= 0 with x^2 + d y^2 = m (Cornacchia over every root of -d); uses factorize, crt |
| `r_eisenstein` | number of (x, y) in Z^2 with x^2 + xy + y^2 = n; uses factorize |
| `factorial_valuation` | exponent of the prime p in n! (Legendre's formula), O(log n) |

`mod_mult_inv(num, x)` is an alias of `mod_inv`, so old Project Euler code can import it unchanged.

## [`figurate.py`](figurate.py)

Polygonal numbers and Pythagorean triples.

| Name | Description |
| --- | --- |
| `polygonal` | n-th s-gonal number ((s - 2) n^2 - (s - 4) n) / 2: s = 3 triangular, 5 pentagonal, 6 hexagonal |
| `polygonal_index` | n with polygonal(s, n) = x, None if x is not s-gonal (exact integer arithmetic) |
| `triangular` | n-th triangular number n (n + 1) / 2 |
| `pentagonal` | n-th pentagonal number n (3n - 1) / 2 |
| `hexagonal` | n-th hexagonal number n (2n - 1) |
| `is_square` | whether x is a perfect square |
| `is_triangular` | whether x is triangular (x >= 1) |
| `is_pentagonal` | whether x is pentagonal (x >= 1) |
| `is_hexagonal` | whether x is hexagonal (x >= 1) |
| `pythagorean_triples` | every (or every primitive) triple a < b < c with c <= limit, or a + b + c <= limit |

## [`digits.py`](digits.py)

Digits, bases, palindromes, pandigitals, digit DP.

| Name | Description |
| --- | --- |
| `digits` | digits of n >= 0 in base b, most significant first ([0] for 0) |
| `from_digits` | the number with these digits in base b, most significant first |
| `digit_sum` | sum of the digits of n >= 0 in base b |
| `reverse_digits` | n with its base-b digits reversed (trailing zeros of n are dropped) |
| `to_base` | n as a string in base 2..36 (digits 0-9 then a-z), with a minus sign if n < 0 |
| `is_palindrome` | whether the base-b digits of n >= 0 read the same both ways |
| `is_pandigital` | whether n uses each digit lo..hi exactly once and no others (1..9 by default) |
| `digit_dp` | sum of acc(state) over every x in [0, n], state = x's digits fed through step (memoized) |

## [`fractions_cf.py`](fractions_cf.py)

Continued fractions and Pell equations.

| Name | Description |
| --- | --- |
| `cf` | continued fraction terms of a rational number (Fraction or int) |
| `from_cf` | the Fraction [a0; a1, a2, ...] equals |
| `convergents` | the convergents of a list of terms, as Fractions |
| `sqrt_cf` | continued fraction of sqrt(D): (a0, period), period empty if D is a perfect square |
| `sqrt_convergents` | the convergents of sqrt(D), as an endless stream of Fractions |
| `pell` | fundamental solution of x^2 - D y^2 = 1, or of = -1 if sign = -1 (None if it has none) |
| `pell_solutions` | every positive solution of x^2 - D y^2 = 1 (or -1), increasing, as an endless stream |
| `pell_general` | every solution of x^2 - D y^2 = N with 0 <= x <= limit, sorted (Lagrange-Matthews-Mollin) |

## [`recurrences.py`](recurrences.py)

Fibonacci and Lucas sequences, matrix powers, linear recurrences (Berlekamp-Massey, k-th term).

| Name | Description |
| --- | --- |
| `fib` | (F(n), F(n + 1)) by fast doubling, exact or mod m, O(log n) |
| `lucas_uv` | Lucas sequences (U(n), V(n)) for X(k) = P X(k - 1) - Q X(k - 2), exact or mod m, O(log n) |
| `pisano` | Pisano period: the period of the Fibonacci numbers mod m; uses factorize |
| `zeckendorf` | Zeckendorf representation: nonconsecutive Fibonacci numbers summing to n, O(log n) |
| `mat_mul` | product of two matrices (lists of rows), exact or mod m |
| `mat_pow` | A^e for a square matrix, exact or mod m, O(k^3 log e) |
| `berlekamp_massey` | shortest linear recurrence of s, mod a prime p or exactly over the rationals, O(n^2) |
| `kth_term` | k-th term (0-indexed) of a linear recurrence, exact or mod any m, O(L^2 log k) |

## [`summatory.py`](summatory.py)

Sums over floor(n / i) values: Lucy's prime sums, Du's sieve, the divisor summatory function, segmented factorization. Needs numpy; Python is fine up to n ~ 1e10-1e11, use the C++ versions beyond that.

| Name | Description |
| --- | --- |
| `floor_blocks` | (q, l, r) for each block [l, r] of i with floor(n / i) = q, O(sqrt(n)) |
| `FloorTable` | values of a function at every v = n // i, read with t(v) |
| `prime_sums` | sum of p^k over the primes p <= v for every v = n // i (Lucy, numpy), exact or mod |
| `prime_count` | number of primes <= n (Lucy, numpy), n up to ~1e11 in seconds |
| `prime_residue_sums` | count or sum of the primes p <= v with p = a (mod m), every a and v = n // i (Lucy) |
| `du_sieve` | prefix sums of f at every n // i from easy prefix sums of g and f * g (Du's sieve) |
| `mertens` | Mertens function M(x) at every x = n // i, as a du_sieve; uses np_mobius |
| `totient_sum` | sum of phi(i) for i <= x at every x = n // i, as a du_sieve; uses np_totient |
| `divisor_summatory` | sum of floor(n / i) for i in [1, n] (= sum of d(k), k <= n), O(n^(1/3) log n) |
| `segmented_factorize` | {prime: exponent} of every x in [L, R], R up to ~1e12, O((R - L) log log R) |

## [`sieves.py`](sieves.py)

numpy sieves (about 10x faster than the list versions in primes.py and number_theory.py).

| Name | Description |
| --- | --- |
| `np_soe` | Sieve of Eratosthenes as a numpy bool array: s[i] is True iff i is prime, for 0 <= i < n |
| `np_primes` | the primes < n as a numpy int64 array |
| `np_spf` | smallest prime factor of every i < n (spf[0] = spf[1] = 0) |
| `np_totient` | phi(i) for every i < n |
| `np_mobius` | mu(i) for every i < n (mu[0] = 0) |
| `np_sigma` | sum of d^k over the divisors d of every i < n (k = 0 counts them; s[0] = 0) |

## [`combinatorics.py`](combinatorics.py)

Binomials mod p, partitions, Burnside / Polya counting, last nonzero digits of n!.

| Name | Description |
| --- | --- |
| `Comb` | factorial tables mod a prime: C(n, k), P(n, k), n!, 1 / n! in O(1) after O(n) |
| `binom_small_k` | C(n, k) mod a prime p > k for huge n and small k, O(k) |
| `lucas_binom` | C(n, k) mod a prime p (Lucas), O(p log_p n) at worst |
| `multinomial` | exact multinomial coefficient (k[0] + k[1] + ...)! / (k[0]! k[1]! ...) |
| `partitions` | every partition of n (tuples, nonincreasing, optionally parts <= max_part), as a generator |
| `partition_numbers` | partition numbers p(0..n), exact or mod m (Euler's pentagonal theorem), O(n sqrt(n)) |
| `cycle_type_count` | number of permutations with the given cycle lengths (Polya's cycle index of S_n) |
| `necklaces` | strings of length n in k colors up to rotation (Burnside); exact or mod a prime |
| `bracelets` | strings of length n in k colors up to rotation and reflection (Burnside) |
| `perm_closure` | all elements of the permutation group generated by gens (BFS) |
| `cycle_lengths` | cycle type of a permutation, sorted decreasingly |
| `burnside` | colorings in k colors up to a permutation group G (Burnside) |
| `factorial_unit` | n! with every factor p removed, mod p^e, O(p^e + log n) |
| `last_nonzero_digits` | last k nonzero digits of n!, O(5^k + log n) |

## [`numeric.py`](numeric.py)

Exact linear algebra and Markov chains over Fractions, numerical integration. For many-digit answers: `math.fsum`, `fractions.Fraction`, and `decimal.Decimal` with `getcontext().prec = 50`.

| Name | Description |
| --- | --- |
| `solve_exact` | solves A x = b exactly over the rationals (Gauss-Jordan on Fractions), None if no solution |
| `markov_solve` | exact expected steps / costs / absorption probabilities of a Markov chain (Fractions) |
| `adaptive_simpson` | integral of a smooth f over [a, b] to absolute error ~eps (adaptive Simpson) |
| `gauss_legendre` | integral of f over [a, b] by n-point Gauss-Legendre on equal pieces |

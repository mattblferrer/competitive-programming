# Python Templates

Modules for Project Euler, taken from the `# Contents` block at the top of each file. They import each other by
module name (`number_theory.py` uses `primes.py`), so this folder must be on `sys.path`: run
`python py_templates/install_pth.py` once to write a `py_templates.pth` into the user site-packages, after which
any script can `from primes import is_prime`. Delete that file to undo it.

Below each table are small working examples, where `# ->` shows the result of that line. The names in the heading above an
example are the functions it uses.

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

All "below n" functions leave n itself out.

### `primes_below`, `soe`

All primes, and a table to look them up:

```python
primes_below(20)  # -> [2, 3, 5, 7, 11, 13, 17, 19]
table = soe(100)
[i for i in range(10) if table[i]]  # -> [2, 3, 5, 7]
```

### `is_prime`, `next_prime`, `prev_prime`

Single numbers, also very big ones:

```python
is_prime(10**18 + 9)  # -> True
next_prime(10)  # -> 11
prev_prime(10)  # -> 7
```

### `factorize`, `prime_factors`

One number:

```python
factorize(60)  # -> {2: 2, 3: 1, 5: 1}: 2^2 * 3 * 5
prime_factors(60)  # -> [2, 3, 5]
```

### `spf_sieve`

Factorize MANY small numbers quickly: divide by the smallest prime factor again and again:

```python
spf = spf_sieve(100)
x, found = 60, []
while x > 1: found.append(spf[x]); x //= spf[x]
found  # -> [2, 2, 3, 5]
```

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

One number: `totient`, `mobius`, `divisors`, `sigma`. Every number below n at once: the `..._sieve` functions.

### `totient`, `totient_sieve`

How many of 1..n share no factor with n:

```python
totient(12)  # -> 4: 1, 5, 7, 11
totient_sieve(7)  # -> [0, 1, 1, 2, 2, 4, 2]
```

### `mobius`, `mobius_sieve`

0 if a square > 1 divides n, else +1 / -1 for an even / odd number of primes:

```python
mobius(6)  # -> 1
mobius_sieve(7)  # -> [0, 1, -1, -1, 0, -1, 1]
```

### `divisors`, `sigma`, `divisor_sieve`

The divisors, and their number (k = 0) or sum (k = 1):

```python
divisors(12)  # -> [1, 2, 3, 4, 6, 12]
sigma(12, 0)  # -> 6
sigma(12)  # -> 28
divisor_sieve(7)  # -> [0, 1, 3, 4, 7, 6, 12]
```

### `mod_inv`, `ext_gcd`

1 / a mod m, and x, y with a x + b y = gcd(a, b):

```python
mod_inv(3, 10)  # -> 7
ext_gcd(6, 10)  # -> (2, 2, -1): 6 * 2 - 10 * 1 = 2
```

### `crt`

x = 2 (mod 3) and x = 3 (mod 5): remainders first, then moduli:

```python
crt([2, 3], [3, 5])  # -> (8, 15): x = 8 (mod 15), None if impossible
```

### `discrete_log`, `mod_sqrt`

x with a^x = b (mod m), and x with x^2 = a (mod p):

```python
discrete_log(2, 8, 11)  # -> 3
mod_sqrt(2, 7)  # -> 3
```

### `jacobi`

Is a a square mod the prime p? 1 yes, -1 no, 0 if p divides a:

```python
jacobi(2, 7)  # -> 1
```

### `mult_order`, `carmichael`, `primitive_root`

Smallest k with a^k = 1 (mod n), a k for all a, and a g with the largest k:

```python
mult_order(10, 7)  # -> 6: also the length of the repeating decimals of 1/7
carmichael(8)  # -> 2
primitive_root(7)  # -> 3
```

### `floor_sum`

Sum of floor((a i + b) / m) for i = 0..n-1; arguments n, m, a, b:

```python
floor_sum(4, 3, 2, 1)  # -> 4: 0 + 1 + 1 + 2
```

### `cornacchia`, `r_eisenstein`

x, y >= 0 with x^2 + d y^2 = m, and the number of x, y with x^2 + x y + y^2 = n:

```python
cornacchia(1, 25)  # -> [(0, 5), (3, 4), (4, 3), (5, 0)]
r_eisenstein(1)  # -> 6
```

### `factorial_valuation`

How many times p divides n!; for p = 5, the number of zeros at the end:

```python
factorial_valuation(10, 5)  # -> 2
```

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

### `polygonal`, `triangular`, `pentagonal`, `hexagonal`

The n-th one, counting from 1:

```python
[triangular(n) for n in range(1, 5)]  # -> [1, 3, 6, 10]
polygonal(8, 3)  # -> 21: 3rd octagonal number
```

### `is_square`, `is_triangular`, `is_pentagonal`, `is_hexagonal`

```python
is_square(49)  # -> True
is_pentagonal(22)  # -> True
```

### `polygonal_index`

Which one is it?

```python
polygonal_index(3, 10)  # -> 4: 10 is the 4th triangular number
polygonal_index(3, 11)  # -> None
```

### `pythagorean_triples`

a^2 + b^2 = c^2:

```python
sorted(pythagorean_triples(13))  # -> [(3, 4, 5), (5, 12, 13), (6, 8, 10)]: c <= 13
list(pythagorean_triples(12, perimeter=True))  # -> [(3, 4, 5)]: a + b + c <= 12
```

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
| `digit_dp` | count the x in [0, n] whose digits follow a rule, or add up a value over them; you pass the rule |

### `digits`, `from_digits`, `digit_sum`, `reverse_digits`, `to_base`

```python
digits(305)  # -> [3, 0, 5]
digits(6, 2)  # -> [1, 1, 0]: base 2
from_digits([3, 0, 5])  # -> 305
digit_sum(305)  # -> 8
reverse_digits(120)  # -> 21
to_base(255, 16)  # -> "ff"
```

### `is_palindrome`, `is_pandigital`

```python
is_palindrome(1221)  # -> True
is_pandigital(391867254)  # -> True: each of 1..9 once
is_pandigital("0123", 0, 3)  # -> True: each of 0..3 once
```

### `digit_dp`

Use it for "how many x in [0, n] have some property of their **digits**?", with n too big to loop over. Imagine reading the
digits of **one** number x from left to right, remembering only something small (the **state**):

| Argument | Meaning |
| --- | --- |
| `start` | what you remember before reading any digit |
| `step(s, d)` | you remember `s` and the next digit is `d`: return what you remember now, or `None` to throw x away |
| `value(s)` | x is finished and you remember `s`: return 1 if x counts and 0 if not (or any number to add up) |

The result is the sum of `value` over all x in [0, n]. You never deal with n itself, or with leading zeros.

What to remember for common rules:

| Rule | State |
| --- | --- |
| digit sum divisible by K | the digit sum so far, mod K |
| x divisible by K | x so far, mod K: the next one is `(s * 10 + d) % K` |
| no two equal digits in a row | the last digit (-1 before the first one) |
| how often digit 7 appears | the number of 7s so far |
| all digits different | the set of digits used so far, as a bitmask (states must be hashable: no lists) |
| two rules at once | a tuple of both states |

How many x in [0, 100] have a digit sum divisible by 3?

```python
digit_dp(100, 0, lambda s, d: (s + d) % 3, lambda s: s == 0)  # -> 34
```

How many x in [10, 20]? Subtract: [0, 20] minus [0, 9]:

```python
count = lambda n: digit_dp(n, 0, lambda s, d: (s + d) % 3, lambda s: s == 0)
count(20) - count(10 - 1)  # -> 3: 12, 15 and 18
```

How many x in [0, 99] have no digit 4? Return None to throw a number away:

```python
digit_dp(99, 0, lambda s, d: None if d == 4 else 0, lambda s: 1)  # -> 81
```

How many x in [0, 100] have no two equal digits in a row? Remember the last digit:

```python
digit_dp(100, -1, lambda last, d: None if d == last else d, lambda last: 1)  # -> 91
```

How many 7s are written in 0, 1, ..., 99 in total?

```python
digit_dp(99, 0, lambda cnt, d: cnt + (d == 7), lambda cnt: cnt)  # -> 20
```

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

A continued fraction `[a0; a1, a2, ...]` means a0 + 1/(a1 + 1/(a2 + ...)). Cutting it off after each term gives the
**convergents**, which are the best fractions close to the number.

### `cf`, `from_cf`, `convergents`

```python
cf(Fraction(43, 30))  # -> [1, 2, 3, 4]
from_cf([1, 2, 3, 4])  # -> Fraction(43, 30)
list(convergents([1, 2, 3]))  # -> [Fraction(1, 1), Fraction(3, 2), Fraction(10, 7)]
```

### `sqrt_cf`, `sqrt_convergents`

Square roots, which repeat forever:

```python
sqrt_cf(7)  # -> (2, [1, 1, 1, 4]): 2, then 1, 1, 1, 4 again and again
stream = sqrt_convergents(2)  # endless, so take only what you need with next(...) or islice
next(stream), next(stream), next(stream)  # -> (Fraction(1, 1), Fraction(3, 2), Fraction(7, 5))
```

### `pell`, `pell_solutions`

x^2 - D y^2 = 1: the smallest solution, and all of them (endless):

```python
pell(7)  # -> (8, 3)
stream = pell_solutions(2)
next(stream), next(stream)  # -> ((3, 2), (17, 12))
```

### `pell_general`

x^2 - D y^2 = N with x <= limit:

```python
pell_general(2, 7, 20)  # -> [(3, 1), (5, 3), (13, 9)]
```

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

"mod m" is always the last, optional argument: leave it out for exact (big) integers.

Unknown sequence where each term depends on the few before it? Compute some terms by brute force, then
`berlekamp_massey` finds the rule and `kth_term` jumps ahead.

### `fib`

F(n) and F(n + 1):

```python
fib(10)  # -> (55, 89)
fib(10**18, 10)[0]  # -> 5: last digit of a huge one
```

### `berlekamp_massey`, `kth_term`

s[i] = c[0] s[i-1] + c[1] s[i-2] + ...

```python
rule = berlekamp_massey([1, 1, 2, 3, 5, 8, 13, 21])  # give at least twice as many terms as the rule is long
rule  # -> [1, 1]
kth_term(rule, [1, 1], 10)  # -> 89: rule, first terms, k (from 0)
```

### `mat_pow`, `mat_mul`

Matrices are lists of rows:

```python
mat_pow([[1, 1], [1, 0]], 10)  # -> [[89, 55], [55, 34]]
mat_mul([[1, 2]], [[3], [4]])  # -> [[11]]
```

### `lucas_uv`

Lucas sequences: X(k) = P X(k - 1) - Q X(k - 2):

```python
lucas_uv(1, -1, 10)  # -> (55, 123): a Fibonacci and a Lucas number
```

### `pisano`, `zeckendorf`

When F(n) mod m repeats, and n as a sum of Fibonacci numbers that are not neighbours:

```python
pisano(10)  # -> 60
zeckendorf(10)  # -> [8, 2]
```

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

Sums up to a huge n. Many of these return a table `t`: `t(v)` is the sum up to v, for v = n or v = n // i for any i (other
values of v are not stored, except small ones up to sqrt(n)).

### `floor_blocks`

i = 1..n grouped by the value of n // i; there are only about 2 sqrt(n) groups:

```python
sum(q * (r - l + 1) for q, l, r in floor_blocks(10))  # -> 27: 10//1 + 10//2 + ... + 10//10
```

### `prime_count`, `prime_sums`

Count the primes up to n, or add them up (k = 1), their squares (k = 2), ...

```python
prime_count(100)  # -> 25
t = prime_sums(100, 1)
t(100), t(50)  # -> (1060, 328)
```

### `prime_residue_sums`

The same, only for primes p with p = a (mod m):

```python
prime_residue_sums(100, 4)(100, 1)  # -> 11: primes 5, 13, 17, ...
```

### `totient_sum`, `mertens`

phi(1) + ... + phi(n), and mu(1) + ... + mu(n); give n twice:

```python
totient_sum(10)(10)  # -> 32
mertens(10)(10)  # -> -1
```

### `divisor_summatory`

Total number of divisors of 1..n:

```python
divisor_summatory(10)  # -> 27
```

### `segmented_factorize`

Factorize every number from L to R, both included:

```python
segmented_factorize(12, 14)  # -> [{2: 2, 3: 1}, {13: 1}, {2: 1, 7: 1}]
```

### `du_sieve`

Makes your own table of S(x) = f(1) + ... + f(x). You need a function g with g(1) = 1 for which two sums are easy:

- G(x) = g(1) + ... + g(x)
- H(x) = h(1) + ... + h(x), where h(k) = sum of f(d) g(k / d) over the divisors d of k

Often g = 1, so h(k) = sum of f(d) over the divisors of k.

f = phi: the phi(d) over all divisors d of k add up to k, so h(k) = k and H(x) = x (x + 1) / 2:

```python
small = [0, 1, 2, 4, 6]  # S(0), S(1), ..., S(K) from a sieve; K about n^(2/3) is best
S = du_sieve(10, small, lambda x: x, lambda x: x * (x + 1) // 2)
S(10)  # -> 32
```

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

All of them cover the numbers **below** n. They return numpy arrays, so whole-array operations are fast.

### `np_primes`, `np_soe`

```python
np_primes(20).tolist()  # -> [2, 3, 5, 7, 11, 13, 17, 19]
int(np_soe(100).sum())  # -> 25: how many primes
```

### `np_spf`, `np_totient`, `np_mobius`, `np_sigma`

Index i holds the value for the number i:

```python
np_spf(10).tolist()  # -> [0, 0, 2, 3, 2, 5, 2, 7, 2, 3]
np_totient(7).tolist()  # -> [0, 1, 1, 2, 2, 4, 2]
np_mobius(7).tolist()  # -> [0, 1, -1, -1, 0, -1, 1]
np_sigma(7).tolist()  # -> [0, 1, 3, 4, 7, 6, 12]: sum of divisors
np_sigma(7, 0).tolist()  # -> [0, 1, 2, 2, 3, 2, 4]: number of divisors
```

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

For small exact values just use `math.comb`, `math.perm` and `math.factorial`.

### `Comb`

C(n, k) mod a prime, many times:

```python
c = Comb(100, 10**9 + 7)  # tables up to 100: use the largest n you will ask for
c.C(5, 2), c.P(5, 2), c.fact[5]  # -> (10, 20, 120)
```

### `binom_small_k`, `lucas_binom`

C(n, k) mod a prime p for huge n: k small, or p small:

```python
binom_small_k(10**12, 2, 10**9 + 7)  # -> 24503500
lucas_binom(10, 3, 7)  # -> 1: 120 mod 7
```

### `multinomial`

Ways to arrange a word with these letter counts:

```python
multinomial([2, 1, 1])  # -> 12: "aabc"
```

### `partitions`, `partition_numbers`

Ways to write n as a sum, order ignored: list them, or only count them for 0..n:

```python
list(partitions(4))  # -> [(4,), (3, 1), (2, 2), (2, 1, 1), (1, 1, 1, 1)]
partition_numbers(5)  # -> [1, 1, 2, 3, 5, 7]
```

### `necklaces`, `bracelets`

Circular strings of n beads in k colors; bracelets may also be flipped over:

```python
necklaces(3, 2)  # -> 4: 000, 001, 011, 111
bracelets(6, 2)  # -> 13
```

### `perm_closure`, `burnside`

Colorings of anything with symmetries; give the symmetries as permutations:

```python
group = perm_closure([[1, 2, 3, 0]])  # one rotation step generates all of them
len(group)  # -> 4
burnside(group, 2)  # -> 6
```

### `cycle_lengths`, `cycle_type_count`

Cycles of a permutation, and how many permutations have such cycles:

```python
cycle_lengths([1, 2, 0, 3])  # -> [3, 1]
cycle_type_count([2, 1])  # -> 3
```

### `last_nonzero_digits`, `factorial_unit`

End of n! after dropping its zeros, and n! without its factors p, mod p^e:

```python
last_nonzero_digits(10, 2)  # -> 88: 10! = 3628800
factorial_unit(6, 5, 25)  # -> 19: 720 / 5 = 144
```

## [`numeric.py`](numeric.py)

Exact linear algebra and Markov chains over Fractions, numerical integration. For many-digit answers: `math.fsum`, `fractions.Fraction`, and `decimal.Decimal` with `getcontext().prec = 50`.

| Name | Description |
| --- | --- |
| `solve_exact` | solves A x = b exactly over the rationals (Gauss-Jordan on Fractions), None if no solution |
| `markov_solve` | exact expected steps / costs / absorption probabilities of a Markov chain (Fractions) |
| `adaptive_simpson` | integral of a smooth f over [a, b] to absolute error ~eps (adaptive Simpson) |
| `gauss_legendre` | integral of f over [a, b] by n-point Gauss-Legendre on equal pieces |

### `solve_exact`

x + y = 3, x - y = 1:

```python
solve_exact([[1, 1], [1, -1]], [3, 1])  # -> [2, 1]: Fractions, or None if there is no solution
```

### `markov_solve`

Random process with cycles; walk on 0 - 1 - 2 - 3, left or right with equal chance, stop at 0 and 3:

```python
h = Fraction(1, 2)
P = [[0, 0, 0, 0], [h, 0, h, 0], [0, h, 0, h], [0, 0, 0, 0]]  # P[i][j] = chance to go from i to j
markov_solve(P, [1, 1, 1, 1], {0: 0, 3: 0})  # -> [0, 2, 2, 0]: expected steps: each costs 1, 0 left at 0 and 3
markov_solve(P, [0, 0, 0, 0], {0: 0, 3: 1})[1]  # -> Fraction(1, 3): chance to end at 3, starting from 1
```

### `adaptive_simpson`, `gauss_legendre`

Area under f from a to b:

```python
round(adaptive_simpson(lambda x: x * x, 0, 3), 9)  # -> 9.0
round(gauss_legendre(lambda x: x * x, 0, 3), 9)  # -> 9.0: fewer calls of f, for smooth f
```

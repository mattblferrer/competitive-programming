# Math: how to use

A short guide and small working examples for the templates in this folder. The names in each heading are what to give to
[`grab.py`](../contest/grab.py), and `// ->` shows the result of that line. For a list of everything here with its complexity, see
[`cpp_templates/README.md`](../README.md#math).

- [`modint.cpp`](#modintcpp): `ModInt<>`
- [`number_theory.cpp`](#number_theorycpp): `binexp`, `modinv_p`, `isqrt`, `is_prime`, `sieve`, `segmented_sieve`, `spf_sieve`, `factorize`, `segmented_factorize`, `smooth_numbers`, `totient`, `sum_of_divisors`, `mobius_sieve`, `multiplicative_sieve`, `factorial_valuation`, `count_squarefree`, `gcd_subset_count`, `divisor_transform`, `gcd_convolution`, `extended_euclidean`, `diophantine`, `mod_solver`, `crt`, `super_crt`, `discrete_log`, `mod_sqrt`, `jacobi`, `primitive_root`, `mult_order`, `tetration`, `floor_sum`, `floor_sum_moments`, `min_mod_linear`, `first_mod_range`, `josephus`, `bernoulli`
- [`number_theory_advanced.cpp`](#number_theory_advancedcpp): `floor_blocks`, `divisor_summatory`, `count_primes`, `PrimeSums<>`, `PrimeResidueSums<>`, `totient_sum`, `mertens`, `multiplicative_sum`, `powerful_sum`, `two_square_sum`, `r2`, `lattice_circle`, `gaussian_gcd`, `pythagorean_triples`, `cornacchia`, `pell`, `pell_general`, `hensel_roots`, `sqrt_cf`, `rational_approx`, `sb_path`, `sb_bounds`, `sb_lca`, `fib`, `lucas_uv`, `pisano`, `zeckendorf`
- [`combinatorics.cpp`](#combinatoricscpp): `Comb`, `C_exact`, `C_small_k`, `lucas`, `CombAny`, `factorial`, `kth_permutation`, `perm_to_factoradic`, `factoradic_to_perm`, `derangements`, `distinct_subsequences`, `multinomial`, `catalan`, `ballot_paths`, `strip_paths`
- [`combinatorics_advanced.cpp`](#combinatorics_advancedcpp): `for_each_partition`, `partition_numbers`, `necklaces`, `bracelets`, `burnside`, `cycle_lengths`, `cycle_type_count`, `factorial_unit`, `last_nonzero_digits`
- [`matrix.cpp`](#matrixcpp): `Matrix`
- [`linear_algebra.cpp`](#linear_algebracpp): `solve_linear`, `gauss_jordan`, `solve_linear_mod`, `gauss_jordan_mod`, `det_mod`, `inverse_mod`, `count_spanning_trees`, `count_spanning_trees_directed`, `charpoly_mod`, `solve_mod2`, `det_mod2`, `XorBasis`, `PrefixXorBasis`, `markov_solve`
- [`fft.cpp`](#fftcpp): `multiply`, `NTT<>`, `convolution_any_mod`, `convolution_mod_2_64`, `wildcard_match`, `garner`
- [`polynomial.cpp`](#polynomialcpp): `Poly<>`, `poly_prod`, `OnlineConvolution`, `berlekamp_massey`, `kth_term`, `kth_term_ntt`, `guess_integer_recurrence`, `lagrange_consecutive`, `lagrange`, `shift_samples`, `sum_exp_poly`, `taylor_shift`, `subset_sum_counts`, `FactorialMod<>`, `bell_ntt`, `stirling2_ntt`, `stirling1_ntt`, `partition_ntt`, `bernoulli_ntt`, `poly_divide_real`
- [`bitmask.cpp`](#bitmaskcpp): `sos_subset`, `sos_superset`, `xor_convolution`, `or_convolution`, `subset_convolution`, `subset_exp`, `subset_log`
- [`big_integer.cpp`](#big_integercpp): `BigInt`, `HexBigInt`
- [`int128.cpp`](#int128cpp): `to_string128`, `gcd128`, `Frac`, `mul_mod_ld`
- [`simplex.cpp`](#simplexcpp): `Simplex`

## [`modint.cpp`](modint.cpp)

### `ModInt<>`

A number that does "% MOD" by itself after every operation. Use it like an int:

```cpp
using M = ModInt<1000000007>;  // the file also defines this one as mint
M a = 5, b = 1000000006;
(a + b).val  // -> 4: .val is the plain number; cin >> a and cout << a work too
(a - 7).val  // -> 1000000005: never negative
(a / 2 * 2).val  // -> 5: / is division mod a prime
a.pow(3).val  // -> 125
```

When the modulus is part of the input:

```cpp
using M = ModInt<0>;
M::set_mod(10);  // before making any number
(M(7) * M(8)).val  // -> 6
```

## [`number_theory.cpp`](number_theory.cpp)

- **Which modulus function?** If `a * a` fits in `ll` (modulus below 3e9): `binexp`. If not: `pow_mod` and `mul_mod`.
- **Dividing** by a mod m means multiplying by its inverse: `modinv_p` if m is prime, `modinv` for any m.

### Powers and inverses

#### `binexp`, `mul_mod`, `pow_mod`

a^b mod m without overflow:

```cpp
binexp(2, 10, 1000)  // -> 24
pow_mod(10, 18, 1000000000000000003)  // -> 1000000000000000000
mul_mod(1000000000000, 1000000000000, 1000000000000000003)  // -> 999999999997000003
```

#### `modinv_p`, `modinv`

1 / a mod m:

```cpp
modinv_p(4, 7)  // -> 2: 4 * 2 = 8 = 1 (mod 7)
modinv(3, 10)  // -> 7: -1 if there is no inverse
```

#### `isqrt`, `kth_root_floor`

Roots rounded down, exact (sqrt can be off by one for big numbers):

```cpp
isqrt(24)  // -> 4
kth_root_floor(28, 3)  // -> 3
```

### Primes and factors

#### `is_prime`, `miller_rabin`

One number up to about 1e14, and one up to 9e18:

```cpp
is_prime(97)  // -> true
miller_rabin(1000000007)  // -> true
```

#### `sieve`

All primes up to n (n up to about 1e8):

```cpp
sieve(10)[7]  // -> true
```

#### `segmented_sieve`

All primes between two big numbers that are close together:

```cpp
vector<ll> primes;
segmented_sieve(10, 20, [&](ll p) { primes.push_back(p); });
primes  // -> {11, 13, 17, 19}
```

#### `spf_sieve`, `factorize_spf`

Factorize MANY numbers up to about 1e7:

```cpp
vector<int> spf = spf_sieve(100);
factorize_spf(60, spf)  // -> {{2, 2}, {3, 1}, {5, 1}}: 2^2 * 3 * 5
```

#### `factorize`

Factorize one number up to 9e18:

```cpp
factorize(60)  // -> {{2, 2}, {3, 1}, {5, 1}}
```

#### `segmented_factorize`

Factorize every number between L and R:

```cpp
int count = 0;
segmented_factorize(12, 15, [&](ll x, const auto &fac) { count += fac.size() == 2; });
count  // -> 3: 12, 14 and 15 have two different primes
```

#### `smooth_numbers`

Numbers up to n with no prime factor above B:

```cpp
smooth_numbers(10, 3)  // -> {1, 2, 3, 4, 6, 8, 9}
```

### Functions of n

#### `totient`

How many of 1..n share no factor with n:

```cpp
totient(12)  // -> 4: 1, 5, 7, 11
```

#### `sum_of_divisors`

Mod m:

```cpp
sum_of_divisors(6, 1000000007)  // -> 12
```

#### `mobius_sieve`

mu[i] = 0 if a square > 1 divides i, else +1 / -1 for an even / odd number of primes:

```cpp
mobius_sieve(6)  // -> {0, 1, -1, -1, 0, -1, 1}
```

#### `multiplicative_sieve`

Any f with f(a b) = f(a) f(b) for a, b without common factors; you give f(p^k):

```cpp
multiplicative_sieve<ll>(6, [](ll p, int k) { return k + 1; })  // -> {0, 1, 2, 2, 3, 2, 4}: number of divisors
```

#### `factorial_valuation`

How many times p divides n!; for p = 5, the number of zeros at the end:

```cpp
factorial_valuation(10, 5)  // -> 2
```

#### `count_squarefree`

How many of 1..n have no square factor:

```cpp
count_squarefree(10)  // -> 7
```

### Counting by gcd

#### `gcd_subset_count`

Number of subsets with each gcd:

```cpp
gcd_subset_count({2, 4, 3}, 1000000007)[1]  // -> 3: {2, 3}, {4, 3}, {2, 4, 3}
```

#### `divisor_transform`

`true`: a[d] becomes the sum over multiples of d; `false`: the sum over divisors of d:

```cpp
vector<ll> a{0, 1, 1, 1, 1};  // a[0] is not used
divisor_transform(a, false);
a  // -> {0, 1, 2, 2, 3}: a third argument true undoes it
```

#### `gcd_convolution`

c[k] = sum of a[i] * b[j] over all i, j with gcd k:

```cpp
gcd_convolution(vector<ll>{0, 1, 1}, vector<ll>{0, 1, 1})  // -> {0, 3, 1}
```

### Equations

#### `extended_euclidean`

x and y with a x + b y = gcd(a, b):

```cpp
ll x, y;
extended_euclidean(6, 10, x, y)  // -> 2
6 * x + 10 * y  // -> 2
```

#### `diophantine`

x and y with a x + b y = c:

```cpp
auto s = diophantine(3, 5, 1);  // nullopt if there is no solution, so check if (s)
3 * s->first + 5 * s->second  // -> 1: all others: add b / g to x and take a / g from y, g = gcd(a, b)
```

#### `mod_solver`

A x = b (mod m):

```cpp
*mod_solver(4, 2, 6)  // -> {2, 3}: x = 2 (mod 3)
```

#### `crt`

x = 2 (mod 3) and x = 3 (mod 5); the moduli may share factors:

```cpp
*crt(2, 3, 3, 5)  // -> {8, 15}: x = 8 (mod 15)
*crt({2, 3, 1}, {3, 5, 2})  // -> {23, 30}: any number of them: remainders, then moduli
```

#### `super_crt`

a[i] x = b[i] (mod m[i]) for all i:

```cpp
*super_crt({2, 1}, {4, 1}, {6, 2})  // -> {5, 6}
```

#### `discrete_log`

Smallest x with a^x = b (mod m):

```cpp
discrete_log(2, 8, 11)  // -> 3
```

#### `mod_sqrt`, `kth_root_mod`

x with x^2 = a, and x with x^k = a, mod a prime:

```cpp
mod_sqrt(2, 7)  // -> 3
binexp(kth_root_mod(6, 3, 7), 3, 7)  // -> 6
```

#### `jacobi`

Is a a square mod the prime p? 1 yes, -1 no, 0 if p divides a:

```cpp
jacobi(2, 7)  // -> 1
```

### Orders and big exponents

#### `primitive_root`

g whose powers give every nonzero number mod the prime:

```cpp
primitive_root(7)  // -> 3
```

#### `mult_order`, `carmichael`

Smallest k with a^k = 1 (mod n), and a k that works for every a:

```cpp
mult_order(2, 7)  // -> 3
carmichael(8)  // -> 2
```

#### `tetration`

Power tower a^(a^(a^...)) with b copies of a:

```cpp
tetration(2, 3, 1000)  // -> 16
```

### Sums and minima of (a i + b) mod m, for huge n

#### `floor_sum`

Sum of floor((a i + b) / m) for i = 0..n-1; arguments n, m, a, b:

```cpp
floor_sum(4, 3, 2, 1)  // -> 4: 0 + 1 + 1 + 2
```

#### `floor_sum_moments`

The same, with sums of i f(i) and f(i)^2:

```cpp
floor_sum_moments(4, 3, 2, 1, 1000000007)  // -> {4, 9, 6}
```

#### `min_mod_linear`

Smallest (a i + b) mod m for i = 0..n-1, and the first i with it; arguments n, m, a, b:

```cpp
min_mod_linear(5, 10, 7, 3)  // -> {0, 1}: the values are 3, 0, 7, 4, 1
```

#### `first_mod_range`

First i with (a i + b) mod m in [l, r]; arguments m, a, b, l, r:

```cpp
first_mod_range(10, 7, 3, 4, 5)  // -> 3
```

### Other

#### `josephus`

People 0..n-1 in a circle, every k-th leaves; who is last?

```cpp
josephus(5, 2)  // -> 2
```

#### `bernoulli`

Bernoulli numbers mod a prime:

```cpp
bernoulli(2, 7)  // -> {1, 3, 6}: 1, -1/2, 1/6
```

## [`number_theory_advanced.cpp`](number_theory_advanced.cpp)

Most of these are for one famous kind of problem each, so look for your problem in this list.

### Sums up to a huge n (1e10 or more)

#### `floor_blocks`

i = 1..n grouped by the value of n / i; there are only about 2 sqrt(n) groups:

```cpp
ll sum = 0;
floor_blocks(10, [&](ll q, ll l, ll r) { sum += q * (r - l + 1); });  // n / i = q for all i in [l, r]
sum  // -> 27: 10/1 + 10/2 + ... + 10/10
```

#### `divisor_summatory`

That sum, for n up to 1e18; it is also the total number of divisors of 1..n:

```cpp
divisor_summatory(10)  // -> 27
```

#### `count_primes`

Number of primes up to n:

```cpp
count_primes(100)  // -> 25
```

#### `PrimeSums<>`

Count (d = 0), sum (d = 1), ... of the primes up to n, and up to n / i for any i:

```cpp
PrimeSums<ll> s(100, 1);  // 1 = largest d you need
s(100, 0)  // -> 25
s(100, 1)  // -> 1060
```

#### `PrimeResidueSums<>`

The same, only for primes p with p = a (mod m):

```cpp
PrimeResidueSums<ll> s(100, 4, 0);  // m = 4, d = 0
s(100, 1)  // -> 11: primes 5, 13, 17, ...
```

#### `totient_sum`

phi(1) + ... + phi(n):

```cpp
totient_sum(10, 1000000007)  // -> 32
```

#### `mertens`

mu(1) + ... + mu(n):

```cpp
mertens(10)(10)  // -> -1
```

#### `multiplicative_sum`

f(1) + ... + f(n) for f with f(a b) = f(a) f(b) when a, b share no factor:

```cpp
// you give f at primes as a polynomial {c0, c1, ...} = c0 + c1 p + ..., and f(p^e) as a function
// here f = number of divisors: f(p) = 2 and f(p^e) = e + 1
multiplicative_sum(10, {2}, [](ll p, int e) { return (ll)e + 1; }, 1000000007)  // -> 27
```

#### `powerful_sum`

The same if you know an easy g with g(p) = f(p) and its prefix sums G:

```cpp
// here f = "no square factor" and g = 1, so G(x) = x
auto f = [](ll p, int k) { return (ll)(k < 2); };
auto g = [](ll p, int k) { return 1LL; };
powerful_sum<ll>(10, f, g, [](ll x) { return x; })  // -> 7
```

### Squares and circles

#### `two_square_sum`

All a, b >= 0 with a^2 + b^2 = n:

```cpp
two_square_sum(25)  // -> {{0, 5}, {3, 4}, {4, 3}, {5, 0}}
```

#### `r2`, `r_eisenstein`

Number of integer pairs with x^2 + y^2 = n, and with x^2 + x y + y^2 = n:

```cpp
r2(25)  // -> 12: negative numbers count too
r_eisenstein(1)  // -> 6
```

#### `lattice_circle`

Number of integer points with x^2 + y^2 <= n:

```cpp
lattice_circle(4)  // -> 13
```

#### `gaussian_gcd`

gcd of a + b i and c + d i:

```cpp
auto [re, im] = gaussian_gcd({5, 0}, {3, 1});
re * re + im * im  // -> 5
```

#### `pythagorean_triples`

All a^2 + b^2 = c^2 with c <= n:

```cpp
int count = 0;
pythagorean_triples(13, true, [&](ll a, ll b, ll c) { count++; });  // true: only without a common factor
count  // -> 2: (3, 4, 5) and (5, 12, 13)
```

#### `cornacchia`

All x, y >= 0 with x^2 + d y^2 = m:

```cpp
cornacchia(2, 11)  // -> {{3, 1}}
```

#### `pell`

Smallest x, y > 0 with x^2 - D y^2 = 1:

```cpp
auto [x, y] = pell(7);  // __int128: see int128.cpp for printing
x  // -> 8
y  // -> 3
```

#### `pell_general`

All x, y >= 0 with x^2 - D y^2 = N and x <= limit:

```cpp
pell_general(2, 7, 20)  // -> {{3, 1}, {5, 3}, {13, 9}}
```

#### `hensel_roots`

x with f(x) = 0 mod p^k; f lists the coefficients, constant first:

```cpp
hensel_roots({-1, 0, 1}, 5, 2)  // -> {1, 24}: x^2 = 1 (mod 25)
```

### Fractions

#### `sqrt_cf`

Continued fraction of a square root:

```cpp
sqrt_cf(7)  // -> {2, {1, 1, 1, 4}}: 2 + 1/(1 + 1/(1 + 1/(1 + 1/(4 + 1/(1 + ...
```

#### `rational_approx`

Closest fractions below and above x / y with numbers up to n; arguments n, x, y:

```cpp
rational_approx(4, 5, 7)  // -> {2, 3, 3, 4}: 2/3 <= 5/7 <= 3/4
```

#### `sb_path`

How to reach a / b in the Stern-Brocot tree (start at 1/1; L = smaller, R = larger):

```cpp
sb_path(3, 2)  // -> {{'R', 1}, {'L', 1}}: right once, then left once
```

#### `sb_bounds`, `sb_path`

The fractions below that node are exactly those between p/q and r/s:

```cpp
sb_bounds(sb_path(3, 2))  // -> {1, 1, 2, 1}: between 1/1 and 2/1
```

#### `sb_lca`, `sb_ancestor`

Lowest common ancestor, and the ancestor at a given depth:

```cpp
sb_lca(1, 3, 2, 5)  // -> {1, 3}
sb_ancestor(1, 2, 5)  // -> {1, 2}
```

### Fibonacci

#### `fib`

F(n) and F(n + 1) mod m, for huge n:

```cpp
fib(10, 1000)  // -> {55, 89}
```

#### `lucas_uv`

Recurrences X(k) = P X(k - 1) - Q X(k - 2):

```cpp
lucas_uv(1, -1, 10, 1000)  // -> {55, 123}: a Fibonacci and a Lucas number
```

#### `pisano`

After how many steps F(n) mod m repeats:

```cpp
pisano(10)  // -> 60
```

#### `zeckendorf`

n as a sum of Fibonacci numbers, no two next to each other:

```cpp
zeckendorf(10)  // -> {8, 2}
```

## [`combinatorics.cpp`](combinatorics.cpp)

"Mod a prime" below means that the modulus must be prime, such as 1000000007 or 998244353.

### `Comb`

C(n, k) and factorials mod a prime; the usual choice, for n up to about 1e7:

```cpp
const ll mod = 1000000007;
Comb c(100, mod);  // tables up to 100: use the largest n you will ask for
c.C(5, 2)  // -> 10: ways to choose 2 of 5 (order doesn't matter)
c.P(5, 2)  // -> 20: ways to choose 2 of 5 in order
c.fact(5)  // -> 120
c.inv(4) * 4 % mod  // -> 1: inv(4) is 1 / 4
```

### `C_exact`

C(n, k) without a modulus, if it fits:

```cpp
C_exact(60, 30)  // -> 118264581564861424
```

### `C_small_k`

n is huge but k is small:

```cpp
C_small_k(1000000000000, 2, 1000000007)  // -> 24503500
```

### `lucas`

The prime modulus is small, and n and k can be huge:

```cpp
lucas(10, 3, 7)  // -> 1: 120 mod 7
```

### `CombAny`

The modulus is not prime:

```cpp
CombAny c(12);
c(10, 3)  // -> 0: 120 mod 12
```

### `factorial`

Exact, n up to 20:

```cpp
factorial(5)  // -> 120
```

### `kth_permutation`

k-th permutation in sorted order, both counted from 0:

```cpp
kth_permutation(3, 4)  // -> {2, 0, 1}
```

### `perm_to_factoradic`

d[i] = how many LATER elements are smaller than p[i]:

```cpp
perm_to_factoradic({2, 0, 1})  // -> {2, 0, 0}
// the rank of p (its k in kth_permutation) is the sum of d[i] * (n - 1 - i)!
```

### `factoradic_to_perm`

The way back:

```cpp
factoradic_to_perm({2, 0, 0})  // -> {2, 0, 1}
```

### `derangements`

Permutations in which nothing stays in place, for every size 0..n:

```cpp
derangements(4, 1000000007)  // -> {1, 0, 1, 2, 9}
```

### `distinct_subsequences`

Number of different non-empty subsequences:

```cpp
distinct_subsequences(string("aba"), 1000000007)  // -> 6
```

### `multinomial`

Ways to arrange a word with these letter counts:

```cpp
multinomial({2, 1, 1})  // -> 12: "aabc"
```

### `catalan`

Correct bracket strings with n pairs:

```cpp
Comb c(100, 1000000007);
catalan(c, 3)  // -> 5
```

### `ballot_paths`

Strings of x '(' and y ')' in which every prefix has at least as many '(' as ')':

```cpp
Comb c(100, 1000000007);
ballot_paths(c, 3, 2)  // -> 5
```

### `strip_paths`

Strings of x '(' and y ')' whose depth stays within limits:

```cpp
Comb c(100, 1000000007);
strip_paths(c, 3, 3, -2, 0)  // -> 4: #')' - #'(' stays in [-2, 0], so the depth is at most 2
```

## [`combinatorics_advanced.cpp`](combinatorics_advanced.cpp)

"Up to rotation" means that two strings count as the same if one is a rotation of the other. Functions with `<ll>` also
take `<mint>` ([`modint.cpp`](#modintcpp)) when the answer is too big.

### `for_each_partition`

Every way to write n as a sum, order ignored:

```cpp
int count = 0;
for_each_partition(4, [&](const vector<int> &parts) { count++; });  // {4}, {3, 1}, {2, 2}, ...
count  // -> 5
```

### `partition_numbers`

Only how many there are, for 0..n:

```cpp
partition_numbers<ll>(5)  // -> {1, 1, 2, 3, 5, 7}
```

### `necklaces`

Circular strings of n beads in k colors:

```cpp
necklaces<ll>(3, 2)  // -> 4: 000, 001, 011, 111
```

### `bracelets`

The same, but you may also flip them over:

```cpp
bracelets<ll>(6, 2)  // -> 13
```

### `burnside`, `perm_closure`

Colorings of anything with symmetries; give the symmetries as permutations:

```cpp
vector<vector<int>> group = perm_closure({{1, 2, 3, 0}});  // one rotation step generates all of them
group.size()  // -> 4
burnside<ll>(group, 2)  // -> 6
```

### `cycle_lengths`

Lengths of the cycles of i -> p[i]:

```cpp
cycle_lengths({1, 2, 0, 3})  // -> {3, 1}
```

### `cycle_type_count`

Number of permutations with these cycle lengths:

```cpp
cycle_type_count<ll>({2, 1})  // -> 3: the swaps of 3 elements
```

### `factorial_unit`

n! without its factors p, mod p^e:

```cpp
factorial_unit(6, 5, 25)  // -> 19: 720 / 5 = 144
```

### `last_nonzero_digits`

End of n! after dropping its zeros:

```cpp
last_nonzero_digits(10, 2)  // -> 88: 10! = 3628800
```

## [`matrix.cpp`](matrix.cpp)

Main use: a recurrence with a fixed number of terms, for huge n. Write "next state = matrix * state"; then the state after k
steps is matrix^k * state.

### `Matrix`, `mint`

Fibonacci: {F(i + 1), F(i)} = {{1, 1}, {1, 0}} * {F(i), F(i - 1)}:

```cpp
Matrix<mint> a(vector<vector<mint>>{{1, 1}, {1, 0}});
vector<mint> start{1, 0};  // F(1), F(0)
vector<mint> end = a.pow(9) * start;
end[0].val  // -> 55: F(10)
```

Number of walks with exactly k edges: put the number of edges from i to j in a[i][j]:

```cpp
Matrix<mint> a(2, 2);  // zeros
a[0][0] = a[0][1] = a[1][0] = 1;
a.pow(3)[0][0].val  // -> 3
```

### `Matrix`, `MinPlus`

Cheapest walk with exactly k edges:

```cpp
Matrix<MinPlus> a(2, 2);  // no edges
a[0][1] = 5;
a[1][0] = 2;
a.pow(3)[0][1].x  // -> 12: 0 -> 1 -> 0 -> 1; INF if there is no such walk
```

## [`linear_algebra.cpp`](linear_algebra.cpp)

| You need to ... | Use |
| --- | --- |
| solve equations with real numbers | `solve_linear` |
| solve equations mod a prime | `solve_linear_mod` |
| solve XOR equations (every variable 0 or 1) | `solve_mod2` |
| know which values you can get by XORing some of these numbers | `XorBasis` |
| know the same for a range `[l, r)` | `PrefixXorBasis` |
| find an "expected number of steps" with cycles between the states | `markov_solve` |

### `solve_linear`

x + y = 3, x - y = 1:

```cpp
*solve_linear({{1, 1}, {1, -1}}, {3, 1})  // -> {2, 1}: nullopt if there is no solution, so check first
```

### `gauss_jordan`

Rank and determinant:

```cpp
vector<vector<ld>> a{{1, 2}, {3, 4}};
ld det;
gauss_jordan(a, 2, det)  // -> 2: the rank; a is changed
det  // -> -2
```

### `solve_linear_mod`

The same equations mod a prime:

```cpp
auto s = solve_linear_mod({{1, 1}}, {3}, 7);  // x + y = 3 (mod 7)
s->first  // -> {3, 0}: one solution
s->second.size()  // -> 1: free variables, so there are 7^1 solutions
```

### `gauss_jordan_mod`

Rank and determinant mod a prime:

```cpp
vector<vector<ll>> a{{1, 2}, {2, 4}};
ll det;
gauss_jordan_mod(a, 2, 7, det)  // -> 1
det  // -> 0
```

### `det_mod`

Determinant mod a prime:

```cpp
det_mod({{1, 2}, {3, 4}}, 7)  // -> 5: -2 mod 7
```

### `inverse_mod`

Inverse matrix mod a prime:

```cpp
*inverse_mod({{1, 2}, {3, 4}}, 7)  // -> {{5, 1}, {5, 3}}
```

### `count_spanning_trees`

How many different spanning trees does a graph have?

```cpp
count_spanning_trees(3, {{0, 1}, {1, 2}, {0, 2}}, 1000000007)  // -> 3
```

### `count_spanning_trees_directed`

The same with one-way edges, all pointing away from the root (here 0):

```cpp
count_spanning_trees_directed(3, {{0, 1}, {1, 2}, {0, 2}}, 0, 1000000007)  // -> 2
```

### `charpoly_mod`

Characteristic polynomial, constant term first:

```cpp
charpoly_mod({{1, 1}, {1, 0}}, 7)  // -> {6, 6, 1}: x^2 - x - 1
```

### `solve_mod2`

XOR equations: x0 ^ x1 = 1, x1 = 1:

```cpp
BitMatrix a(2, 2);  // zeros; one row per equation, one column per variable
a.flip(0, 0);
a.flip(0, 1);
a.flip(1, 1);
auto s = solve_mod2(a, {1, 1});
s->first  // -> {0, 1}
s->second.n  // -> 0: free variables; there are 2^that solutions
```

### `det_mod2`, `inverse_mod2`, `mul_mod2`

Determinant, inverse and product when everything is mod 2:

```cpp
BitMatrix a(2, 2);
a.flip(0, 0);
a.flip(0, 1);
a.flip(1, 1);
det_mod2(a)  // -> true
mul_mod2(a, *inverse_mod2(a)).get(0, 1)  // -> false: a times its inverse has 1s only on the diagonal
```

### `XorBasis`

Which values can you get by XORing some of the numbers?

```cpp
XorBasis<60> b;  // numbers below 2^60
b.insert(5);
b.insert(3);
b.insert(6)  // -> false: 6 = 5 ^ 3 gives nothing new
b.max_xor()  // -> 6: the largest value you can get
b.contains(4)  // -> false
b.kth(1)  // -> 3: the values are 0, 3, 5, 6
```

### `PrefixXorBasis`

The same for a range of an array:

```cpp
PrefixXorBasis<60> b;
for (ll x : {5, 3, 8}) b.push_back(x);
b.max_xor(0, 2)  // -> 6: uses only a[0] and a[1]
```

### `markov_solve`

Walk on the line 0 - 1 - 2 - 3, left or right with equal chance, stopping at 0 and 3:

```cpp
vector<vector<ld>> P(4, vector<ld>(4));  // P[i][j] = chance to go from i to j
for (int i : {1, 2}) P[i][i - 1] = P[i][i + 1] = 0.5;
vector<optional<ld>> stop{0.0L, nullopt, nullopt, 0.0L};  // 0 more steps once we are at 0 or 3
markov_solve(P, {1, 1, 1, 1}, stop)  // -> {0, 2, 2, 0}: expected number of steps, each step costs 1
vector<optional<ld>> goal{0.0L, nullopt, nullopt, 1.0L};  // chance to end at 3: 1 from 3 itself, 0 from 0
markov_solve(P, {0, 0, 0, 0}, goal)[1]  // -> 1.0L / 3
```

## [`fft.cpp`](fft.cpp)

Given a and b, these compute `c[k]` = sum of `a[i] * b[k - i]` for all k at once in O(n log n). This is:

- multiplying polynomials (`a[i]` is the coefficient of x^i)
- counting pairs by their sum: if `a[i]` = how many values i are in A, and `b` the same for B, then `c[k]` = number of pairs
  with sum k
- comparing at every shift: reverse one of the arrays first

| Answers | Use |
| --- | --- |
| exact, and not too big | `multiply` |
| mod 998244353 | `NTT` |
| mod another number | `convolution_any_mod` |

### `multiply`

Exact answers (up to about 1e14):

```cpp
multiply({1, 2}, {3, 4})  // -> {3, 10, 8}: (1 + 2x)(3 + 4x) = 3 + 10x + 8x^2
```

### `NTT<>`

Answers mod 998244353:

```cpp
NTT<>::multiply({1, 2}, {3, 4})  // -> {3, 10, 8}
```

### `convolution_any_mod`

Answers mod any number below 2^31:

```cpp
convolution_any_mod({1, 2}, {3, 4}, 7)  // -> {3, 3, 1}
```

### `convolution_mod_2_64`

Answers mod 2^64 (what unsigned long long does by itself):

```cpp
convolution_mod_2_64({1, 2}, {3, 4})  // -> {3, 10, 8}
```

### `wildcard_match`

Where does a pattern fit, when * matches any one character?

```cpp
wildcard_match("abcab", "a*")  // -> {1, 0, 0, 1}: at positions 0 and 3
```

### `garner`

Rebuild numbers from their remainders mod several primes; mod 0 means mod 2^64:

```cpp
garner({{1}, {2}}, {3, 5}, 0)  // -> {7}: 7 % 3 = 1 and 7 % 5 = 2
```

## [`polynomial.cpp`](polynomial.cpp)

A polynomial is a `vector<ll>` with the constant term first: 1 + 2x + 3x^2 is `{1, 2, 3}`. Everything is mod the prime
998244353 unless the function takes a modulus. "mod x^n" means: keep only the first n coefficients.

- "Find the 1e18-th term of a sequence where each term depends on the few before it": compute the first terms by brute
  force, then `berlekamp_massey` (finds the rule) and `kth_term` (jumps ahead).
- "I know values of a polynomial at 0, 1, 2, ... and want it at a huge x": `lagrange_consecutive`.

### `Poly<>`

The basic operations:

```cpp
using P = Poly<>;
P::mul({1, 1}, {1, 1})  // -> {1, 2, 1}
P::inv({1, 998244352}, 4)  // -> {1, 1, 1, 1}: 1 / (1 - x) mod x^4
P::pow({1, 1}, 3, 3)  // -> {1, 3, 3}: (1 + x)^3 mod x^3
P::divmod({3, 2, 1}, {1, 1})  // -> {{1, 1}, {2}}: quotient 1 + x, remainder 2
P::eval({1, 2}, 10)  // -> 21
P::multi_eval({1, 2}, {10, 20})  // -> {21, 41}
P::interpolate({0, 1}, {1, 3})  // -> {1, 2}: the line through (0, 1) and (1, 3)
P::log(P::exp({0, 1, 5}, 3), 3)  // -> {0, 1, 5}
```

### `poly_prod`

Multiply many polynomials:

```cpp
poly_prod({{1, 1}, {1, 1}, {1, 1}})  // -> {1, 3, 3, 1}
```

### `OnlineConvolution`

c = a * b when a[i] and b[i] depend on earlier values of c:

```cpp
OnlineConvolution<> o;  // Catalan numbers: f[i + 1] = sum of f[j] * f[i - j]
vector<ll> f{1};
for (int i = 0; i < 4; i++) f.push_back(o.push(f[i], f[i]));
f  // -> {1, 1, 2, 5, 14}
```

### `berlekamp_massey`

Find the rule s[i] = c[0] s[i-1] + c[1] s[i-2] + ...; give at least 2 * (length of c) terms:

```cpp
berlekamp_massey({1, 1, 2, 3, 5, 8}, 1000000007)  // -> {1, 1}
```

### `kth_term`

Jump to s[k]; `kth_term_ntt` is for long rules, mod 998244353:

```cpp
kth_term({1, 1}, {1, 1}, 10, 1000000007)  // -> 89: rule, first terms, k (from 0), modulus
```

### `kth_term_ntt`

The same mod 998244353:

```cpp
kth_term_ntt({1, 1}, {1, 1}, 10)  // -> 89
```

### `guess_integer_recurrence`

Like `berlekamp_massey`, but with ordinary integers instead of mod a prime:

```cpp
*guess_integer_recurrence({1, 1, 2, 3, 5, 8, 13, 21})  // -> {1, 1}
```

### `lagrange_consecutive`

From p(0), p(1), ..., p(n - 1) to p(x); needs more values than the degree:

```cpp
lagrange_consecutive({0, 1, 4}, 5, 1000000007)  // -> 25: p(x) = x^2
```

### `lagrange`

The same from any points (x[i], y[i]):

```cpp
lagrange({0, 1, 3}, {0, 1, 9}, 5, 1000000007)  // -> 25
```

### `shift_samples`

From p(0), ..., p(n - 1) to p(a), p(a + 1), ..., m values:

```cpp
shift_samples({0, 1, 4}, 3, 2)  // -> {9, 16}
```

### `sum_exp_poly`

Sum of r^i * i^d for i = 0..n-1; arguments r, d, n, modulus:

```cpp
sum_exp_poly(2, 1, 4, 1000000007)  // -> 34: 0 + 2 + 8 + 24
```

### `taylor_shift`

a(x + c):

```cpp
taylor_shift({0, 0, 1}, 1)  // -> {1, 2, 1}: (x + 1)^2
```

### `subset_sum_counts`

Number of ways to reach each sum 0..T, each number used at most once:

```cpp
subset_sum_counts({1, 2, 2}, 5)  // -> {1, 1, 2, 2, 1, 1}
```

### `FactorialMod<>`

n! mod 998244353 for huge n:

```cpp
FactorialMod<> f;
f(10)  // -> 3628800
```

### `bell_ntt`

Ways to split i elements into groups:

```cpp
bell_ntt(4)  // -> {1, 1, 2, 5, 15}
```

### `stirling2_ntt`

Ways to split n elements into exactly k groups, k = 0..n:

```cpp
stirling2_ntt(3)  // -> {0, 1, 3, 1}
```

### `stirling1_ntt`

Coefficients of x (x - 1) ... (x - n + 1); without the signs, permutations with k cycles:

```cpp
stirling1_ntt(3)  // -> {0, 2, 998244350, 1}: 2x - 3x^2 + x^3
```

### `partition_ntt`

Ways to write i as a sum, order ignored:

```cpp
partition_ntt(5)  // -> {1, 1, 2, 3, 5, 7}
```

### `bernoulli_ntt`

Bernoulli numbers 1, -1/2, 1/6, ... mod 998244353:

```cpp
bernoulli_ntt(2)  // -> {1, 499122176, 166374059}
```

### `poly_divide_real`

Division with real coefficients:

```cpp
poly_divide_real({3, 2, 1}, {1, 1}).first  // -> {1, 1}
```

## [`bitmask.cpp`](bitmask.cpp)

A mask is a set stored as a number: bit i is 1 if element i is in the set. "sub is a submask of mask" means that sub's
elements are all in mask. An array over all masks of n elements has size 2^n.

### `sos_subset`

For every mask, add up a over all its submasks (n up to about 20):

```cpp
vector<ll> a{1, 2, 3, 4};  // a[00], a[01], a[10], a[11]
sos_subset(a);
a  // -> {1, 3, 4, 10}
sos_subset(a, true);  // true undoes it
a  // -> {1, 2, 3, 4}
```

### `sos_superset`

The same over all masks that CONTAIN mask:

```cpp
vector<ll> a{1, 2, 3, 4};
sos_superset(a);
a  // -> {10, 6, 7, 4}
```

### `xor_convolution`

c[k] = number of ways to pick i from a and j from b with i ^ j = k:

```cpp
xor_convolution(vector<ll>{1, 1}, vector<ll>{1, 2})  // -> {3, 3}
```

### `or_convolution`, `and_convolution`

The same for i | j and i & j:

```cpp
or_convolution(vector<ll>{1, 1}, vector<ll>{1, 2})  // -> {1, 5}
and_convolution(vector<ll>{1, 1}, vector<ll>{1, 2})  // -> {4, 2}
```

### `subset_convolution`

c[k] = sum of a[i] * b[j] over all ways to split the set k into two parts i and j:

```cpp
vector<ll> a{1, 2, 3, 4}, b{1, 1, 1, 1};
subset_convolution(a, b, 998244353)  // -> {1, 3, 4, 10}
```

### `subset_exp`

b[s] = sum over all ways to split s into groups, of the product of a[group]; a[0] must be 0:

```cpp
subset_exp({0, 1, 1, 1}, 998244353)  // -> {1, 1, 1, 2}: {x, y} splits as {xy} or {x}{y}
```

### `subset_log`

Undoes `subset_exp` (from "all graphs" to "connected graphs", for example):

```cpp
subset_log({1, 1, 1, 2}, 998244353)  // -> {0, 1, 1, 1}
```

## [`big_integer.cpp`](big_integer.cpp)

### `BigInt`

Integers with any number of digits; use them like ints:

```cpp
BigInt a("123456789012345678901234567890"), b = 10;  // cin >> a and cout << a work too
(a * b + BigInt(5)).to_string()  // -> "1234567890123456789012345678905"
(a / b).to_string()  // -> "12345678901234567890123456789"
a.mod_small(7)  // -> 0: remainder by a small number, as a ll
a.size()  // -> 30: number of digits
(a > b)  // -> true
```

### `HexBigInt`

The same, read and written in base 16:

```cpp
(HexBigInt("FF") + HexBigInt(1)).to_string()  // -> "100"
```

## [`int128.cpp`](int128.cpp)

`__int128` holds numbers up to about 1.7e38, but `cin`, `cout` and `to_string` don't know it; this file adds them.

### `to_string128`, `parse128`

Convert to and from strings; with this file pasted, `cin >> x` and `cout << x` also work:

```cpp
i128 x = (i128)1000000000000000000 * 1000;  // cast BEFORE multiplying
to_string128(x)  // -> "1000000000000000000000"
to_string128(parse128("-12") * 2)  // -> "-24"
```

### `gcd128`

Like gcd:

```cpp
gcd128(12, 18)  // -> 6
```

### `Frac`

Exact fractions, no rounding errors:

```cpp
Frac a(1, 3), b(1, 6);
(a + b == Frac(1, 2))  // -> true
(b < a)  // -> true
Frac(-7, 2).floor()  // -> -4
```

### `mul_mod_ld`, `pow_mod_ld`

a * b and a^e mod m for big m, faster than `__int128`:

```cpp
mul_mod_ld(1000000000000, 1000000000000, 1000000000000000003)  // -> 999999999997000003
pow_mod_ld(2, 10, 1000)  // -> 24
```

## [`simplex.cpp`](simplex.cpp)

Linear programming: choose real numbers `x[0], x[1], ... >= 0` to make `c[0] x[0] + c[1] x[1] + ...` as large as possible,
while every row of `A` says `A[i][0] x[0] + A[i][1] x[1] + ... <= b[i]`.

### `Simplex`

Largest x + 2y with x + y <= 4, y <= 3:

```cpp
vector<vector<ld>> A{{1, 1}, {0, 1}};
vector<ld> b{4, 3}, c{1, 2}, x;
Simplex(A, b, c).solve(x)  // -> 7: x is filled with the best choice
x  // -> {1, 3}
// for ">=", multiply the row by -1; for "=", add both "<=" and ">="; to minimize, use -c and negate the answer
```

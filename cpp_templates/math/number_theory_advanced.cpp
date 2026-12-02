// Contents
//   floor_blocks         calls f(q, l, r) for each block [l, r] of i with floor(n / i) = q, O(sqrt(n))
//   count_primes         number of primes <= n (Lucy_Hedgehog), n up to ~1e13 (1e12 in ~1 s), O(n^(3/4))
//   PrimeSums            sum of p^d over the primes p <= v for d <= 3 and every v = n / i (Lucy), O(n^(3/4))
//   PrimeResidueSums     count or sum of the primes p <= v with p = a (mod m), every a and every v = n / i,
//                        O(m n^(3/4))
//   totient_sum          sum of phi(i) for i in [1, n] mod mod, n up to about 1e11, O(n^(2/3))
//   DuSieve              Du's sieve: prefix sums of f at every n / i from easy prefix sums of g and f * g, O(n^(2/3))
//   mertens              Mertens function M(x) at every x = n / i, n up to ~1e11, as a DuSieve, O(n^(2/3))
//   multiplicative_sum   sum of a multiplicative f over [1, n] mod any mod below ~3e9 (Min_25 sieve),
//                        f(p) a polynomial, n up to ~1e12
//   powerful_sum         sum of a multiplicative f over [1, n] by the powerful number trick, O(sqrt(n)) calls of G
//   divisor_summatory    sum of floor(n / i) for i in [1, n] (= sum of d(k), k <= n), n up to ~1e18, O(n^(1/3) log n)
//   gaussian_gcd         a gcd of two Gaussian integers {re, im} (unique up to units), O(log)
//   two_square_sum       all pairs (a, b) of integers >= 0 with a^2 + b^2 = n, n up to ~1e18;
//                        uses factorize, gaussian_gcd
//   r2                   number of ways to write n as x^2 + y^2 over the integers; uses factorize
//   lattice_circle       number of integer points with x^2 + y^2 <= n, O(sqrt(n))
//   hensel_roots         all roots of a polynomial mod p^k (Hensel lifting, singular roots included)
//   cornacchia           all (x, y) >= 0 with x^2 + d y^2 = m (Cornacchia over every root of -d); uses factorize
//   r_eisenstein         number of (x, y) in Z^2 with x^2 + xy + y^2 = n; uses factorize
//   pythagorean_triples  calls f(a, b, c) for every (or every primitive) Pythagorean triple with c <= n (Euclid)
//   sqrt_cf              continued fraction of sqrt(D): {a0, period}, O(period)
//   pell                 fundamental solution of x^2 - D y^2 = 1 (or -1) from the continued fraction of sqrt(D),
//                        O(period)
//   pell_general         all solutions of x^2 - D y^2 = N with 0 <= x <= limit (Lagrange-Matthews-Mollin); uses pell
//   sb_path              Stern-Brocot path from 1/1 to a/b as runs {'L' or 'R', length}, O(log)
//   sb_bounds            bounds {p, q, r, s} of the Stern-Brocot node reached by a path:
//                        its descendants lie strictly between p/q and r/s
//   sb_lca               lowest common ancestor of a/b and c/d in the Stern-Brocot tree, O(log)
//   sb_ancestor          ancestor of a/b at depth k in the Stern-Brocot tree (1/1 has depth 0), {-1, -1} if none,
//                        O(log)
//   rational_approx      closest fractions <= x/y and >= x/y with numerator and denominator in [1, n], O(log)
//   fib                  {F(n), F(n + 1)} mod m by fast doubling, O(log n)
//   lucas_uv             Lucas sequences {U(n), V(n)} mod m for X(k) = P X(k - 1) - Q X(k - 2), O(log n)
//   pisano               Pisano period: the period of the Fibonacci numbers mod m; uses factorize, fib
//   zeckendorf           Zeckendorf representation: nonconsecutive Fibonacci numbers summing to n, O(log n)

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pll = pair<ll, ll>;
using ull = unsigned long long;
using i128 = __int128;
using u128 = unsigned __int128;

// NEEDS: mul_mod, pow_mod, isqrt, modinv, crt, mobius_sieve, factorize, kth_root_floor, jacobi
// (math/number_theory.cpp)
ll mul_mod(ll a, ll b, ll m);
ll pow_mod(ll a, ll b, ll m);
ll isqrt(ll n);
ll modinv(ll a, ll mod);
optional<pll> crt(ll b1, ll m1, ll b2, ll m2);
vector<int> mobius_sieve(int n);
vector<pair<ll, int>> factorize(ll n);
ull kth_root_floor(ull a, ull k);
int jacobi(ll a, ll n);

// calls f(q, l, r) for each maximal block [l, r] of i in [1, n] with floor(n / i) = q, in increasing l (so decreasing
// q); there are at most 2 sqrt(n) blocks, and the q are exactly the distinct values of floor(n / i), O(sqrt(n))
template <class F>
void floor_blocks(ll n, F f) {
    for (ll l = 1, r; l <= n; l = r + 1) {
        ll q = n / l;
        r = n / q;
        f(q, l, r);
    }
}

// number of primes <= n (Lucy_Hedgehog), n up to ~1e13 (1e11 in 0.1 s, 1e12 in 1 s, 1e13 in 5 s), O(n^(3/4)) time
// and O(sqrt n) memory
// lo[i] and hi[i] count the numbers in [2, i] and [2, n / i] that survive sieving by the primes so far
ll count_primes(ll n) {
    if (n < 2) return 0;
    ll r = isqrt(n);
    vector<ll> lo(r + 1), hi(r + 1);
    for (ll i = 1; i <= r; i++) {
        lo[i] = i - 1;
        hi[i] = n / i - 1;
    }
    for (ll p = 2; p <= r; p++) {
        if (lo[p] == lo[p - 1]) continue;  // p is not prime
        ll before = lo[p - 1], sq = p * p, top = min(r, n / sq);
        for (ll i = 1; i <= top; i++) hi[i] -= (i * p <= r ? hi[i * p] : lo[n / (i * p)]) - before;
        for (ll i = r; i >= sq; i--) lo[i] -= lo[i / p] - before;
    }
    return hi[1];
}

// sums of p^d over the primes p <= v, for d = 0..D (D <= 3) and every v = n / i, all in one pass of Lucy's sieve:
// g_d(v) starts as the sum of x^d over x in [2, v], and each prime p <= sqrt(n) removes the x whose smallest prime
// factor is p: g_d(v) -= p^d (g_d(v / p) - g_d(p - 1)) for v >= p^2; T is ll or i128 for exact sums (the sum of the
// primes <= n is about n^2 / (2 ln n), so ll is exact up to n ~ 4e9, i128 far beyond) or a ModInt
// O(D n^(3/4) / log n) time, n up to ~1e12 (D = 1 at 1e12 in ~2 s); count_primes above is the same sieve for counts
//   PrimeSums<T>(n, D)   tables for every v = n / i
//   operator()(v, d)     sum of p^d over the primes p <= v, for v = n / i or v <= sqrt(n), O(1)
// memory: 2 (D + 1) sqrt(n) T
template <class T>
struct PrimeSums {
    ll n, r;
    int W;
    vector<T> lo, hi;  // lo[v * W + d] for v <= r, hi[i * W + d] for v = n / i, i <= r

    static T power_sum(ll v, int d) {  // sum of x^d over x in [1, v], factors divided exactly before converting
        ll a = v, b = v + 1, c = 2 * v + 1;
        if (d == 0) return T(v);
        (a % 2 ? b : a) /= 2;  // a b = v (v + 1) / 2
        if (d == 1) return T(a) * T(b);
        if (d == 3) return T(a) * T(b) * T(a) * T(b);
        (a % 3 == 0 ? a : b % 3 == 0 ? b : c) /= 3;  // a b c = v (v + 1) (2v + 1) / 6
        return T(a) * T(b) * T(c);
    }

    PrimeSums(ll n, int D): n(n), r(isqrt(n)), W(D + 1), lo((r + 1) * W), hi((r + 1) * W) {
        for (ll v = 1; v <= r; v++) {
            for (int d = 0; d < W; d++) {
                lo[v * W + d] = power_sum(v, d) - T(1);
                hi[v * W + d] = power_sum(n / v, d) - T(1);
            }
        }
        vector<char> comp(r + 1);
        vector<T> pw(W);
        for (ll p = 2; p <= r; p++) {
            if (comp[p]) continue;
            for (ll q = p * p; q <= r; q += p) comp[q] = 1;
            for (int d = 0; d < W; d++) pw[d] = d ? pw[d - 1] * T(p) : T(1);
            const T *sp = &lo[(p - 1) * W];  // the primes < p
            for (ll i = 1, top = min(r, n / (p * p)); i <= top; i++) {
                ll ip = i * p;
                const T *src = ip <= r ? &hi[ip * W] : &lo[n / ip * W];
                for (int d = 0; d < W; d++) hi[i * W + d] -= pw[d] * (src[d] - sp[d]);
            }
            for (ll v = r; v >= p * p; v--) {
                const T *src = &lo[v / p * W];
                for (int d = 0; d < W; d++) lo[v * W + d] -= pw[d] * (src[d] - sp[d]);
            }
        }
    }

    T operator()(ll v, int d = 0) const {
        if (v < 2) return T(0);
        return v <= r ? lo[v * W + d] : hi[n / v * W + d];
    }
};

// sums of p^d (d = 0 counts, d = 1 sums) over the primes p <= v with p = a (mod m), for every residue a and every
// v = n / i: Lucy's sieve with one slot per residue, where removing the x = p y with smallest prime factor p moves
// the class s of y to the class p s (mod m), so primes dividing m need no special case; T as in PrimeSums
// O(m n^(3/4) / log n) time, n up to ~1e11 for small m
//   PrimeResidueSums<T>(n, m, d)   tables for every v = n / i
//   operator()(v, a)               sum of p^d over the primes p <= v with p = a (mod m), for v = n / i or v <= sqrt(n)
// memory: 2 m sqrt(n) T
template <class T>
struct PrimeResidueSums {
    ll n, r, m;
    vector<T> lo, hi;  // lo[v * m + a] for v <= r, hi[i * m + a] for v = n / i, i <= r

    PrimeResidueSums(ll n, ll m, int d): n(n), r(isqrt(n)), m(m), lo((r + 1) * m), hi((r + 1) * m) {
        auto init = [&](ll v, T *g) {  // sum of x^d over x in [2, v], by class
            for (ll a = 0; a < m; a++) {
                ll first = a ? a : m;  // smallest x >= 1 in the class
                if (v < first) continue;
                ll K = (v - first) / m + 1, t1 = K, t2 = K - 1;  // K terms x = first + m t, t < K
                (t1 % 2 ? t2 : t1) /= 2;                           // t1 t2 = K (K - 1) / 2
                g[a] = d ? T(K) * T(first) + T(m) * T(t1) * T(t2) : T(K);
            }
            g[1 % m] -= T(1);
        };
        for (ll v = 1; v <= r; v++) init(v, &lo[v * m]), init(n / v, &hi[v * m]);
        vector<char> comp(r + 1);
        vector<ll> to(m);
        for (ll p = 2; p <= r; p++) {
            if (comp[p]) continue;
            for (ll q = p * p; q <= r; q += p) comp[q] = 1;
            for (ll s = 0; s < m; s++) to[s] = p % m * s % m;
            T w = d ? T(p) : T(1);
            const T *sp = &lo[(p - 1) * m];
            for (ll i = 1, top = min(r, n / (p * p)); i <= top; i++) {
                ll ip = i * p;
                const T *src = ip <= r ? &hi[ip * m] : &lo[n / ip * m];
                for (ll s = 0; s < m; s++) hi[i * m + to[s]] -= w * (src[s] - sp[s]);
            }
            for (ll v = r; v >= p * p; v--) {
                const T *src = &lo[v / p * m];
                for (ll s = 0; s < m; s++) lo[v * m + to[s]] -= w * (src[s] - sp[s]);
            }
        }
    }

    T operator()(ll v, ll a) const {
        if (v < 2) return T(0);
        return v <= r ? lo[v * m + a] : hi[n / v * m + a];
    }
};

// sum of phi(i) for i in [1, n] mod mod, n up to about 1e11, O(n^(2/3)) time and memory
// S(x) = x(x + 1) / 2 - sum over d in [2, x] of S(x / d),
// since every pair i <= j <= x has gcd(i, j) = j / d for some d;
// S is sieved up to n^(2/3), and big[i] = S(n / i) above that is filled for decreasing i (n / (i d) = (n / i) / d)
ll totient_sum(ll n, ll mod) {
    if (n < 1) return 0;
    ll lim = max(1LL, (ll)powl(n, 2.0L / 3));
    vector<ll> small(lim + 1), big(n / lim + 1);
    iota(small.begin(), small.end(), 0);
    for (ll p = 2; p <= lim; p++) {
        if (small[p] == p) for (ll j = p; j <= lim; j += p) small[j] -= small[j] / p;  // p is prime
    }
    for (ll i = 1; i <= lim; i++) small[i] = (small[i - 1] + small[i]) % mod;
    for (ll i = n / lim; i >= 1; i--) {
        ll x = n / i;
        if (x <= lim) continue;
        ll res = (x % 2 ? x % mod * ((x + 1) / 2 % mod) : x / 2 % mod * ((x + 1) % mod)) % mod;
        for (ll d = 2, e; d <= x; d = e + 1) {  // x / d is the same for all d' in [d, e]
            ll q = x / d;
            e = x / q;
            res = (res - (e - d + 1) % mod * (q <= lim ? small[q] : big[i * d])) % mod;
        }
        big[i] = (res + mod) % mod;
    }
    return n <= lim ? small[n] : big[1];
}

// Du's sieve: prefix sums S(x) = f(1) + ... + f(x) of an arithmetic function f at every x = n / i, n up to ~1e11, from
// a g with g(1) = 1 such that the prefix sums G of g and H of the Dirichlet convolution f * g are easy:
// S(x) = H(x) - sum over d in [2, x] of g(d) S(x / d), in blocks of equal x / d; S(n / i) is filled for decreasing i,
// since (n / i) / d = n / (i d); small[x] = S(x) for x <= K comes from a sieve of f (K ~ n^(2/3) is fastest)
// T is ll or a modular type; O(n / sqrt(K)), so O(n^(2/3)) for K = n^(2/3)
//   DuSieve(n, small, G, H)   S at every n / i; G(x) and H(x) are the prefix sums of g and f * g over [1, x]
//   operator()(x)             S(x), for x <= K or x = n / i for some i, O(1)
// memory: K + n / (K + 1) + 2 T
template <class T>
struct DuSieve {
    ll n, K;
    vector<T> small, big;  // big[i] = S(n / i) for n / i > K

    template <class G, class H>
    DuSieve(ll n, vector<T> sm, G g, H h): n(n), K(sm.size() - 1), small(move(sm)), big(n / (K + 1) + 1) {
        for (ll i = n / (K + 1); i >= 1; i--) {
            ll x = n / i;
            T s = h(x);
            for (ll d = 2, e; d <= x; d = e + 1) {
                ll q = x / d;
                e = x / q;
                s -= (g(e) - g(d - 1)) * (q <= K ? small[q] : big[i * d]);
            }
            big[i] = s;
        }
    }

    T operator()(ll x) const { return x <= K ? small[x] : big[n / x]; }
};

// Mertens function M(x) = sum of mu(i) for i in [1, x] at every x = n / i, n up to ~1e11, as a DuSieve (mertens(n)(n)
// is M(n)); mu * 1 is 1 at 1 and 0 elsewhere, so G(x) = x and H(x) = 1; uses mobius_sieve, DuSieve, O(n^(2/3))
DuSieve<ll> mertens(ll n) {
    ll K = max(1LL, min(n, (ll)powl((ld)n, 2.0L / 3)));
    vector<int> mu = mobius_sieve(K);
    vector<ll> sm(K + 1);
    for (ll i = 1; i <= K; i++) sm[i] = sm[i - 1] + mu[i];
    return DuSieve<ll>(n, sm, [](ll x) { return x; }, [](ll) { return 1LL; });
}

// sum of a multiplicative f over [1, n] mod mod (Min_25 sieve), n up to ~1e12 (1e13 takes ~30 s); mod need not be
// prime, only below ~3e9 so products fit in 64 bits; f(p) on primes must be the polynomial coef[0] + coef[1] p +
// coef[2] p^2 + coef[3] p^3 (at most 4 terms), and fpe(p, e) gives f(p^e) already reduced mod mod
// first g_d[v] = sum of p^d over primes p <= v for every v = n / i (Lucy's sieve, all d in one pass), then the sum over
// composites by recursion on the smallest prime factor, O(n^(3/4) / log n); v = n / i is stored at index i if i <= sq
// and at v otherwise, so lookups need no division (or one exact double division), and % mod is a Barrett reduction
template <class F>
ll multiplicative_sum(ll n, const vector<ll> &coef, F fpe, ll mod) {
    ll sq = isqrt(n);
    int nc = coef.size();
    ull M = mod, im = ~0ULL / M;
    auto red = [&](ull x) -> ull {  // x mod M for x < 2^63
        ull r = x - (ull)((u128)x * im >> 64) * M;
        return r >= M ? r - M : r;
    };
    auto sub = [&](ull x, ull y) { return x >= y ? x - y : x + M - y; };
    auto power_sum = [&](ull v, int d) -> ull {  // sum of i^d for i in [1, v] mod M
        ull a = v, b = v + 1, c = 2 * v + 1;
        (a % 2 ? b : a) /= 2;  // a b = v (v + 1) / 2
        if (d == 0) return v % M;
        ull t = red(a % M * (b % M));
        if (d == 1) return t;
        if (d == 3) return red(t * t);
        (a % 3 == 0 ? a : b % 3 == 0 ? b : c) /= 3;  // a b c = v (v + 1) (2v + 1) / 6
        return red(red(a % M * (b % M)) * (c % M));
    };
    // gs[v * nc + d] for small v <= sq, gl[i * nc + d] for large v = n / i, i <= sq: sum of p^d over primes p in [2, v]
    vector<ull> gs((sq + 1) * nc), gl((sq + 1) * nc), pw(nc), sp(nc);
    for (ll v = 1; v <= sq; v++) {
        for (int d = 0; d < nc; d++) {
            gs[v * nc + d] = sub(power_sum(v, d), 1);
            gl[v * nc + d] = sub(power_sum(n / v, d), 1);
        }
    }
    vector<ll> primes;
    vector<char> comp(sq + 1);
    for (ll p = 2; p <= sq; p++) {
        if (comp[p]) continue;
        primes.push_back(p);
        for (ll q = p * p; q <= sq; q += p) comp[q] = 1;
        for (int d = 0; d < nc; d++) {
            pw[d] = d ? red(pw[d - 1] * (p % M)) : 1;
            sp[d] = gs[(p - 1) * nc + d];  // sum over primes < p
        }
        for (ll i = 1, lim = min(sq, n / (p * p)); i <= lim; i++) {
            ll ip = i * p;
            const ull *src = ip <= sq ? &gl[ip * nc] : &gs[(ll)((double)n / ip) * nc];
            for (int d = 0; d < nc; d++) gl[i * nc + d] = sub(gl[i * nc + d], red(pw[d] * sub(src[d], sp[d])));
        }
        for (ll v = sq; v >= p * p; v--) {
            const ull *src = &gs[v / p * nc];
            for (int d = 0; d < nc; d++) gs[v * nc + d] = sub(gs[v * nc + d], red(pw[d] * sub(src[d], sp[d])));
        }
    }
    vector<ull> cm(nc), Gs(sq + 1), Gl(sq + 1);  // G = sum of f(p) over primes p <= v
    for (int d = 0; d < nc; d++) cm[d] = (coef[d] % mod + mod) % mod;
    for (ll v = 1; v <= sq; v++) {
        for (int d = 0; d < nc; d++) {
            Gs[v] = red(Gs[v] + cm[d] * gs[v * nc + d]);
            Gl[v] = red(Gl[v] + cm[d] * gl[v * nc + d]);
        }
    }
    int P = primes.size();
    auto G = [&](ll v, ll x) { return x <= sq ? Gl[x] : Gs[v]; };  // G at v = n / x, no division
    // S(v, x, j) = sum of f(m) over 2 <= m <= v = n / x whose smallest prime factor is >= primes[j]; a child with no
    // composite left (next prime squared > w) is a difference of G, so it is not called
    auto S = [&](auto &self, ll v, ll x, int j) -> ull {
        ull res = sub(G(v, x), j ? Gs[primes[j - 1]] : 0);  // the primes in [primes[j], v]
        for (int i = j; i < P && primes[i] * primes[i] <= v; i++) {
            ll p = primes[i], w = v / p, xe = x * p;  // w = v / p^e, xe = x p^e
            for (int e = 1; w >= p; e++, w /= p, xe *= p) {
                bool leaf = i + 1 == P || primes[i + 1] * primes[i + 1] > w;
                ull rest = leaf ? sub(G(w, xe), Gs[p]) : self(self, w, xe, i + 1);
                res = red(res + red(fpe(p, e) * rest) + fpe(p, e + 1));
            }
        }
        return res;
    };
    return (S(S, n, 1, 0) + 1) % M;
}

// sum of a multiplicative f over [1, n] by the powerful number trick: pick a multiplicative g with g(p) = f(p) whose
// prefix sums G(x) are easy; then h = f / g (Dirichlet) has h(p) = 0, so h lives on the powerful numbers m (every
// prime exponent >= 2, about 2.2 sqrt(n) of them up to n), and the answer is the sum of h(m) G(n / m);
// h(p^k) = f(p^k) - sum over i < k of h(p^i) g(p^(k - i)), from fpk(p, k) = f(p^k) and gpk(p, k) = g(p^k)
// G is only called at values n / m, so a DuSieve over n works; T is ll or a modular type
// O(sqrt(n)) calls of G plus the primes up to sqrt(n) and their h(p^k)
template <class T, class FP, class GP, class GS>
T powerful_sum(ll n, FP fpk, GP gpk, GS G) {
    ll r = isqrt(n);
    vector<char> comp(r + 1);
    vector<ll> primes;
    vector<vector<T>> h;  // h[j][k] = h(primes[j]^k)
    for (ll p = 2; p <= r; p++) {
        if (comp[p]) continue;
        for (ll q = p * p; q <= r; q += p) comp[q] = 1;
        primes.push_back(p);
        vector<T> hp{T(1), T(0)};
        for (ll k = 2, pk = p * p; pk <= n; k++) {
            T v = fpk(p, k);
            for (int i = 0; i < k; i++) v -= hp[i] * gpk(p, k - i);
            hp.push_back(v);
            if (pk > n / p) break;
            pk *= p;
        }
        h.push_back(hp);
    }
    T ans = 0;
    auto dfs = [&](auto &self, int j, ll m, T hm) -> void {  // m is powerful, with primes below primes[j] only
        ans += hm * G(n / m);
        for (; j < (int)primes.size() && primes[j] * primes[j] <= n / m; j++) {
            ll p = primes[j], pk = p * p;
            for (int k = 2;; k++) {
                self(self, j + 1, m * pk, hm * h[j][k]);
                if (pk > n / m / p) break;
                pk *= p;
            }
        }
    };
    dfs(dfs, 0, 1, T(1));
    return ans;
}

// sum of floor(n / i) for i in [1, n], n up to ~1e18: the lattice points x, y >= 1 with x y <= n, i.e. the sum of
// d(k) for k <= n; walks the convex hull of the points under the hyperbola y = n / x for x up to sqrt(n), with
// the slopes taken from a Stern-Brocot stack, then adds the columns below y = cbrt(n) one at a time and doubles by
// symmetry (min_25's algorithm), O(n^(1/3) log n); uses isqrt, kth_root_floor
u128 divisor_summatory(ll n) {
    if (n < 1) return 0;
    auto out = [n](ll x, ll y) { return (i128)x * y > n; };
    auto cut = [n](ll x, ll dx, ll dy) { return (i128)x * x * dy >= (i128)n * dx; };
    ll sn = isqrt(n), cn = kth_root_floor(n, 3), x = n / sn, y = n / x + 1;
    u128 res = 0;
    vector<pll> st{{1, 0}, {1, 1}};
    while (true) {
        auto [lx, ly] = st.back();
        st.pop_back();
        while (out(x + lx, y - ly)) {
            res += (u128)x * ly + (u128)(ly + 1) * (lx - 1) / 2;
            x += lx, y -= ly;
        }
        if (y <= cn) break;
        ll rx = lx, ry = ly;
        while (true) {
            tie(lx, ly) = st.back();
            if (out(x + lx, y - ly)) break;
            rx = lx, ry = ly;
            st.pop_back();
        }
        while (true) {
            ll mx = lx + rx, my = ly + ry;
            if (out(x + mx, y - my)) {
                st.push_back({lx = mx, ly = my});
            } else {
                if (cut(x + mx, lx, ly)) break;
                rx = mx, ry = my;
            }
        }
    }
    for (y--; y > 0; y--) res += n / y;
    return res * 2 - (u128)sn * sn;
}

// a gcd of the Gaussian integers x = x.first + x.second i and y (unique up to the units 1, i, -1, -i); Euclid with the
// quotient rounded to the nearest Gaussian integer, so the remainder's norm at most halves;
// components up to ~1e18, O(log)
pll gaussian_gcd(pll x, pll y) {
    auto rdiv = [](i128 a, i128 b) {  // nearest integer to a / b for b > 0
        i128 t = 2 * a + b, q = t / (2 * b);
        return t % (2 * b) && t < 0 ? q - 1 : q;
    };
    while (y.first || y.second) {
        i128 n = (i128)y.first * y.first + (i128)y.second * y.second;
        i128 re = rdiv((i128)x.first * y.first + (i128)x.second * y.second, n);  // x * conj(y) / n
        i128 im = rdiv((i128)x.second * y.first - (i128)x.first * y.second, n);
        pll r((ll)(x.first - (re * y.first - im * y.second)), (ll)(x.second - (re * y.second + im * y.first)));
        x = y;
        y = r;
    }
    return x;
}

// all pairs (a, b) of integers >= 0 with a^2 + b^2 = n, sorted, n up to ~1e18; uses factorize (number_theory.cpp)
// and gaussian_gcd above
// a + bi runs over products of (1 + i)^e2, q^(e / 2) for each prime q = 3 mod 4 (none if e is odd) and, for each prime
// p = 1 mod 4, pi^t conj(pi)^(e - t) with pi = gcd(p, x + i), x^2 = -1 mod p;
// then over the 4 units, O(n^(1/4) + answers)
vector<pll> two_square_sum(ll n) {
    if (n == 0) return {{0, 0}};
    auto mul = [](pll x, pll y) {
        return pll((ll)((i128)x.first * y.first - (i128)x.second * y.second),
                   (ll)((i128)x.first * y.second + (i128)x.second * y.first));
    };
    vector<pll> cur{{1, 0}};
    for (auto [p, e] : factorize(n)) {
        if (p % 4 == 3 && e % 2) return {};
        if (p % 4 != 1) {
            pll z = p == 2 ? pll(1, 1) : pll(p, 0);
            for (int t = 0; t < (p == 2 ? e : e / 2); t++) for (pll &c : cur) c = mul(c, z);
            continue;
        }
        ll c = 2;
        while (pow_mod(c, (p - 1) / 2, p) != p - 1) c++;  // c is a non-residue, so c^((p - 1) / 4) squares to -1
        pll g = gaussian_gcd({p, 0}, {pow_mod(c, (p - 1) / 4, p), 1}), h(g.first, -g.second);
        vector<pll> pg(e + 1, {1, 0}), ph(e + 1, {1, 0}), nxt;
        for (int t = 1; t <= e; t++) pg[t] = mul(pg[t - 1], g), ph[t] = mul(ph[t - 1], h);
        for (pll z : cur) for (int t = 0; t <= e; t++) nxt.push_back(mul(z, mul(pg[t], ph[e - t])));
        cur = nxt;
    }
    vector<pll> res;
    for (pll z : cur) {
        for (int u = 0; u < 4; u++, z = pll(-z.second, z.first)) if (z.first >= 0 && z.second >= 0) res.push_back(z);
    }
    sort(res.begin(), res.end());
    res.erase(unique(res.begin(), res.end()), res.end());
    return res;
}

// r2(n) = number of (x, y) in Z^2 with x^2 + y^2 = n, n >= 1: 4 times the product of (e + 1) over the primes
// p = 1 (mod 4) with exponent e, or 0 if some p = 3 (mod 4) has an odd exponent; uses factorize, O(n^(1/4) log n)
ll r2(ll n) {
    ll res = 4;
    for (auto [p, e] : factorize(n)) {
        if (p % 4 == 1) res *= e + 1;
        if (p % 4 == 3 && e % 2) return 0;
    }
    return res;
}

// number of integer points (x, y) with x^2 + y^2 <= n, n up to ~1e18, O(sqrt(n)): one column of 2y + 1 points per x,
// with y = floor(sqrt(n - x^2)) moving down; this is 1 + sum of r2(i) for i in [1, n]
ll lattice_circle(ll n) {
    if (n < 0) return 0;
    ll ans = 0, y = isqrt(n);
    for (ll x = 0; x * x <= n; x++) {
        while (x * x + y * y > n) y--;
        ans += (x ? 2 : 1) * (2 * y + 1);
    }
    return ans;
}

// all roots in [0, p^k) of the polynomial f (coefficients from x^0 up) mod p^k, p prime, k >= 1, sorted: the roots
// mod p by brute force, then each root r mod p^j lifts to r + t p^j: the single t = -(f(r) / p^j) / f'(r) (mod p) if
// f'(r) != 0 (mod p) (Hensel), every t if f'(r) = 0 (mod p) and f(r) = 0 (mod p^(j + 1)), else none;
// p^k must fit in ll, O(p d + k R p d) for degree d, where R is the most roots at any level (R d k if all simple)
vector<ll> hensel_roots(vector<ll> f, ll p, int k) {
    ll M = 1;
    for (int i = 0; i < k; i++) M *= p;
    for (ll &c : f) c = (c % M + M) % M;
    vector<ll> df;
    for (size_t i = 1; i < f.size(); i++) df.push_back((ll)((i128)f[i] * i % M));
    auto eval = [](const vector<ll> &g, ll x, ll mod) {
        i128 r = 0;
        for (int i = (int)g.size() - 1; i >= 0; i--) r = (r * x + g[i]) % mod;
        return (ll)r;
    };
    vector<ll> roots;
    for (ll x = 0; x < p; x++) if (eval(f, x, p) == 0) roots.push_back(x);
    for (ll pj = p, j = 1; j < k; j++, pj *= p) {
        vector<ll> next;
        for (ll r : roots) {
            ll d = eval(df, r, p), v = eval(f, r, pj * p) / pj;  // f(r) / p^j mod p
            if (d) next.push_back(r + (p - v) % p * modinv(d, p) % p * pj);
            else if (v == 0) for (ll t = 0; t < p; t++) next.push_back(r + t * pj);
        }
        roots = next;
    }
    sort(roots.begin(), roots.end());
    return roots;
}

// all (x, y) with x, y >= 0 and x^2 + d y^2 = m, sorted, for d >= 1, m >= 1 up to ~1e18: for each g with g^2 | m,
// the primitive solutions (gcd(x, y) = 1) of m' = m / g^2 come from the square roots r of -d mod m' with r <= m' / 2,
// at most one each (Cornacchia: Euclid on m' and r until the remainder x is below sqrt(m'), then y^2 = (m' - x^2) / d);
// the roots come from each prime power of m' (Tonelli-Shanks and Newton's lifting, or hensel_roots when p | 2d, so
// d must stay small there) joined by CRT; uses factorize, crt, jacobi, isqrt (number_theory.cpp), hensel_roots above
// O(m^(1/4) log m + roots log m) expected, where roots (2^(number of primes of m) or so) can be large
vector<pll> cornacchia(ll d, ll m) {
    auto sqrt_mod = [](ll a, ll p) {  // a square root of a quadratic residue a mod an odd prime p
        ll q = p - 1, z = 2;
        int s = 0;
        while (q % 2 == 0) q /= 2, s++;
        while (jacobi(z, p) != -1) z++;
        ll c = pow_mod(z, q, p), t = pow_mod(a, q, p), x = pow_mod(a, (q + 1) / 2, p);
        while (t != 1) {
            int i = 0;
            for (ll u = t; u != 1; u = mul_mod(u, u, p)) i++;
            ll b = c;
            for (int j = 0; j < s - i - 1; j++) b = mul_mod(b, b, p);
            s = i, c = mul_mod(b, b, p), t = mul_mod(t, c, p), x = mul_mod(x, b, p);
        }
        return x;
    };
    auto fm = factorize(m);
    vector<pll> res;
    auto solve = [&](ll g, const vector<pair<ll, int>> &f) {  // primitive solutions of m' = prod of f, times g
        ll mm = 1;
        for (auto [p, e] : f) for (int i = 0; i < e; i++) mm *= p;
        if (mm == 1) {
            res.push_back({g, 0});
            if (d == 1) res.push_back({0, g});
            return;
        }
        vector<pll> roots{{0, 1}};  // {root, modulus} so far
        for (auto [p, e] : f) {
            if (!e) continue;
            ll pe = 1;
            for (int i = 0; i < e; i++) pe *= p;
            vector<ll> rs;
            if (p != 2 && d % p) {
                if (jacobi(-d % p + p, p) != 1) return;
                ll x = sqrt_mod((p - d % p) % p, p);
                for (int it = 0; it < 7; it++) {  // Newton: x -= (x^2 + d) / (2x) mod pe, precision doubles each time
                    ll num = (ll)(((i128)mul_mod(x, x, pe) + d % pe) % pe);
                    x = (ll)(((x - (i128)mul_mod(num, modinv(2 * (i128)x % pe, pe), pe)) % pe + pe) % pe);
                }
                rs = {x, pe - x};
            } else {
                rs = hensel_roots({d % pe, 0, 1}, p, e);
            }
            vector<pll> next;
            for (auto [r0, m0] : roots) for (ll x : rs) next.push_back(*crt(r0, m0, x, pe));
            roots = next;
        }
        for (auto [r, mod] : roots) {
            if (r > mm / 2) continue;
            ll a = mm, b = r;
            while ((i128)b * b >= mm) a %= b, swap(a, b);
            ll rest = mm - b * b;
            if (rest % d) continue;
            ll y = isqrt(rest / d);
            if (y * y != rest / d || gcd(b, y) != 1) continue;
            res.push_back({g * b, g * y});
            if (d == 1) res.push_back({g * y, g * b});  // Cornacchia gives x > y; for d = 1 the swap solves too
        }
    };
    auto dfs = [&](auto &self, size_t i, ll g, vector<pair<ll, int>> &f) -> void {  // choose g^2 | m
        if (i == fm.size()) return solve(g, f);
        auto [p, e] = fm[i];
        for (int k = 0; 2 * k <= e; k++, g *= p) {
            f.push_back({p, e - 2 * k});
            self(self, i + 1, g, f);
            f.pop_back();
        }
    };
    vector<pair<ll, int>> f;
    dfs(dfs, 0, 1, f);
    sort(res.begin(), res.end());
    res.erase(unique(res.begin(), res.end()), res.end());
    return res;
}

// number of (x, y) in Z^2 with x^2 + x y + y^2 = n, n >= 1 (norms of Eisenstein integers): 6 times the product of
// (e + 1) over the primes p = 1 (mod 3) with exponent e, or 0 if some p = 2 (mod 3) has an odd exponent;
// uses factorize, O(n^(1/4) log n)
ll r_eisenstein(ll n) {
    ll res = 6;
    for (auto [p, e] : factorize(n)) {
        if (p % 3 == 1) res *= e + 1;
        if (p % 3 == 2 && e % 2) return 0;
    }
    return res;
}

// calls f(a, b, c) for every Pythagorean triple a^2 + b^2 = c^2 with 0 < a < b and c <= n, or only the primitive ones
// (gcd(a, b) = 1); Euclid's formula {m^2 - k^2, 2 m k, m^2 + k^2} for m > k > 0 coprime of opposite parity gives
// every primitive triple once, and all triples are their multiples; for a perimeter bound P use n = P / 2 and skip
// a + b + c > P; O(n log n) plus the calls
template <class F>
void pythagorean_triples(ll n, bool primitive, F f) {
    for (ll m = 2; m * m + 1 <= n; m++) {
        for (ll k = m % 2 + 1; k < m && m * m + k * k <= n; k += 2) {
            if (gcd(m, k) != 1) continue;
            ll a = m * m - k * k, b = 2 * m * k, c = m * m + k * k;
            if (a > b) swap(a, b);
            for (ll t = 1; t * c <= n; t++) {
                f(t * a, t * b, t * c);
                if (primitive) break;
            }
        }
    }
}

// continued fraction of sqrt(D) for D >= 1: {a0, period} with sqrt(D) = [a0; period, period, ...], period empty if D
// is a perfect square; m, d, a follow m' = d a - m, d' = (D - m'^2) / d, a' = (a0 + m') / d' until a' = 2 a0,
// O(period), and the period has length O(sqrt(D) log D)
pair<ll, vector<ll>> sqrt_cf(ll D) {
    ll a0 = isqrt(D);
    vector<ll> period;
    if (a0 * a0 == D) return {a0, period};
    for (ll m = 0, d = 1, a = a0; a != 2 * a0;) {
        m = d * a - m;
        d = (D - m * m) / d;
        a = (a0 + m) / d;
        period.push_back(a);
    }
    return {a0, period};
}

// fundamental (smallest positive) solution of x^2 - D y^2 = 1 for D >= 2 not a perfect square: the convergent p / q of
// sqrt(D) at index L - 1 if the period length L is even, 2L - 1 if it is odd; sign = -1 solves x^2 - D y^2 = -1
// instead, which has a solution iff L is odd ({0, 0} if not); every positive solution of x^2 - D y^2 = 1 is
// x + y sqrt(D) = (x1 + y1 sqrt(D))^k for k >= 1, the next one is {x x1 + D y y1, x y1 + y x1}
// x can have about sqrt(D) digits: T = __int128 holds every D <= 1000, use BigInt (big_integer.cpp) above that,
// O(period)
template <class T = i128>
pair<T, T> pell(ll D, int sign = 1) {
    auto [a0, per] = sqrt_cf(D);
    int L = per.size();
    if (sign == -1 && L % 2 == 0) return {T(0), T(0)};
    int k = sign == -1 || L % 2 == 0 ? L - 1 : 2 * L - 1;
    T p0 = 1, q0 = 0, p1 = a0, q1 = 1;  // convergents i - 1 and i
    for (int i = 1; i <= k; i++) {
        T a = per[(i - 1) % L], p2 = a * p1 + p0, q2 = a * q1 + q0;
        p0 = p1, q0 = q1, p1 = p2, q1 = q2;
    }
    return {p1, q1};
}

// all solutions of x^2 - D y^2 = N with x, y >= 0 and x <= limit, sorted, for D >= 2 not a perfect square, N != 0
// (Lagrange-Matthews-Mollin): for each f with f^2 | N and m = N / f^2, each z in (-|m| / 2, |m| / 2] with
// z^2 = D (mod |m|) runs the continued fraction of (z + sqrt(D)) / |m| until some Q_i = +-1, whose previous convergent
// {r, s} has r^2 - D s^2 = +-m; +m gives the class representative {f r, f s}, -m needs a solution of the -1 equation;
// every solution is +-(r +- s sqrt(D)) (x1 + y1 sqrt(D))^k for k >= 0 and one representative, so each of those
// sequences is walked until |x| passes limit and grows (|x| is convex in k)
// O(sqrt|N| + |N| log D + period * (number of z) + number of solutions); everything below about
// max(limit, x1 sqrt|N|) * x1 * sqrt(D) must fit in __int128, with {x1, y1} = pell(D)
vector<pll> pell_general(ll D, ll N, ll limit) {
    auto [x1, y1] = pell(D);
    auto [t, u] = pell(D, -1);
    ll s0 = isqrt(D), an = N < 0 ? -N : N;
    auto fdiv = [](ll a, ll b) { return a / b - ((a % b != 0) && ((a < 0) != (b < 0))); };
    vector<pair<i128, i128>> reps;
    for (ll f = 1; f * f <= an; f++) {
        if (N % (f * f)) continue;
        ll m = N / (f * f), am = m < 0 ? -m : m;
        for (ll z = -((am - 1) / 2); z <= am / 2; z++) {
            if (((i128)z * z - D) % am) continue;
            ll P = z, Q = am;
            i128 G0 = -z, G1 = am, B0 = 1, B1 = 0;  // G_{i - 2}, G_{i - 1}, B_{i - 2}, B_{i - 1}
            set<pll> seen;
            while (seen.insert({P, Q}).second) {
                ll a = Q > 0 ? fdiv(P + s0, Q) : -(fdiv(P + s0, -Q) + 1);  // floor((P + sqrt(D)) / Q)
                i128 G2 = a * G1 + G0, B2 = a * B1 + B0;
                G0 = G1, G1 = G2, B0 = B1, B1 = B2;
                P = a * Q - P;
                Q = (D - (i128)P * P) / Q;
                if (Q == 1 || Q == -1) {
                    i128 r = G1, s = B1, v = r * r - D * s * s;
                    if (v == m) reps.push_back({f * r, f * s});
                    else if (v == -m && t != 0) reps.push_back({f * (r * t + s * D * u), f * (r * u + s * t)});
                    break;
                }
            }
        }
    }
    set<pll> res;
    for (auto [r, s] : reps) {
        for (i128 sg : {1, -1}) {
            i128 x = r, y = sg * s, prev = -1;
            while (true) {
                i128 ax = x < 0 ? -x : x;
                if (ax <= limit) res.insert({(ll)ax, (ll)(y < 0 ? -y : y)});
                else if (prev >= 0 && ax > prev) break;
                prev = ax;
                i128 nx = x * x1 + D * y * y1, ny = x * y1 + y * x1;
                x = nx, y = ny;
            }
        }
    }
    return vector<pll>(res.begin(), res.end());
}

// Stern-Brocot tree of the positive fractions: path from 1/1 to the coprime a/b as runs {'L' or 'R', length}, O(log)
// (the continued fraction of a/b, with its last term decreased by 1)
vector<pair<char, ll>> sb_path(ll a, ll b) {
    vector<pair<char, ll>> path;
    for (char c = 'R'; b; c ^= 'L' ^ 'R') {
        ll q = a / b, r = a % b;
        if (!r) q--;
        if (q) path.push_back({c, q});
        a = b;
        b = r;
    }
    return path;
}

// follows path from 1/1 in the Stern-Brocot tree: returns {p, q, r, s}, where the node reached is (p + r) / (q + s)
// and its descendants are exactly the fractions strictly between p/q and r/s (0/1 and 1/0 stand for 0 and infinity)
array<ll, 4> sb_bounds(const vector<pair<char, ll>> &path) {
    array<ll, 4> t{0, 1, 1, 0};
    for (auto [c, k] : path) {
        if (c == 'R') t[0] += k * t[2], t[1] += k * t[3];
        else t[2] += k * t[0], t[3] += k * t[1];
    }
    return t;
}

// lowest common ancestor of a/b and c/d in the Stern-Brocot tree (longest common prefix of the paths), O(log)
pll sb_lca(ll a, ll b, ll c, ll d) {
    vector<pair<char, ll>> p = sb_path(a, b), q = sb_path(c, d), r;
    for (size_t i = 0; i < min(p.size(), q.size()) && p[i].first == q[i].first; i++) {
        r.push_back({p[i].first, min(p[i].second, q[i].second)});
        if (p[i].second != q[i].second) break;
    }
    array<ll, 4> t = sb_bounds(r);
    return {t[0] + t[2], t[1] + t[3]};
}

// ancestor of a/b at depth k in the Stern-Brocot tree (1/1 has depth 0), {-1, -1} if a/b is shallower, O(log)
pll sb_ancestor(ll k, ll a, ll b) {
    vector<pair<char, ll>> r;
    for (auto [c, len] : sb_path(a, b)) {
        if (!k) break;
        r.push_back({c, min(k, len)});
        k -= r.back().second;
    }
    if (k) return {-1, -1};
    array<ll, 4> t = sb_bounds(r);
    return {t[0] + t[2], t[1] + t[3]};
}

// best approximations of x/y (x, y >= 1) by fractions with numerator and denominator in [1, n]: returns {p, q, r, s},
// p/q the largest <= x/y (0/1 if none) and r/s the smallest >= x/y (1/0 if none); walks down the Stern-Brocot tree
// toward x/y one run at a time, each run as long as it stays on its side of x/y and within n, O(log)
array<ll, 4> rational_approx(ll n, ll x, ll y) {
    ll g = gcd(x, y), a = 0, b = 1, c = 1, d = 0;  // invariant a/b <= x/y <= c/d
    x /= g, y /= g;
    while (true) {
        if (a * y == x * b) return {a, b, a, b};
        if (c * y == x * d) return {c, d, c, d};
        ll k = (x * b - a * y) / (c * y - d * x);  // right run: a/b moves toward x/y
        k = min(k, (n - a) / c);
        if (d) k = min(k, (n - b) / d);
        a += k * c, b += k * d;
        if (a * y == x * b) return {a, b, a, b};
        ll k2 = (c * y - d * x) / (x * b - a * y);  // left run: c/d moves toward x/y
        if (a) k2 = min(k2, (n - c) / a);
        k2 = min(k2, (n - d) / b);
        c += k2 * a, d += k2 * b;
        if (!k && !k2) return {a, b, c, d};
    }
}

// {F(n), F(n + 1)} mod m for n >= 0 (F(0) = 0, F(1) = 1), any m fitting in ll, by fast doubling:
// F(2k) = F(k) (2 F(k + 1) - F(k)) and F(2k + 1) = F(k)^2 + F(k + 1)^2, O(log n)
pll fib(ll n, ll m) {
    if (n == 0) return {0, 1 % m};
    auto [a, b] = fib(n / 2, m);
    ll c = mul_mod(a, (ll)(((2 * (i128)b - a) % m + m) % m), m);
    ll d = (ll)(((i128)mul_mod(a, a, m) + mul_mod(b, b, m)) % m);
    return n % 2 ? pll(d, (ll)(((i128)c + d) % m)) : pll(c, d);
}

// Lucas sequences mod m: {U(n), V(n)} with U(0) = 0, U(1) = 1, V(0) = 2, V(1) = P and X(k) = P X(k - 1) - Q X(k - 2)
// for both (P = 1, Q = -1: Fibonacci and Lucas numbers; U(n) and V(n) / 2 are the coefficients of
// ((P + sqrt(D)) / 2)^n, D = P^2 - 4Q, as in Pell equations); [[P, -Q], [1, 0]]^n is
// [[U(n + 1), -Q U(n)], [U(n), -Q U(n - 1)]] and V(n) = 2 U(n + 1) - P U(n); any m fitting in ll, O(log n)
pll lucas_uv(ll P, ll Q, ll n, ll m) {
    auto norm = [&](i128 x) { return (ll)((x % m + m) % m); };
    using M2 = array<ll, 4>;
    auto mul = [&](const M2 &a, const M2 &b) {
        auto dot = [&](ll x, ll y, ll z, ll w) { return norm((i128)mul_mod(x, y, m) + mul_mod(z, w, m)); };
        return M2{dot(a[0], b[0], a[1], b[2]), dot(a[0], b[1], a[1], b[3]),
                  dot(a[2], b[0], a[3], b[2]), dot(a[2], b[1], a[3], b[3])};
    };
    ll p = norm(P);
    M2 res{1 % m, 0, 0, 1 % m}, b{p, norm(-(i128)Q), 1 % m, 0};
    for (; n; n >>= 1, b = mul(b, b)) if (n & 1) res = mul(res, b);
    return {res[2], norm(2 * (i128)res[0] - mul_mod(p, res[2], m))};
}

// Pisano period pi(m), the period of F(n) mod m, m >= 1: pi(p^e) divides p^(e - 1) pi(p), and pi(p) divides p - 1
// if p = +-1 (mod 5), 2 (p + 1) if p = +-2 (mod 5), with pi(2) = 3 and pi(5) = 20; so start from that multiple, strip
// each prime factor q while c / q is still a period, and take the lcm over the prime powers of m;
// uses factorize, fib, O(m^(1/4) log m + log^3 m) expected
ll pisano(ll m) {
    ll res = 1;
    for (auto [p, e] : factorize(m)) {
        ll pe = 1;
        for (int i = 0; i < e; i++) pe *= p;
        ll c = (p == 2 ? 3 : p == 5 ? 20 : p % 5 == 1 || p % 5 == 4 ? p - 1 : 2 * (p + 1)) * (pe / p);
        for (auto [q, f] : factorize(c)) while (c % q == 0 && fib(c / q, pe) == pll(0, 1 % pe)) c /= q;
        res = lcm(res, c);
    }
    return res;
}

// Zeckendorf representation of n >= 1: the Fibonacci numbers 1, 2, 3, 5, 8, ... (no two consecutive) that sum to n,
// largest first; greedy, O(log n)
vector<ll> zeckendorf(ll n) {
    vector<ll> f{1, 2}, res;
    while (f.back() <= n - f[f.size() - 2]) f.push_back(f.back() + f[f.size() - 2]);
    for (int i = (int)f.size() - 1; i >= 0 && n; i--) if (f[i] <= n) res.push_back(f[i]), n -= f[i];
    return res;
}

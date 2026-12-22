// Contents
//   C_exact                exact nCk without a modulus, O(min(k, n - k)); C(n, k) * k must fit in ll
//   Comb                   factorial tables mod a prime: C(n, k), P(n, k), n!, 1 / n!, 1 / n in O(1) after O(n)
//   C_small_k              nCk mod a prime p > k without tables, O(k), for huge n and small k
//   factorial              exact n! without a modulus (overflows for n > 20), O(n)
//   lucas                  nCk mod a prime p (Lucas), O(p) once per p, then O(log_p n) per call
//   CombAny                nCk mod any m (Granville + CRT), O(m) tables, then O(log n) per query per prime power
//   OrderTree              helper for permutations: which of 0..n-1 are still available
//   perm_to_factoradic     factoradic digits of a permutation of 0..n-1
//   factoradic_to_perm     inverse of perm_to_factoradic, O(n log n)
//   kth_permutation        k-th permutation of 0..n-1 in lexicographic order (0-indexed); k is taken mod n!
//   derangements           derangements (Montmort numbers) d[0..n] mod any mod, O(n)
//   distinct_subsequences  number of distinct non-empty subsequences of a sequence mod mod, O(n log n)
//   multinomial            exact multinomial coefficient (k[0] + k[1] + ...)! / (k[0]! k[1]! ...), O(sum of k)
//   catalan                n-th Catalan number mod a prime, using Comb above, O(1)
//   ballot_paths           monotone lattice paths that stay on or below a diagonal, using Comb above, O(1)
//   strip_paths            monotone lattice paths that stay between two diagonals, using Comb above

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pll = pair<ll, ll>;

// NEEDS: binexp, modinv_p (math/number_theory.cpp)
ll binexp(ll a, ll b, ll mod);
ll modinv_p(ll a, ll p);

// exact nCk without a modulus, O(min(k, n - k)); C(n, k) * k must fit in ll (every step divides exactly)
ll C_exact(ll n, ll k) {
    if (k < 0 || k > n) return 0;
    k = min(k, n - k);
    ll res = 1;
    for (ll i = 1; i <= k; i++) res = res * (n - k + i) / i;  // res = C(n - k + i, i)
    return res;
}

// factorial tables mod a prime mod > n, O(n) to build, then O(1) per call
//   Comb(n, mod)           tables for 0..n
//   C(a, k)                a choose k for 0 <= a <= n, 0 if k < 0 or k > a
//   P(a, k)                a! / (a - k)!, the ordered choices of k of a, 0 if k < 0 or k > a
//   fact(i), inv_fact(i)   i! and 1 / i! for 0 <= i <= n
//   inv(i)                 1 / i for 1 <= i <= n
// memory: 2 (n + 1) ll (16 (n + 1) bytes)
struct Comb {
    ll mod;
    vector<ll> f, fi;  // i! and 1 / i!

    Comb(int n, ll mod): mod(mod), f(n + 1, 1), fi(n + 1, 1) {
        for (int i = 1; i <= n; i++) f[i] = f[i - 1] * i % mod;
        fi[n] = modinv_p(f[n], mod);
        for (int i = n; i > 0; i--) fi[i - 1] = fi[i] * i % mod;
    }

    ll C(ll a, ll k) const { return k < 0 || k > a ? 0 : f[a] * fi[k] % mod * fi[a - k] % mod; }
    ll P(ll a, ll k) const { return k < 0 || k > a ? 0 : f[a] * fi[a - k] % mod; }
    ll fact(int i) const { return f[i]; }
    ll inv_fact(int i) const { return fi[i]; }
    ll inv(int i) const { return fi[i] * f[i - 1] % mod; }
};

// nCk mod a prime p > k without tables (n can be huge, k must be below p), O(k + log p)
ll C_small_k(ll n, ll k, ll p) {
    if (k < 0 || k > n) return 0;
    ll num = 1, den = 1;
    for (ll i = 0; i < k; i++) {
        num = num * ((n - i) % p) % p;
        den = den * ((i + 1) % p) % p;
    }
    return num * modinv_p(den, p) % p;
}

// exact n! without a modulus (overflows for n > 20), O(n)
ll factorial(ll n) {
    if (n == 0) return 1;
    return n * factorial(n - 1);
}

// nCk mod a prime p (Lucas), O(p) once per p, then O(log_p n) per call
ll lucas(ll n, ll k, ll p) {
    static vector<ll> f;
    static ll last = 0;
    if (last != p) {
        last = p;
        f.assign(p, 1);
        for (ll i = 1; i < p; i++) f[i] = f[i - 1] * i % p;
    }
    ll res = 1;
    for (; n || k; n /= p, k /= p) {
        ll a = n % p, b = k % p;
        if (b > a) return 0;
        res = res * f[a] % p * modinv_p(f[b] * f[a - b] % p, p) % p;
    }
    return res;
}

// nCk mod any m >= 1 (Granville + CRT over the prime powers p^e dividing m); m should be small, m^2 must fit in ll
//   CombAny(m)    tables for each p^e, O(m)
//   (n, k)        nCk mod m for any n, k fitting in ll, O(sum over p^e of log_p n + log m)
// memory: one ll per residue mod each prime power dividing m: at most m ll
struct CombAny {
    struct PP { ll p, pe; vector<ll> f; };  // f[i] = product of 1..i without the multiples of p, mod pe
    ll m;
    vector<PP> pps;

    CombAny(ll m): m(m) {
        ll rest = m;
        for (ll p = 2; rest > 1; p++) {
            if (p * p > rest) p = rest;
            if (rest % p) continue;
            ll pe = 1;
            while (rest % p == 0) rest /= p, pe *= p;
            vector<ll> f(pe, 1);
            for (ll i = 1; i < pe; i++) f[i] = i % p ? f[i - 1] * i % pe : f[i - 1];
            pps.push_back({p, pe, f});
        }
    }

    ll operator()(ll n, ll k) const {
        if (k < 0 || k > n || m == 1) return 0;
        ll ans = 0, modulus = 1;
        for (auto &[p, pe, f] : pps) {
            ll e = 0, phi = pe / p * (p - 1);
            auto fact = [&](ll x, int sign) {  // unit part of x! mod pe; adds sign * (power of p in x!) to e
                ll r = 1;
                for (; x > 0; x /= p) {
                    r = r * f[x % pe] % pe;
                    if (x / pe % 2) r = r * f[pe - 1] % pe;  // f[pe - 1] is +-1, so f[pe - 1]^(x / pe) is a sign
                    e += sign * (x / p);
                }
                return r;
            };
            ll cur = fact(n, 1) * binexp(fact(k, -1) * fact(n - k, -1) % pe, phi - 1, pe) % pe;
            cur = cur * binexp(p, e, pe) % pe;
            ll t = ((cur - ans) % pe + pe) % pe * binexp(modulus % pe, phi - 1, pe) % pe;  // merge with CRT
            ans += modulus * t;
            modulus *= pe;
        }
        return ans % m;
    }
};

// helper for permutations: which of 0..n-1 are still available
//   OrderTree(n)      all of 0..n-1 available, O(n)
//   add(i, v)         change the count at i by v, O(log n)
//   less(i)           number of available values below i, O(log n)
//   kth(k)            k-th smallest available value (0-indexed), O(log n)
// memory: n + 1 ints
struct OrderTree {
    int n;
    vector<int> t;

    OrderTree(int n): n(n), t(n + 1, 0) {
        for (int i = 1; i <= n; i++) t[i] = i & -i;
    }

    void add(int i, int v) {
        for (i++; i <= n; i += i & -i) t[i] += v;
    }

    int less(int i) const {
        int res = 0;
        for (; i > 0; i -= i & -i) res += t[i];
        return res;
    }

    int kth(int k) const {
        int p = 0;
        for (int b = n ? __lg(n) : 0; b >= 0 && n; b--) {
            if (p + (1 << b) <= n && t[p + (1 << b)] <= k) {
                p += 1 << b;
                k -= t[p];
            }
        }
        return p;
    }
};

// factoradic digits of a permutation of 0..n-1: d[i] = number of later elements smaller than p[i], O(n log n)
vector<int> perm_to_factoradic(const vector<int> &p) {
    OrderTree tree(p.size());
    vector<int> d(p.size());
    for (int i = 0; i < (int)p.size(); i++) {
        d[i] = tree.less(p[i]);
        tree.add(p[i], -1);
    }
    return d;
}

// inverse of perm_to_factoradic, O(n log n)
vector<int> factoradic_to_perm(const vector<int> &d) {
    OrderTree tree(d.size());
    vector<int> p(d.size());
    for (int i = 0; i < (int)d.size(); i++) {
        p[i] = tree.kth(d[i]);
        tree.add(p[i], -1);
    }
    return p;
}

// k-th permutation of 0..n-1 in lexicographic order (0-indexed); k is taken mod n!, O(n log n)
vector<int> kth_permutation(int n, ll k) {
    vector<int> d(n);
    for (int i = 1; i <= n; i++) {
        d[n - i] = k % i;
        k /= i;
    }
    return factoradic_to_perm(d);
}

// derangements (Montmort numbers) mod any mod >= 1: d[k] = permutations of k elements with no fixed point, k = 0..n,
// from d[k] = (k - 1)(d[k - 1] + d[k - 2]); n * mod must fit in ll, O(n)
vector<ll> derangements(int n, ll mod) {
    vector<ll> d(n + 1, 0);
    d[0] = 1 % mod;
    for (ll k = 2; k <= n; k++) d[k] = (k - 1) * ((d[k - 1] + d[k - 2]) % mod) % mod;
    return d;
}

// number of distinct non-empty subsequences of a (a string, or a vector of any comparable type) mod mod; add 1 for
// the empty one. f counts them with the empty one: appending x doubles f, minus the ones that already ended in x,
// which number f just before x last appeared, O(n log n)
template <class S>
ll distinct_subsequences(const S &a, ll mod) {
    map<typename S::value_type, ll> last;  // last[x] = f just before the latest x
    ll f = 1 % mod;
    for (const auto &x : a) {
        ll g = (2 * f - last[x] + mod) % mod;
        last[x] = f;
        f = g;
    }
    return (f - 1 + mod) % mod;
}

// multinomial coefficient (k[0] + k[1] + ...)! / (k[0]! k[1]! ...) without a modulus, as a product of C_exact
// (every partial product divides the answer); the answer times the largest k must fit in ll, O(sum of k)
ll multinomial(const vector<ll> &k) {
    ll res = 1, s = 0;
    for (ll x : k) s += x, res *= C_exact(s, x);
    return res;
}

// n-th Catalan number (balanced strings of n bracket pairs, binary trees with n nodes, ...), using Comb above with
// tables for 0..2n, O(1)
ll catalan(const Comb &C, ll n) { return (C.C(2 * n, n) - C.C(2 * n, n + 1) + C.mod) % C.mod; }

// paths from (0, 0) to (x, y) with steps (1, 0) and (0, 1) that keep y - x <= k all the way (k >= 0), using Comb above
// with tables for 0..x+y; e.g. bracket strings with x opening and y closing brackets that never go below depth -k.
// By reflection, the paths that reach y - x = k + 1 match all paths to (y - k - 1, x + k + 1), O(1)
ll ballot_paths(const Comb &C, ll x, ll y, ll k = 0) {
    if (k < 0 || y - x > k) return 0;
    return (C.C(x + y, y) - C.C(x + y, y - k - 1) + C.mod) % C.mod;
}

// paths from (0, 0) to (x, y) with steps (1, 0) and (0, 1) that keep lo <= y - x <= hi all the way (lo <= 0 <= hi),
// using Comb above with tables for 0..x+y; reflects across both lines in turn, O((x + y) / (hi - lo + 2))
ll strip_paths(const Comb &C, ll x, ll y, ll lo, ll hi) {
    if (lo > 0 || hi < 0 || y - x < lo || y - x > hi) return 0;
    ll n = x + y, w = hi - lo + 2, res = 0;
    for (ll i = y % w; i <= n; i += w) res += C.C(n, i);
    for (ll i = (x + hi + 1) % w; i <= n; i += w) res -= C.C(n, i);
    return (res % C.mod + C.mod) % C.mod;
}

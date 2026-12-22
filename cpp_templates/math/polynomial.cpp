// Contents
//   Poly                      polynomial operations mod MOD, using NTT; a[i] is the coefficient of x^i
//   OnlineConvolution         c = a * b with a[i], b[i] given one at a time, when they depend on c[0..i), O(n log^2 n)
//   poly_prod                 product f[0] * f[1] * ... * f[k - 1] mod MOD, divide and conquer, O(N log N log k)
//   poly_divide_real          long division of real polynomials: returns {quotient, remainder} of a / b
//   berlekamp_massey          shortest linear recurrence of s mod a prime (Berlekamp-Massey), O(n^2)
//   kth_term                  k-th term (0-indexed) of the recurrence s[i] = c[0] * s[i - 1] + c[1] * s[i - 2] + ...
//   kth_term_ntt              k-th term of a linear recurrence mod an NTT prime (Bostan-Mori), O(d log d log k)
//   bernoulli_ntt             Bernoulli numbers B[0..n] mod an NTT prime, with B[1] = -1/2, O(n log n)
//   bell_ntt                  Bell numbers B[0..n] mod an NTT prime, as exp(e^x - 1), O(n log n)
//   taylor_shift              a(x + c) mod MOD (Taylor shift), O(n log n)
//   stirling1_ntt             signed Stirling numbers of the first kind s(n, k), k = 0..n, mod an NTT prime, O(n log n)
//   stirling2_ntt             Stirling numbers of the second kind S(n, k), k = 0..n, mod an NTT prime, O(n log n)
//   partition_ntt             partition numbers p(0..n) mod an NTT prime, O(n log n)
//   subset_sum_counts         number of sub-multisets of s with each sum t = 0..T, mod an NTT prime, O(|s| + T log T)
//   shift_samples             h(a), ..., h(a + m - 1) from h(0), ..., h(n - 1) (shift of sampling points),
//                             O((n + m) log(n + m))
//   FactorialMod              n! mod an NTT prime for any n < MOD, block table of (iV)!, O(V) per query
//   lagrange                  value at x of the unique polynomial through (xs[i], ys[i])
//   lagrange_consecutive      value at x of the unique polynomial with p(i) = ys[i] for i = 0..n-1
//   sum_exp_poly              sum of r^i i^d over 0 <= i < n, or over all i >= 0 (n = -1, r != 1),
//                             O(d + (d / log d) log mod)
//   guess_integer_recurrence  shortest integer-coefficient recurrence of exact terms (BM mod 3 primes + CRT), O(n^2)

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pll = pair<ll, ll>;
using ull = unsigned long long;
using i128 = __int128;

// NEEDS: binexp, mod_sqrt (math/number_theory.cpp), NTT (math/fft.cpp)
ll binexp(ll a, ll b, ll mod);
ll mod_sqrt(ll a, ll p);
template <ll MOD, ll ROOT> struct NTT;

// every template below takes the NTT prime MOD and its primitive root ROOT, 998'244'353 and 3 by default (other pairs
// in fft.cpp), so e.g. Poly<>::inv(a, n), bell_ntt(n) and kth_term_ntt(c, init, k) use 998'244'353
// polynomial operations mod MOD, using NTT; a[i] is the coefficient of x^i, all coefficients in [0, MOD)
// N = output length or combined input length; only divmod trims trailing zero coefficients
//   add(a, b)            a + b, as long as the longer of a and b, O(n)
//   sub(a, b)            a - b, as long as the longer of a and b, O(n)
//   mul(a, b)            a * b, O(n log n)
//   inv(a, n)            1 / a mod x^n; requires a[0] != 0, O(n log n)
//   sqrt(a, n)           a square root of a mod x^n, empty if none exists; uses mod_sqrt, O(n log n)
//   divmod(f, g)         {quotient, remainder} of f / g; the leading coefficient of g must be nonzero, O(N log N)
//   deriv(a)             derivative of a, O(n)
//   integ(a)             integral of a with constant term 0; requires deg a + 1 < MOD, O(n)
//   log(a, n)            natural log of a mod x^n; requires a[0] == 1, O(n log n)
//   exp(a, n)            exponential of a mod x^n; requires a[0] == 0, O(n log n)
//   pow(a, k, n)         a^k mod x^n for any k >= 0, O(n log n)
//   eval(f, x)           f(x), O(n)
//   multi_eval(f, xs)    f(x) for every x in xs, O(N log^2 N)
//   interpolate(xs, ys)  the f of degree < |xs| with f(xs[i]) = ys[i]; xs distinct mod MOD, O(n log^2 n)
// memory: none (stateless); each call allocates vectors of O(N) ll
template <ll MOD = 998'244'353, ll ROOT = 3>
struct Poly {
    using V = vector<ll>;
    using N = NTT<MOD, ROOT>;

    static void trim(V &a) {
        while (!a.empty() && a.back() == 0) a.pop_back();
    }

    static V add(V a, const V &b) {
        a.resize(max(a.size(), b.size()));
        for (int i = 0; i < (int)b.size(); i++) a[i] = (a[i] + b[i]) % MOD;
        return a;
    }

    static V sub(V a, const V &b) {
        a.resize(max(a.size(), b.size()));
        for (int i = 0; i < (int)b.size(); i++) a[i] = (a[i] - b[i] + MOD) % MOD;
        return a;
    }

    static V mul(const V &a, const V &b) { return N::multiply(a, b); }

    static V inv(const V &a, int n) {
        V r{binexp(a[0], MOD - 2, MOD)};
        for (int m = 1; m < n; m *= 2) {
            V f(a.begin(), a.begin() + min((int)a.size(), 2 * m));
            f.resize(4 * m);
            r.resize(4 * m);
            N::ntt(f);
            N::ntt(r);
            for (int i = 0; i < 4 * m; i++) r[i] = r[i] * ((2 - f[i] * r[i] % MOD + MOD) % MOD) % MOD;
            N::ntt(r, true);
            r.resize(2 * m);
        }
        r.resize(n);
        return r;
    }

    static V sqrt(const V &a, int n) {
        int t = 0;  // a = x^t * b with b[0] != 0: needs t even and b[0] a square, then sqrt(a) = x^(t/2) * sqrt(b)
        while (t < (int)a.size() && a[t] == 0) t++;
        if (t >= n || t == (int)a.size()) return V(n, 0);
        ll s = mod_sqrt(a[t], MOD), half = (MOD + 1) / 2;
        if (t % 2 || s == -1) return {};
        V b(a.begin() + t, a.end()), r{s};  // Newton works from any r with r^2 = b[0], not just 1
        int m = n - t / 2;
        for (int k = 1; k < m; k *= 2) {
            V f(b.begin(), b.begin() + min((int)b.size(), 2 * k));
            V q = mul(f, inv(r, 2 * k));  // r must be inverted to the new length, not the old one
            q.resize(2 * k);
            r.resize(2 * k);
            for (int i = 0; i < 2 * k; i++) r[i] = (r[i] + q[i]) % MOD * half % MOD;
        }
        r.resize(m);
        r.insert(r.begin(), t / 2, 0);
        return r;
    }

    static pair<V, V> divmod(V f, V g) {
        trim(f);
        trim(g);
        assert(!g.empty());
        if (f.size() < g.size()) return {{}, f};
        int qn = f.size() - g.size() + 1;
        V rf(f.rbegin(), f.rend()), rg(g.rbegin(), g.rend());
        rf.resize(qn);
        V q = mul(rf, inv(rg, qn));
        q.resize(qn);
        reverse(q.begin(), q.end());
        V r = sub(f, mul(q, g));
        r.resize(min(r.size(), g.size() - 1));
        trim(r);
        return {q, r};
    }

    static V deriv(const V &a) {
        V r(max(0, (int)a.size() - 1));
        for (int i = 1; i < (int)a.size(); i++) r[i - 1] = a[i] * i % MOD;
        return r;
    }

    static V integ(const V &a) {
        int n = a.size();
        V r(n + 1), invs(max(2, n + 2), 1);
        for (int i = 2; i <= n; i++) invs[i] = (MOD - MOD / i) * invs[MOD % i] % MOD;
        for (int i = 0; i < n; i++) r[i + 1] = a[i] * invs[i + 1] % MOD;
        return r;
    }

    static V log(const V &a, int n) {
        assert(a[0] == 1);
        V d = deriv(V(a.begin(), a.begin() + min((int)a.size(), n)));
        V r = integ(mul(d, inv(a, n)));
        r.resize(n);
        return r;
    }

    static V exp(const V &a, int n) {
        assert(a.empty() || a[0] == 0);
        V r{1};
        for (int m = 1; m < n; m *= 2) {
            V l = log(r, 2 * m), g(2 * m, 0);
            for (int i = 0; i < min((int)a.size(), 2 * m); i++) g[i] = a[i];
            for (int i = 0; i < 2 * m; i++) g[i] = (g[i] - l[i] + MOD) % MOD;
            g[0] = (g[0] + 1) % MOD;
            r = mul(r, g);
            r.resize(2 * m);
        }
        r.resize(n);
        return r;
    }

    static V pow(const V &a, ll k, int n) {
        V res(n, 0);
        if (k == 0) {
            if (n) res[0] = 1;
            return res;
        }
        int t = 0;
        while (t < (int)a.size() && a[t] == 0) t++;
        if (t == (int)a.size() || (i128)t * k >= n) return res;
        int m = n - t * k;  // a = c * x^t * b with b[0] == 1
        ll c = a[t], c_inv = binexp(c, MOD - 2, MOD);
        V b(m, 0);
        for (int i = 0; i < m && t + i < (int)a.size(); i++) b[i] = a[t + i] * c_inv % MOD;
        V l = log(b, m);
        for (ll &x : l) x = x * (k % MOD) % MOD;
        V e = exp(l, m);
        ll ck = binexp(c, k, MOD);
        for (int i = 0; i < m; i++) res[t * k + i] = e[i] * ck % MOD;
        return res;
    }

    static ll eval(const V &f, ll x) {
        ll res = 0;
        for (int i = (int)f.size() - 1; i >= 0; i--) res = (res * x + f[i]) % MOD;
        return res;
    }

    static V multi_eval(const V &f, const V &xs) {
        int n = xs.size();
        if (n == 0) return {};
        vector<V> tree(4 * n);
        function<void(int, int, int)> build = [&](int k, int l, int r) {
            if (r - l == 1) {
                tree[k] = {(MOD - xs[l] % MOD) % MOD, 1};
                return;
            }
            int m = (l + r) / 2;
            build(2 * k, l, m);
            build(2 * k + 1, m, r);
            tree[k] = mul(tree[2 * k], tree[2 * k + 1]);
        };
        build(1, 0, n);
        V ans(n);
        function<void(int, int, int, const V &)> go = [&](int k, int l, int r, const V &p) {
            if (r - l <= 32) {  // Horner is faster than dividing further on small ranges
                for (int i = l; i < r; i++) ans[i] = eval(p, xs[i]);
                return;
            }
            int m = (l + r) / 2;
            go(2 * k, l, m, divmod(p, tree[2 * k]).second);
            go(2 * k + 1, m, r, divmod(p, tree[2 * k + 1]).second);
        };
        go(1, 0, n, divmod(f, tree[1]).second);
        return ans;
    }

    static V interpolate(const V &xs, const V &ys) {
        int n = xs.size();
        if (n == 0) return {};
        vector<V> tree(4 * n);  // tree[k] = product of the (x - xs[i]) in its range
        auto build = [&](auto &self, int k, int l, int r) -> void {
            if (r - l == 1) {
                tree[k] = {(MOD - xs[l] % MOD) % MOD, 1};
                return;
            }
            int m = (l + r) / 2;
            self(self, 2 * k, l, m), self(self, 2 * k + 1, m, r);
            tree[k] = mul(tree[2 * k], tree[2 * k + 1]);
        };
        build(build, 1, 0, n);
        V d = multi_eval(deriv(tree[1]), xs);  // d[i] = product of xs[i] - xs[j] over j != i
        auto go = [&](auto &self, int k, int l, int r) -> V {  // sum of ys[i] / d[i] * tree[k] / (x - xs[i])
            if (r - l == 1) return {ys[l] % MOD * binexp(d[l], MOD - 2, MOD) % MOD};
            int m = (l + r) / 2;
            return add(mul(self(self, 2 * k, l, m), tree[2 * k + 1]), mul(self(self, 2 * k + 1, m, r), tree[2 * k]));
        };
        return go(go, 1, 0, n);
    }
};

// online (relaxed) convolution c = a * b mod MOD, using NTT: c[i] is returned as soon as a[i] and b[i] are known, so
// they may depend on c[0..i); e.g. for f = 1 + x f^2 (Catalan numbers), f[0] = 1 and f[i + 1] = push(f[i], f[i])
//   push(x, y)   append a[i] = x and b[i] = y, both in [0, MOD), and return c[i], O(log^2 n) amortized
// memory: about 4n ll
template <ll MOD = 998'244'353, ll ROOT = 3>
struct OnlineConvolution {
    vector<ll> a, b, c;

    void block(const vector<ll> &u, const vector<ll> &v, int p, int i) {  // c += u[p - 1, 2p - 1) * v[i + 1 - p, i + 1)
        if (p <= 32) {
            for (int j = 0; j < p; j++) {
                for (int k = 0; k < p; k++) c[i + j + k] = (c[i + j + k] + u[p - 1 + j] * v[i + 1 - p + k]) % MOD;
            }
            return;
        }
        auto r = NTT<MOD, ROOT>::multiply(vector<ll>(u.begin() + p - 1, u.begin() + 2 * p - 1),
                                          vector<ll>(v.begin() + i + 1 - p, v.begin() + i + 1));
        for (int j = 0; j < (int)r.size(); j++) c[i + j] = (c[i + j] + r[j]) % MOD;
    }

    ll push(ll x, ll y) {
        int i = a.size();
        a.push_back(x), b.push_back(y);
        c.resize(2 * i + 2);
        for (int p = 1; (i + 2) % p == 0; p *= 2) {  // squares of side p that can be filled in now
            block(a, b, p, i);
            if (i + 2 == 2 * p) break;  // on the diagonal: it is its own mirror image
            block(b, a, p, i);
        }
        return c[i];
    }
};

// product f[0] * f[1] * ... * f[k - 1] mod MOD ({1} if f is empty), using NTT; divide and conquer so each
// level multiplies polynomials of total length N = sum of f[i].size(), O(N log N log k)
template <ll MOD = 998'244'353, ll ROOT = 3>
vector<ll> poly_prod(const vector<vector<ll>> &f) {
    auto go = [&](auto &self, int l, int r) -> vector<ll> {
        if (r - l == 0) return {1};
        if (r - l == 1) return f[l];
        int m = (l + r) / 2;
        return NTT<MOD, ROOT>::multiply(self(self, l, m), self(self, m, r));
    };
    return go(go, 0, f.size());
}

// long division of real polynomials: returns {quotient, remainder} of a / b;
// the leading coefficient of b must be nonzero, O(nm)
pair<vector<ld>, vector<ld>> poly_divide_real(vector<ld> a, const vector<ld> &b) {
    int n = a.size(), m = b.size();
    if (n < m) return {{}, a};
    vector<ld> q(n - m + 1);
    for (int i = n - m; i >= 0; i--) {
        q[i] = a[i + m - 1] / b[m - 1];
        for (int j = 0; j < m; j++) a[i + j] -= q[i] * b[j];
    }
    a.resize(m - 1);
    return {q, a};
}

// shortest linear recurrence of s mod a prime (Berlekamp-Massey), O(n^2)
// returns c so that s[i] = c[0] * s[i - 1] + c[1] * s[i - 2] + ... for every i >= c.size()
vector<ll> berlekamp_massey(const vector<ll> &s, ll mod) {
    int n = s.size(), len = 0, m = 0;
    vector<ll> cur(n + 1, 0), prev(n + 1, 0);
    cur[0] = prev[0] = 1;
    ll b = 1;
    for (int i = 0; i < n; i++) {
        m++;
        ll d = (s[i] % mod + mod) % mod;
        for (int j = 1; j <= len; j++) d = (d + cur[j] * ((s[i - j] % mod + mod) % mod)) % mod;
        if (d == 0) continue;
        vector<ll> saved = cur;
        ll coef = d * binexp(b, mod - 2, mod) % mod;
        for (int j = m; j < n + 1; j++) cur[j] = ((cur[j] - coef * prev[j - m]) % mod + mod) % mod;
        if (2 * len > i) continue;
        len = i + 1 - len;
        prev = saved;
        b = d;
        m = 0;
    }
    vector<ll> c(len);
    for (int i = 0; i < len; i++) c[i] = (mod - cur[i + 1]) % mod;
    return c;
}

// k-th term (0-indexed) of the recurrence s[i] = c[0] * s[i - 1] + c[1] * s[i - 2] + ..., mod a modulus below 2^31
// init holds the first c.size() terms, L = c.size(), O(L^2 log k)
ll kth_term(const vector<ll> &c, const vector<ll> &init, ll k, ll mod) {
    int len = c.size();
    if (len == 0) return 0;
    auto mul = [&](const vector<ll> &a, const vector<ll> &b) {  // a * b mod the characteristic polynomial
        vector<ll> res(2 * len - 1, 0);
        for (int i = 0; i < len; i++) {
            for (int j = 0; j < len; j++) res[i + j] = (res[i + j] + a[i] * b[j]) % mod;
        }
        for (int i = 2 * len - 2; i >= len; i--) {
            for (int j = 1; j <= len; j++) res[i - j] = (res[i - j] + res[i] * c[j - 1]) % mod;
        }
        res.resize(len);
        return res;
    };
    vector<ll> r(len, 0);
    r[0] = 1 % mod;
    for (int bit = 62; bit >= 0; bit--) {
        r = mul(r, r);
        if (k >> bit & 1) {  // multiply by x
            ll top = r[len - 1];
            for (int i = len - 1; i > 0; i--) r[i] = (r[i - 1] + top * c[len - 1 - i]) % mod;
            r[0] = top * c[len - 1] % mod;
        }
    }
    ll ans = 0;
    for (int i = 0; i < len; i++) ans = (ans + r[i] * ((init[i] % mod + mod) % mod)) % mod;
    return ans;
}

// k-th term (0-indexed) of s[i] = c[0] * s[i - 1] + ... + c[d - 1] * s[i - d] mod an NTT prime, using NTT
// (Bostan-Mori: k-th coefficient of P / Q, halving k each step); init holds the first d terms, O(d log d log k)
template <ll MOD = 998'244'353, ll ROOT = 3>
ll kth_term_ntt(const vector<ll> &c, const vector<ll> &init, ll k) {
    using N = NTT<MOD, ROOT>;
    int d = c.size();
    if (d == 0) return 0;
    vector<ll> q(d + 1);  // Q(x) = 1 - c[0] x - c[1] x^2 - ...
    q[0] = 1;
    for (int i = 0; i < d; i++) q[i + 1] = ((-c[i]) % MOD + MOD) % MOD;
    vector<ll> p = N::multiply(vector<ll>(init.begin(), init.begin() + d), q);
    p.resize(d);  // P(x) = init * Q mod x^d
    int n = 1;
    while (n < 2 * d + 1) n <<= 1;
    for (; k; k >>= 1) {
        vector<ll> P = p, Q = q, V(n);
        P.resize(n);
        Q.resize(n);
        N::ntt(P);
        N::ntt(Q);
        for (int i = 0; i < n; i++) {
            ll qm = Q[i ^ 1];  // Q(-x) at w^j is Q at w^(j + n/2), next to it in bit-reversed order
            P[i] = P[i] * qm % MOD;
            V[i] = Q[i] * qm % MOD;
        }
        N::ntt(P, true);
        N::ntt(V, true);
        for (int i = 0; i < d; i++) p[i] = P[2 * i + (k & 1)];
        for (int i = 0; i <= d; i++) q[i] = V[2 * i];
    }
    return p[0];
}

// Bernoulli numbers B[0..n] mod an NTT prime MOD > n + 1, with B[1] = -1/2, using Poly above
// x / (e^x - 1) = sum of B[i] x^i / i!, so invert (e^x - 1) / x = sum of x^i / (i + 1)!, O(n log n)
template <ll MOD = 998'244'353, ll ROOT = 3>
vector<ll> bernoulli_ntt(int n) {
    vector<ll> fac(n + 2, 1), ifac(n + 2, 1);
    for (int i = 1; i <= n + 1; i++) fac[i] = fac[i - 1] * i % MOD;
    ifac[n + 1] = binexp(fac[n + 1], MOD - 2, MOD);
    for (int i = n + 1; i > 0; i--) ifac[i - 1] = ifac[i] * i % MOD;
    vector<ll> a(n + 1);
    for (int i = 0; i <= n; i++) a[i] = ifac[i + 1];
    vector<ll> b = Poly<MOD, ROOT>::inv(a, n + 1);
    for (int i = 0; i <= n; i++) b[i] = b[i] * fac[i] % MOD;
    return b;
}

// Bell numbers B[0..n] mod an NTT prime MOD > n (number of partitions of a set of i elements), using Poly above
// sum of B[i] x^i / i! = exp(e^x - 1), O(n log n)
template <ll MOD = 998'244'353, ll ROOT = 3>
vector<ll> bell_ntt(int n) {
    vector<ll> fac(n + 1, 1), ifac(n + 1, 1);
    for (int i = 1; i <= n; i++) fac[i] = fac[i - 1] * i % MOD;
    ifac[n] = binexp(fac[n], MOD - 2, MOD);
    for (int i = n; i > 0; i--) ifac[i - 1] = ifac[i] * i % MOD;
    vector<ll> a = ifac;  // e^x - 1
    a[0] = 0;
    vector<ll> b = Poly<MOD, ROOT>::exp(a, n + 1);
    for (int i = 0; i <= n; i++) b[i] = b[i] * fac[i] % MOD;
    return b;
}

// a(x + c) mod MOD (Taylor shift), MOD a prime > deg a, using NTT
// b[k] k! = sum over i >= k of a[i] i! c^(i - k) / (i - k)!, one convolution with the second factor reversed,
// O(n log n)
template <ll MOD = 998'244'353, ll ROOT = 3>
vector<ll> taylor_shift(vector<ll> a, ll c) {
    int n = a.size();
    if (!n) return a;
    vector<ll> fac(n, 1), ifac(n, 1), b(n);
    for (int i = 1; i < n; i++) fac[i] = fac[i - 1] * i % MOD;
    ifac[n - 1] = binexp(fac[n - 1], MOD - 2, MOD);
    for (int i = n - 1; i > 0; i--) ifac[i - 1] = ifac[i] * i % MOD;
    c = (c % MOD + MOD) % MOD;
    for (ll i = 0, pw = 1; i < n; i++, pw = pw * c % MOD) {
        a[i] = a[i] * fac[i] % MOD;
        b[n - 1 - i] = pw * ifac[i] % MOD;
    }
    vector<ll> prod = NTT<MOD, ROOT>::multiply(a, b);
    for (int k = 0; k < n; k++) a[k] = prod[n - 1 + k] * ifac[k] % MOD;
    return a;
}

// signed Stirling numbers of the first kind s(n, k), k = 0..n, mod an NTT prime MOD > n, using taylor_shift above:
// x(x - 1)...(x - n + 1) = sum of s(n, k) x^k, and (-1)^(n - k) s(n, k) counts permutations of n with k cycles
// doubling over the bits of n: f_2m(x) = f_m(x) f_m(x - m) and f_(m + 1)(x) = f_m(x) (x - m), O(n log n)
template <ll MOD = 998'244'353, ll ROOT = 3>
vector<ll> stirling1_ntt(int n) {
    vector<ll> f{1};
    int m = 0;
    for (int b = n ? __lg(n) : -1; b >= 0; b--) {
        if (m) f = NTT<MOD, ROOT>::multiply(f, taylor_shift<MOD, ROOT>(f, -m)), m *= 2;
        if (n >> b & 1) {
            f.push_back(0);
            for (int i = m + 1; i > 0; i--) f[i] = (f[i - 1] + (MOD - m) * f[i]) % MOD;
            f[0] = (MOD - m) * f[0] % MOD;
            m++;
        }
    }
    return f;
}

// Stirling numbers of the second kind S(n, k), k = 0..n, mod an NTT prime MOD > n (partitions of n elements into k
// non-empty sets), using NTT: S(n, k) = sum over i of i^n / i! * (-1)^(k - i) / (k - i)!, O(n log n)
template <ll MOD = 998'244'353, ll ROOT = 3>
vector<ll> stirling2_ntt(int n) {
    vector<ll> fac(n + 1, 1), ifac(n + 1, 1), a(n + 1), b(n + 1);
    for (int i = 1; i <= n; i++) fac[i] = fac[i - 1] * i % MOD;
    ifac[n] = binexp(fac[n], MOD - 2, MOD);
    for (int i = n; i > 0; i--) ifac[i - 1] = ifac[i] * i % MOD;
    for (int i = 0; i <= n; i++) {
        a[i] = binexp(i, n, MOD) * ifac[i] % MOD;
        b[i] = i & 1 ? MOD - ifac[i] : ifac[i];
    }
    vector<ll> c = NTT<MOD, ROOT>::multiply(a, b);
    c.resize(n + 1);
    return c;
}

// partition numbers p(0..n) mod an NTT prime MOD, using Poly above: 1 / (sum of p(i) x^i) = product of (1 - x^k)
// = sum over all integers k of (-1)^k x^(k(3k - 1) / 2) (Euler's pentagonal theorem), so one inverse, O(n log n)
template <ll MOD = 998'244'353, ll ROOT = 3>
vector<ll> partition_ntt(int n) {
    vector<ll> a(n + 1);
    for (ll k = 0; k * (3 * k - 1) / 2 <= n; k++) {
        ll sign = k & 1 ? MOD - 1 : 1;
        a[k * (3 * k - 1) / 2] = sign;
        if (k && k * (3 * k + 1) / 2 <= n) a[k * (3 * k + 1) / 2] = sign;
    }
    return Poly<MOD, ROOT>::inv(a, n + 1);
}

// number of sub-multisets of s with each sum t = 0..T mod MOD (s holds positive integers; values above T are skipped),
// MOD an NTT prime above T, using Poly above: the product of (1 + x^v)^cnt[v] is
// exp(sum over v, j of cnt[v] (-1)^(j + 1) x^(vj) / j), and that sum has O(T log T) terms, O(|s| + T log T)
template <ll MOD = 998'244'353, ll ROOT = 3>
vector<ll> subset_sum_counts(const vector<int> &s, int T) {
    vector<ll> cnt(T + 1), inv(T + 1, 1), a(T + 1);
    for (int v : s) if (v <= T) cnt[v]++;
    for (int i = 2; i <= T; i++) inv[i] = (MOD - MOD / i) * inv[MOD % i] % MOD;
    for (int v = 1; v <= T; v++) {
        if (!cnt[v]) continue;
        ll c = cnt[v] % MOD;
        for (int j = 1; (ll)v * j <= T; j++) a[v * j] = (a[v * j] + (j & 1 ? c : MOD - c) * inv[j]) % MOD;
    }
    return Poly<MOD, ROOT>::exp(a, T + 1);
}

// h(a), h(a + 1), ..., h(a + m - 1) mod MOD for the polynomial h of degree < n given by h[i] = h(i), i = 0..n-1
// (shift of sampling points: Lagrange interpolation as one convolution), using NTT; MOD > n, and every
// a + k - i (0 <= k < m, 0 <= i < n) must be nonzero mod MOD, e.g. a >= n; O((n + m) log(n + m))
template <ll MOD = 998'244'353, ll ROOT = 3>
vector<ll> shift_samples(const vector<ll> &h, ll a, int m) {
    int n = h.size(), d = n - 1, L = n + m - 1;
    a = (a % MOD + MOD) % MOD;
    vector<ll> ifac(n, 1), f(n), x(L), pre(L + 1, 1), inv(L);
    for (int i = 1; i < n; i++) ifac[i] = ifac[i - 1] * i % MOD;
    ll t = binexp(ifac[d], MOD - 2, MOD);
    for (int i = d; i >= 0; i--) ifac[i] = t, t = t * max(i, 1) % MOD;  // now ifac[i] = 1 / i!
    for (int i = 0; i < n; i++) {  // h(i) / (i! (d - i)! (-1)^(d - i))
        f[i] = h[i] * ifac[i] % MOD * ifac[d - i] % MOD;
        if ((d - i) & 1) f[i] = (MOD - f[i]) % MOD;
    }
    for (int j = 0; j < L; j++) x[j] = ((a - d + j) % MOD + MOD) % MOD, pre[j + 1] = pre[j] * x[j] % MOD;
    t = binexp(pre[L], MOD - 2, MOD);
    for (int j = L - 1; j >= 0; j--) inv[j] = t * pre[j] % MOD, t = t * x[j] % MOD;  // inv[j] = 1 / x[j]
    vector<ll> c = NTT<MOD, ROOT>::multiply(f, inv), res(m);
    ll prod = pre[n];  // (a + k)(a + k - 1)...(a + k - d)
    for (int k = 0; k < m; k++) {
        res[k] = c[k + d] * prod % MOD;
        if (k + 1 < m) prod = prod * x[k + n] % MOD * inv[k] % MOD;
    }
    return res;
}

// n! mod MOD for any 0 <= n < MOD, MOD an NTT prime above 2^20, using shift_samples above
// g(x) = (Vx + 1)(Vx + 2)...(Vx + V) is sampled at 0..V directly, then shifted to 0..MOD/V, so block[i] = (iV)!
// construction O(V^2 + (MOD / V) log(MOD / V)), query O(V)
// memory: (MOD - 1) / V + 1 ll (7.8 MB for MOD = 998'244'353 and V = 1024)
template <ll MOD = 998'244'353, ll ROOT = 3>
struct FactorialMod {
    static const int V = 1024;
    vector<ll> block;
    FactorialMod() {
        int K = (MOD - 1) / V + 1;
        vector<ll> g(V + 1, 1);
        for (int i = 0; i <= V; i++)
            for (int j = 1; j <= V; j++) g[i] = g[i] * ((ll)V * i + j) % MOD;
        vector<ll> rest = shift_samples<MOD, ROOT>(g, V + 1, K - V - 1);
        g.insert(g.end(), rest.begin(), rest.end());
        block.assign(K, 1);
        for (int i = 0; i + 1 < K; i++) block[i + 1] = block[i] * g[i] % MOD;
    }
    ll operator()(ll n) const {
        ll r = block[n / V];
        for (ll j = n / V * V + 1; j <= n; j++) r = r * j % MOD;
        return r;
    }
};

// value at x of the unique polynomial through (xs[i], ys[i]); xs distinct mod the prime mod, O(n^2 + n log mod)
ll lagrange(const vector<ll> &xs, const vector<ll> &ys, ll x, ll mod) {
    int n = xs.size();
    x = (x % mod + mod) % mod;
    ll ans = 0;
    for (int i = 0; i < n; i++) {
        ll num = (ys[i] % mod + mod) % mod, den = 1;
        for (int j = 0; j < n; j++) {
            if (j == i) continue;
            num = num * ((x - xs[j]) % mod + mod) % mod;
            den = den * ((xs[i] - xs[j]) % mod + mod) % mod;
        }
        ans = (ans + num * binexp(den, mod - 2, mod)) % mod;
    }
    return ans;
}

// value at x of the unique polynomial with p(i) = ys[i] for i = 0..n-1; requires the prime mod >= n, O(n + log mod)
ll lagrange_consecutive(const vector<ll> &ys, ll x, ll mod) {
    int n = ys.size();
    x = (x % mod + mod) % mod;
    if (x < n) return (ys[x] % mod + mod) % mod;
    vector<ll> pre(n + 1, 1), suf(n + 1, 1), inv_fac(n, 1);
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] * ((x - i + mod) % mod) % mod;
    for (int i = n - 1; i >= 0; i--) suf[i] = suf[i + 1] * ((x - i + mod) % mod) % mod;
    ll fac = 1;
    for (int i = 1; i < n; i++) fac = fac * i % mod;
    inv_fac[n - 1] = binexp(fac, mod - 2, mod);
    for (int i = n - 1; i > 0; i--) inv_fac[i - 1] = inv_fac[i] * i % mod;
    ll ans = 0;
    for (int i = 0; i < n; i++) {
        ll term = (ys[i] % mod + mod) % mod * pre[i] % mod * suf[i + 1] % mod * inv_fac[i] % mod
                  * inv_fac[n - 1 - i] % mod;
        if ((n - 1 - i) & 1) term = (mod - term) % mod;
        ans = (ans + term) % mod;
    }
    return ans;
}

// sum of r^i i^d over 0 <= i < n (0^0 = 1), mod a prime mod > d + 1, using lagrange_consecutive above; n = -1 gives the
// formal limit over all i >= 0, which needs r != 1. The sum f(n) is a polynomial of degree d + 1 if r == 1, and
// otherwise f(n) = c + r^n g(n) with deg g <= d; the (d + 1)-th difference of g(i) = (f(i) - c) r^-i vanishes, so
// c = (sum of (-1)^(d + 1 - i) C(d + 1, i) f(i) r^-i) / (r^-1 - 1)^(d + 1), and f(infinity) = c; i^d for i <= d + 1
// comes from a linear sieve, O(d + (d / log d) log mod)
ll sum_exp_poly(ll r, ll d, ll n, ll mod) {
    r %= mod;
    if (r == 0) return n != 0 && d == 0;
    int K = d + 2;
    vector<ll> f(K, 0);  // first i^d, then the prefix sums f(i)
    vector<int> lp(K), primes;
    f[0] = d == 0;
    f[1] = 1;
    for (int i = 2; i < K; i++) {
        if (!lp[i]) lp[i] = i, primes.push_back(i), f[i] = binexp(i, d, mod);
        for (int p : primes) {
            if (p > lp[i] || (ll)i * p >= K) break;
            lp[i * p] = p;
            f[i * p] = f[i] * f[p] % mod;
        }
    }
    vector<int>().swap(lp);
    ll run = 0;
    for (ll i = 0, pw = 1; i < K; i++, pw = pw * r % mod) {
        ll term = f[i] * pw % mod;
        f[i] = run;
        run = (run + term) % mod;
    }
    if (r == 1) {
        assert(n >= 0);
        return lagrange_consecutive(f, n, mod);
    }
    ll ri = binexp(r, mod - 2, mod), num = 0, binom = 1;  // binom = C(d + 1, i)
    vector<ll> inv(K, 1);
    for (int i = 2; i < K; i++) inv[i] = (mod - mod / i) * inv[mod % i] % mod;
    for (ll i = 0, pw = 1; i < K; i++, pw = pw * ri % mod) {
        ll t = binom * f[i] % mod * pw % mod;
        num = ((d + 1 - i) & 1 ? num - t + mod : num + t) % mod;
        if (i + 1 < K) binom = binom * ((d + 1 - i) % mod) % mod * inv[i + 1] % mod;
    }
    vector<ll>().swap(inv);
    ll c = num * binexp(binexp((ri - 1 + mod) % mod, d + 1, mod), mod - 2, mod) % mod;
    if (n < 0) return c;
    f.pop_back();  // g(0..d)
    for (ll i = 0, pw = 1; i <= d; i++, pw = pw * ri % mod) f[i] = (f[i] - c + mod) % mod * pw % mod;
    return (c + binexp(r, n, mod) * lagrange_consecutive(f, n, mod)) % mod;
}

// shortest recurrence s[i] = c[0] s[i - 1] + ... + c[L - 1] s[i - L] with integer coefficients that fits the exact
// terms s (|s[i]| < 2^63), from berlekamp_massey mod three primes near 1e9, each coefficient rebuilt by CRT into
// (-P / 2, P / 2] (P ~ 1e27); nullopt if the primes disagree on the length, a coefficient does not fit in ll, or the
// recurrence fails mod a fourth prime; then kth_term(c mod m, s, k, m) gives terms mod any m (composite too)
// give 2L terms or more, plus a few to guard against a false fit; uses berlekamp_massey, binexp, O(n^2)
optional<vector<ll>> guess_integer_recurrence(const vector<ll> &s) {
    const ll P[3] = {998'244'353, 1'000'000'007, 1'000'000'009};
    vector<ll> c[3];
    for (int t = 0; t < 3; t++) {
        c[t] = berlekamp_massey(s, P[t]);
        if (c[t].size() != c[0].size()) return nullopt;
    }
    int L = c[0].size();
    i128 M = (i128)P[0] * P[1] * P[2];
    vector<ll> res(L);
    for (int j = 0; j < L; j++) {
        i128 x = c[0][j], mod = P[0];  // x mod mod, extended one prime at a time
        for (int t = 1; t < 3; t++) {
            ll r = (ll)(x % P[t]), k = (c[t][j] - r + P[t]) % P[t] * binexp((ll)(mod % P[t]), P[t] - 2, P[t]) % P[t];
            x += mod * k, mod *= P[t];
        }
        if (x > M / 2) x -= M;
        if (x > LLONG_MAX || x < LLONG_MIN) return nullopt;
        res[j] = (ll)x;
    }
    const ll Q = (1LL << 61) - 1;
    auto md = [&](i128 v) { return (ll)((v % Q + Q) % Q); };
    for (int i = L; i < (int)s.size(); i++) {
        i128 v = 0;
        for (int j = 0; j < L; j++) v = (v + (i128)md(res[j]) * md(s[i - 1 - j])) % Q;
        if (md(v) != md(s[i])) return nullopt;
    }
    return res;
}

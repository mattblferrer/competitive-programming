// github.com/mattblferrer/competitive-programming

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pll = pair<ll, ll>;
using ull = unsigned long long;
using i128 = __int128;
using u128 = unsigned __int128;
const ld PI = acosl(-1);
const ld EPS = 1e-9;
const ll INF = 2e18;
const ll MOD = 1'000'000'007;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

#ifdef LOCAL
#define dbg(x) cerr << #x << " = " << (x) << '\n'
#else
#define dbg(x)
#endif

// Sieve of Eratosthenes: is_prime[i] for 0 <= i <= n, O(n log log n)
vector<bool> sieve(int n) {
    vector<bool> is_prime(n + 1, true);
    is_prime[0] = false;
    if (n >= 1) is_prime[1] = false;
    for (ll i = 2; i * i <= n; i++)
        if (is_prime[i])
            for (ll j = i * i; j <= n; j += i) is_prime[j] = false;
    return is_prime;
}

// a^b mod mod for b >= 0, O(log b); mod must be below ~3e9 so that a * a fits in ll (pow_mod below for any mod)
ll binexp(ll a, ll b, ll mod) {
    ll ans = 1 % mod;
    a %= mod;
    if (a < 0) a += mod;
    for (; b; b >>= 1, a = a * a % mod) if (b & 1) ans = ans * a % mod;
    return ans;
}


// inverse of a mod prime p (Fermat), O(log p)
ll modinv_p(ll a, ll p) {
    return binexp(a, p - 2, p);
}

// returns g = gcd(a, b) and sets x, y so that ax + by = g, O(log min(a, b))
ll extended_euclidean(ll a, ll b, ll &x, ll &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    ll gcd = extended_euclidean(b, a % b, y, x);
    y -= (a / b) * x;
    return gcd;
}


// solves x = b1 (mod m1), x = b2 (mod m2), m1, m2 > 0: returns {x, lcm}, nullopt if none;
// the lcm must fit in ll, O(log m)
optional<pll> crt(ll b1, ll m1, ll b2, ll m2) {
    b1 = (b1 % m1 + m1) % m1;
    b2 = (b2 % m2 + m2) % m2;
    ll p, q, g = extended_euclidean(m1, m2, p, q);
    if ((b2 - b1) % g != 0) return nullopt;
    ll step = m2 / g, M = m1 / g * m2;
    ll t = (i128)(((b2 - b1) / g) % step + step) * ((p % step + step) % step) % step;
    return pll((ll)(((i128)b1 + (i128)m1 * t) % M), M);
}

// solves x = b[i] (mod m[i]) for every i: returns {x, lcm}, nullopt if none, O(n log m)
optional<pll> crt(const vector<ll> &b, const vector<ll> &m) {
    pll ans = {0, 1};
    for (int i = 0; i < (int)b.size(); i++) {
        auto cur = crt(ans.first, ans.second, b[i], m[i]);
        if (!cur) return nullopt;
        ans = *cur;
    }
    return ans;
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

void solve() {
    ll n = 1e18, k = 1e9;
    vector<bool> is_prime = sieve(5'001);
    vector<ll> primes;
    for (ll i = 1'000; i <= 5'000; i++) {
        if (is_prime[i]) primes.push_back(i);
    }

    ll sz = primes.size();
    vector<ll> binom(sz);
    for (ll i = 0; i < sz; i++) {
        binom[i] = lucas(n, k, primes[i]);
    }

    ll ans = 0;
    for (ll pi = 0; pi < sz; pi++) {
        for (ll qi = pi + 1; qi < sz; qi++) {
            for (ll ri = qi + 1; ri < sz; ri++) {
                ll p = primes[pi], q = primes[qi], r = primes[ri];
                ll bp = binom[pi], bq = binom[qi], br = binom[ri];
                if ((bp == 0) && (bq == 0) && (br == 0)) continue;
                auto m = crt({bp, bq, br}, {p, q, r});
                if (m) ans += m.value().first;
            }
        }
    }
    cout << ans << "\n";
}

int main() {
    // ios_base::sync_with_stdio(false);
    // cin.tie(nullptr);
    // cout << fixed << setprecision(20);

    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

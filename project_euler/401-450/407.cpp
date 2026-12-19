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

// smallest prime factor of every number up to n (linear sieve); spf[0] = spf[1] = 0, O(n)
vector<int> spf_sieve(int n) {
    vector<int> spf(n + 1, 0), primes;
    for (int i = 2; i <= n; i++) {
        if (!spf[i]) {
            spf[i] = i;
            primes.push_back(i);
        }
        for (int p : primes) {
            if (p > spf[i] || (ll)i * p > n) break;
            spf[i * p] = p;
        }
    }
    return spf;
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

void solve() {
    ll lim = 10'000'000;
    vector<int> spf = spf_sieve(lim);
    cout << "Smallest prime factor sieve completed!\n";

    ll ans = 0;
    for (int n = 2; n <= lim; n++) {
        vector<ll> primes, m;  // pp = prime powers
        ll curr = n;
        while (curr > 1) {
            if (primes.size() == 0) {
                primes.push_back(spf[curr]);
                m.push_back(1);
            }
            else if (spf[curr] != primes.back()) {
                primes.push_back(spf[curr]);
                m.push_back(1);
            }
            m.back() *= spf[curr];
            curr /= spf[curr];
        }

        ll func_val = 0;  // value of function M(n) at n
        for (int j = 0; j < (1 << m.size()); j++) {
            vector<ll> b;
            for (int k = 0; k < m.size(); k++) {
                if (j & (1 << k)) b.push_back(1);
                else b.push_back(0);
            }
            auto crt_res = crt(b, m);
            if (!crt_res) continue;
            func_val = max(func_val, crt_res.value().first);
        }
        ans += func_val;

        if (n % 100'000 == 0) cout << "progress: " << n << "\n";
    }
    cout << ans << "\n";
}

int main() {
    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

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

// a * b mod m for 0 <= a, b < m and any m fitting in ll (via __int128), O(1)
ll mul_mod(ll a, ll b, ll m) { return (i128)a * b % m; }

// a^b mod m for b >= 0 and any m fitting in ll (via __int128; binexp above is faster when m < ~3e9), O(log b)
ll pow_mod(ll a, ll b, ll m) {
    ll r = 1 % m;
    a %= m;
    if (a < 0) a += m;
    for (; b; b >>= 1, a = mul_mod(a, a, m)) if (b & 1) r = mul_mod(r, a, m);
    return r;
}

ll totient(ll n) {
    ll tot = n;
    for (ll i = 2; i * i <= n; i++) {
        if (n % i == 0) tot -= tot / i;
        while (n % i == 0) n /= i;
    }
    if (n > 1) tot -= tot / n;
    return tot;
}

// deterministic Miller-Rabin for any n fitting in ll, O(log n) multiplications
bool miller_rabin(ll n) {
    if (n < 2) return false;
    for (ll p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        if (n % p == 0) return n == p;
    }
    ll d = n - 1;
    int s = __builtin_ctzll(d);
    d >>= s;
    for (ll base : {2, 325, 9375, 28178, 450775, 9780504, 1795265022}) {
        ll a = base % n;
        if (a == 0) continue;  // this base says nothing about n
        ll x = pow_mod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int i = 1; i < s && composite; i++) {
            x = mul_mod(x, x, n);
            if (x == n - 1) composite = false;
        }
        if (composite) return false;
    }
    return true;
}

// all B-smooth numbers in [1, n] (no prime factor above B), sorted; DFS over the primes <= min(B, n) in
// nondecreasing order, so each number is built once, O(count log count + B)
vector<ll> smooth_numbers(ll n, ll B) {
    B = min(B, n);
    vector<char> comp(max(B, 1LL) + 1);
    vector<ll> primes, res;
    for (ll p = 2; p <= B; p++) {
        if (comp[p]) continue;
        primes.push_back(p);
        for (ll q = p * p; q <= B; q += p) comp[q] = 1;
    }
    auto dfs = [&](auto &self, size_t j, ll x) -> void {
        res.push_back(x);
        for (; j < primes.size() && primes[j] <= n / x; j++) self(self, j, x * primes[j]);
        };
    if (n >= 1) dfs(dfs, 0, 1);
    sort(res.begin(), res.end());
    return res;
}

vector<ll> base;

void dfs(i128 curr, i128 limit, i128 last, vector<ll> &plist) {
    if (curr > limit) return;
    base.push_back(curr);
    for (ll i = last; i < plist.size(); i++) {
        dfs(curr * plist[i], limit, i + 1, plist);
    }
}

void solve() {
    ll n = 1e12;
    vector<ll> hammings = smooth_numbers(n, 5);
    cout << hammings.size() << " Hamming numbers generated.\n";

    vector<ll> plist;
    for (ll h : hammings) {
        if ((h + 1 > 5) & (miller_rabin(h + 1))) plist.push_back(h + 1);
    }
    cout << "Miller-Rabin step completed.\n";

    dfs(1, n, 0, plist);
    sort(base.begin(), base.end());
    cout << base.size() << " base numbers generated.\n";

    unsigned int ans = 0;
    for (ll h : hammings) {
        for (ll b : base) {
            if (h * b <= n) ans += h * b;
            else break;
        }
    }
    cout << "Answer: " << ans << "\n";
}

int main() {
    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

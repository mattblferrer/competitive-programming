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

ll sum_of_digits(string s) {
    ll ans = 0;
    for (char d : s) ans += d - '0';
    return ans;
}

ll dfs(string s) {
    ll n = stoll(s);
    if (s.size() >= 14) return 0;

    ll sd = sum_of_digits(s);
    if (n % sd != 0) return 0;  // harshad number
    ll ans = 0;
    if (miller_rabin(n / sd)) {  // strong check
        for (char d = '0'; d <= '9'; d++) {
            ll n_test = stoll(s + d);
            if (miller_rabin(n_test)) ans += n_test;
        }
    }
    for (char d = '0'; d <= '9'; d++) {
        ans += dfs(s + d);
    }

    return ans;
}

void solve() {
    ll sum = 0;
    for (ll i = 1; i <= 9; i++) sum += dfs(to_string(i));
    cout << sum << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

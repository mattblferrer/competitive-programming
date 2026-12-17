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

// Zeckendorf representation of n >= 1: the Fibonacci numbers 1, 2, 3, 5, 8, ... (no two consecutive) that sum to n,
// largest first; greedy, O(log n)
vector<u128> zeckendorf(u128 n) {
    vector<u128> f{1, 2}, res;
    while (f.back() <= n - f[f.size() - 2]) f.push_back(f.back() + f[f.size() - 2]);
    for (int i = (int)f.size() - 1; i >= 0 && n; i--) if (f[i] <= n) res.push_back(f[i]), n -= f[i];
    return res;
}

// decimal string of an __int128, including -2^127; the unsigned overload covers all of [0, 2^128), O(digits)
string to_string128(u128 x) {
    string s;
    do s += char('0' + x % 10); while (x /= 10);
    return string(s.rbegin(), s.rend());
}

void solve() {
    u128 n = powl(10, 17), ans = 0;

    // from OEIS A001629, terms[i] = sum of z(k) for k from 1 to (F_i - 1) inclusive 
    vector<u128> fibs = {1, 2};
    while (fibs.back() < 1e17) {
        int i = fibs.size();
        fibs.push_back(fibs[i - 1] + fibs[i - 2]);
    }
    vector<u128> terms = {0, 1, 2, 5};
    while (terms.size() < fibs.size()) {
        int i = terms.size();
        terms.push_back(terms[i - 1] * 2 + terms[i - 2] - terms[i - 3] * 2 - terms[i - 4]);
    }

    vector<u128> repr = zeckendorf(n);
    u128 ct = 0;
    for (u128 f : repr) {
        ans += terms[distance(fibs.begin(), lower_bound(fibs.begin(), fibs.end(), f))] + ct * f;
        ct++;
    }
    cout << to_string128(ans) << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

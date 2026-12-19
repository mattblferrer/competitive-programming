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

// decimal string of an __int128, including -2^127; the unsigned overload covers all of [0, 2^128), O(digits)
string to_string128(u128 x) {
    string s;
    do s += char('0' + x % 10); while (x /= 10);
    return string(s.rbegin(), s.rend());
}

void solve() {
    ll n, c;
    cin >> n >> c;
    vector<pll> events;
    for (ll i = 0; i < n; i++) {
        ll ai, bi, ci;
        cin >> ai >> bi >> ci;
        events.push_back({ai, ci});
        events.push_back({bi + 1, -ci});
    }
    sort(events.begin(), events.end());
    u128 ans = 0, rate = 0;
    for (ll i = 0; i < 2 * n - 1; i++) {
        rate += events[i].second;
        u128 gap = events[i + 1].first - events[i].first;
        ans += min(rate * gap, c * gap);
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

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

// numeric integral of f over [a, b] by Simpson's rule, O(steps); steps must be even
template <class F>
ld simpson(F f, ld a, ld b, int steps = 1000000) {
    assert(steps % 2 == 0);
    ld h = (b - a) / steps, s = f(a) + f(b);
    for (int i = 1; i < steps; i++) s += f(a + h * i) * ((i & 1) ? 4 : 2);
    return s * h / 3;
}

void solve() {
    ll sz = 0;
    ld blue = (4 - PI) / 4;
    auto h_tri = [&](ld x) {
        return min(x / sz, -sqrtl(1 - (x - 1) * (x - 1)) + 1);
        };

    ll left = 0, right = 1'000'000;
    while (right - left > 1) {
        sz = left + (right - left) / 2;
        if (simpson(h_tri, 0, 1) / blue < 0.001) right = sz;
        else left = sz;
    }
    cout << right << "\n";
}

int main() {
    cout << fixed << setprecision(20);

    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

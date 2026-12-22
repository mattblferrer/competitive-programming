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

// {minimum of (a * i + b) mod m for i in [0, n), the first i reaching it}; n, m > 0, a and b can be negative, O(log m)
// for the maximum, take {x, i} = min_mod_linear(n, m, -a, -b - 1): it is m - 1 - x, reached at i
// the smaller values after x are reached by the shortest jump that goes down by at most x; those jumps are found by
// Euclid's algorithm on the shortest jumps down and up
pll min_mod_linear(ll n, ll m, ll a, ll b) {
    ll up = (a % m + m) % m, x = (b % m + m) % m, i = 0;
    ll down = m - up, i_up = 1, i_down = 1;  // moving i_down steps lowers x by down, moving i_up steps raises it by up
    if (!up) return {x, 0};
    while (true) {
        if (x < down) {  // shorten the jump down to at most x, using jumps up
            if (!up) return {x, i};
            ll t = min((down - x + up - 1) / up, (down - 1) / up);
            down -= t * up, i_down += t * i_up;
            if (x < down) {
                ll s = up / down;
                up -= s * down, i_up += s * i_down;
                continue;
            }
        }
        ll t = min(x / down, (n - 1 - i) / i_down);
        x -= t * down, i += t * i_down;
        if (x >= down || i_down > n - 1 - i) return {x, i};
    }
}

void solve() {
    ll n, m, a, b;
    cin >> n >> m >> a >> b;
    cout << min_mod_linear(n, m, a, b).first << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int t = 1;
    cin >> t;  // comment out for single test
    while (t--) solve();
}

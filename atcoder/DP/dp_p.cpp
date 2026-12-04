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

vector<vector<ll>> adj;

pll dfs(ll u, ll par) {
    ll w = 1, b = 1;
    for (ll v : adj[u]) {
        if (v == par) continue;
        auto [cw, cb] = dfs(v, u);  // child white, child black
        w = (w * (cw + cb)) % MOD;
        b = (b * cw) % MOD;
    }
    return {w, b};
}

void solve() {
    ll n;
    cin >> n;
    adj.resize(n);

    for (ll i = 0; i < n - 1; i++) {
        ll xi, yi;
        cin >> xi >> yi;
        xi--; yi--;
        adj[xi].push_back(yi);
        adj[yi].push_back(xi);
    }
    auto [w, b] = dfs(0, -1);
    cout << (w + b) % MOD << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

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
vector<ll> dp1, dp2;  // 1 = unmatched w children, 2 = matched w children   

void dfs(ll u, ll par) {
    for (ll v : adj[u]) {
        if (v == par) continue;
        dfs(v, u);
        dp1[u] += max(dp1[v], dp2[v]);

    }
    for (ll v : adj[u]) {
        if (v == par) continue;
        dp2[u] = max(dp2[u], 1 + dp1[v] + dp1[u] - max(dp1[v], dp2[v]));
    }
}

void solve() {
    ll n;
    cin >> n;
    adj.resize(n);
    dp1.resize(n);
    dp2.resize(n);

    for (ll i = 0; i < n - 1; i++) {
        ll a, b;
        cin >> a >> b;
        a--; b--;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    dfs(0, -1);
    cout << max(dp1[0], dp2[0]) << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

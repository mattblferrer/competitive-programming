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

ll profile_dp_simple(const vector<string> &g) {
    int n = g.size(), m = n ? g[0].size() : 0;
    vector<ll> dp(1 << m), nd(1 << m);
    dp[0] = 1;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            fill(nd.begin(), nd.end(), 0);
            for (int mask = 0; mask < 1 << m; mask++) {
                if (!dp[mask]) continue;
                ll ways = dp[mask];
                auto add = [&](int to) { nd[to] = (nd[to] + ways) % MOD; };
                int here = mask >> j & 1, rest = mask & ~(1 << j);
                if (g[i][j] == '#') {  // transition: a blocked cell can't already be covered
                    if (!here) add(rest);
                }
                else if (here) {  // transition: covered from above, nothing to place
                    add(rest);
                }
                else {
                    if (i + 1 < n && g[i + 1][j] == '.') add(rest | 1 << j);  // transition: vertical domino
                    if (j + 1 < m && g[i][j + 1] == '.' && !(mask >> (j + 1) & 1))
                        add(rest | 1 << (j + 1));  // transition: horizontal domino
                }
            }
            swap(dp, nd);
        }
    }
    return dp[0];
}

void solve() {
    ll n, m;
    cin >> n >> m;
    vector<string> grid(m);
    for (ll i = 0; i < m; i++) {
        for (ll j = 0; j < n; j++) grid[i] += '.';
    }
    cout << profile_dp_simple(grid);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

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

void solve() {
    ifstream file("3.txt");
    vector<string> grid;
    string line;
    while (file >> line) {
        grid.push_back(line);
    }

    // part 1
    ll ans = 0;
    ll n = grid.size(), m = grid[0].size();
    for (ll i = 0; i < n; i++) {
        for (ll j = 0; j < m; j++) {
            for (ll s = 1; s < min(n - i, m - j); s++) {
                if ((grid[i][j] == '#') && (grid[i + s][j] == '#')
                    && (grid[i][j + s] == '#') && (grid[i + s][j + s] == '#')) {
                    ans++;
                }
            }
        }
    }
    cout << ans << "\n";

    // part 2
    ll ans2 = ans;
    for (ll i = 0; i < n; i++) {
        for (ll j = 0; j < m; j++) {
            for (ll a = 1; a < n - i; a++) {
                for (ll b = 1; b < m - j; b++) {
                    ll x1 = i, y1 = j;
                    ll x2 = i + a, y2 = j + b;
                    ll x3 = i - b, y3 = j + a;
                    ll x4 = i + a - b, y4 = j + a + b;

                    if ((x2 < 0) || (x2 >= n)) continue;
                    if ((y2 < 0) || (y2 >= m)) continue;
                    if ((x3 < 0) || (x3 >= n)) continue;
                    if ((y3 < 0) || (y3 >= m)) continue;
                    if ((x4 < 0) || (x4 >= n)) continue;
                    if ((y4 < 0) || (y4 >= m)) continue;

                    if ((grid[x1][y1] == '#') && (grid[x2][y2] == '#')
                        && (grid[x3][y3] == '#') && (grid[x4][y4] == '#')) {
                        ans2++;
                    }
                }
            }
        }
    }

    cout << ans2 << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

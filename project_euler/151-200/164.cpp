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
    string n = "1";
    for (int i = 0; i < 20; i++) n += '0';
    vector<vector<vector<ll>>> dp(21, vector<vector<ll>>(10, vector<ll>(10)));
    dp[0][0][0] = 1;
    for (int pos = 0; pos < 20; pos++) {
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                for (int next = 0; next <= 9 - i - j; next++) {
                    dp[pos + 1][j][next] += dp[pos][i][j];
                }
            }
        }
    }
    ll ans = 0;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            ans += dp[20][i][j];  // all 20, 19, 18, ..., 1 digit numbers
            ans -= dp[19][i][j];  // subtract 19 digit numbers and below
        }
    }
    cout << ans << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

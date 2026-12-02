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

vector<vector<ll>> multiply(vector<vector<ll>> &a, vector<vector<ll>> &b) {
    vector<vector<ll>> ans(a.size(), vector<ll>(b[0].size()));
    for (ll i = 0; i < a.size(); i++) {
        for (ll j = 0; j < b[0].size(); j++) {
            for (ll k = 0; k < a[0].size(); k++) {
                ans[i][j] = (ans[i][j] + a[i][k] * b[k][j]) % MOD;
            }
        }
    }
    return ans;
}

vector<vector<ll>> pow(vector<vector<ll>> &m, ll n) {
    vector<vector<ll>> ans(m.size(), vector<ll>(m.size()));
    for (ll i = 0; i < m.size(); i++) ans[i][i] = 1;
    while (n) {
        if (n & 1) ans = multiply(ans, m);
        m = multiply(m, m);
        n /= 2;
    }
    return ans;
}

void solve() {
    ll n;
    cin >> n;
    vector<vector<ll>> m = {{19, 7},{6, 20}};
    cout << pow(m, n)[0][0] << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

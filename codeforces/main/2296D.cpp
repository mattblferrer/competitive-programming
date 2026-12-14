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
    ll n;
    cin >> n;
    map<string, set<string>> users;
    set<string> ans;
    for (ll i = 0; i < n; i++) {
        string u;
        ll f;
        cin >> u >> f;
        for (ll j = 0; j < f; j++) {
            string file;
            cin >> file;
            users[file].insert(u);
            if (users[file].size() > 1) ans.insert(file);
        }
    }
    cout << ans.size() << "\n";
    for (string file : ans) cout << file << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

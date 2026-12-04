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
    ifstream file("4.txt");
    vector<string> codes;
    string code;
    while (file >> code) {
        codes.push_back(code);
    }
    ll n = codes.size();

    // part 1
    ll ans = 0;
    string colors = "roygbv";
    vector<string> patts = {"r", "o", "y", "g", "b", "v"};  // patterns
    for (ll i = 1; i < 8; i++) {
        vector<string> new_patts = patts;
        for (string s : patts) {
            for (char color : colors) {
                new_patts.push_back(s + color);
            }
        }
        patts = new_patts;
    }

    for (ll i = 0; i < n; i++) {
        ll csz = codes[i].size();
        if (i % 100 == 0) cout << "processed: " << i << "\n";

        for (string p : patts) {
            bool valid = true;
            for (ll j = 0; j < csz; j++) {
                if (codes[i][j] == '?') continue;
                if (codes[i][j] != p[j % p.size()]) {
                    valid = false;
                    break;
                }
            }
            if (valid) {
                ans += p.size();
                break;
            }
        }
    }
    cout << ans << "\n";

    // part 2
    string total = "";
    for (ll i = 0; i < n; i++) total += codes[i];
    ll ans2 = 0;

    for (ll sz = 1; sz <= total.size(); sz++) {
        bool valid = true;
        for (ll i = 0; i < sz; i++) {
            char c = total[i];
            for (ll j = i; j < total.size(); j += sz) {
                if (total[j] == '?') continue;
                if ((c == '?') && (total[j] != '?')) c = total[j];
                else if (total[j] != c) {
                    valid = false;
                    break;
                }
            }
        }
        if (valid) {
            ans2 = sz;
            break;
        }
    }

    cout << ans2 << "\n";
}

int main() {
    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

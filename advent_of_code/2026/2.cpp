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
    ifstream file("2.txt");
    string in;
    file >> in;
    string s = "roygbv";

    // part 1
    ll pos = 0;
    for (char c : in) {
        ll curr = pos % 6, next = 0;
        for (ll i = 0; i < 6; i++) {
            if (c == s[i]) {
                next = i;
                break;
            }
        }
        if (curr >= next) pos += next - curr + 6;
        else pos += next - curr;
    }
    cout << pos << "\n";

    // part 2
    pos = 0;
    string cmp = "rvbgyo";
    sort(in.begin(), in.end(), [&](char a, char b) {
        ll pos1 = 0, pos2 = 0;
        for (ll i = 0; i < 6; i++) {
            if (cmp[i] == a) pos1 = i;
            if (cmp[i] == b) pos2 = i;
        }
        return pos1 < pos2;
        });
    for (char c : in) {
        ll curr = pos % 6, next = 0;
        for (ll i = 0; i < 6; i++) {
            if (c == s[i]) {
                next = i;
                break;
            }
        }
        if (curr >= next) pos += next - curr + 6;
        else pos += next - curr;
    }
    cout << pos << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

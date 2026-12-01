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
    ifstream file("1.txt");
    map<ll, ll> cnt;
    ll x;
    while (file >> x) cnt[x]++;
    vector<pll> cnt_vec;

    for (auto &[x, c] : cnt) {
        cnt_vec.push_back({c, x});
    }
    sort(cnt_vec.begin(), cnt_vec.end(), greater<pll>());
    ll part1 = 1;
    for (ll i = 0; i < 3; i++) {
        part1 *= cnt_vec[i].second;
    }
    cout << part1 << "\n";

    ll part2 = 1;
    for (ll i = cnt_vec.size() - 1; i >= cnt_vec.size() - 3; i--) {
        part2 *= cnt_vec[i].second;
    }
    cout << part2 << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

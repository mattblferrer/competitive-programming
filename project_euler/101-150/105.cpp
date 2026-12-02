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

vector<ll> get_set(string s) {
    s += ',';
    vector<ll> ans;
    string curr = "";
    for (char c : s) {
        if (c == ',') {
            ans.push_back(stoll(curr));
            curr = "";
        }
        else curr += c;
    }
    return ans;
}

bool set_check(vector<ll> &a) {
    ll n = a.size();
    vector<ll> min_sum(n, INF), max_sum(n);
    set<ll> subsets;
    for (ll i = 1; i < (1 << n); i++) {
        ll curr = 0;
        for (ll j = 0; j < n; j++) {
            if (i & (1 << j)) curr += a[j];
        }
        if (subsets.count(curr)) return false;
        subsets.insert(curr);

        ll bc = __builtin_popcountll(i) - 1;
        min_sum[bc] = min(min_sum[bc], curr);
        max_sum[bc] = max(max_sum[bc], curr);
    }
    for (ll i = 0; i < n - 1; i++) {
        if (max_sum[i] >= min_sum[i + 1]) return false;
    }
    return true;
}

void solve() {
    ifstream file("p105_sets.txt");
    string line;
    vector<vector<ll>> sets;
    while (file >> line) {
        sets.push_back(get_set(line));
    }

    ll ans = 0;
    for (ll i = 0; i < sets.size(); i++) {
        if (set_check(sets[i])) {
            for (ll j = 0; j < sets[i].size(); j++) {
                ans += sets[i][j];
            }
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

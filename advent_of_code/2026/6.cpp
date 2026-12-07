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
    ifstream file("6.txt");
    vector<string> lines;
    string line;
    while (file >> line) {
        lines.push_back(line);
    }
    ll in_sz = lines.size();

    // part 1
    ll ans = 0;
    vector<vector<ll>> adj;
    for (ll i = 0; i < in_sz; i++) {
        line = lines[i];
        line += ',';  // sentinel
        string curr = "";
        ll u = -1, v = -1;

        for (char c : line) {
            if (c == '-') {
                u = stoll(curr);
                if (u >= adj.size()) adj.resize(u + 1);
                curr = "";
            }
            else if (c == ',') {
                v = stoll(curr);
                if (v >= adj.size()) adj.resize(v + 1);
                adj[u].push_back(v);
                adj[v].push_back(u);
                curr = "";
            }
            else curr += c;
        }
    }

    ll n = adj.size() - 1;
    vector<ll> corner_ids;
    for (ll i = 1; i <= n; i++) {
        if (adj[i].size() == 2) corner_ids.push_back(i);
    }

    vector<vector<ll>> dist(4, vector<ll>(n + 1));
    for (ll i = 0; i < 4; i++) {
        queue<ll> q;
        vector<bool> seen(n + 1);
        q.push(corner_ids[i]);
        seen[corner_ids[i]] = true;

        while (!q.empty()) {
            ll u = q.front();
            q.pop();
            for (ll v : adj[u]) {
                if (seen[v]) continue;
                dist[i][v] = dist[i][u] + 1;
                seen[v] = true;
                q.push(v);
            }
        }
    }
    for (ll i = 1; i <= n; i++) {
        set<ll> dist_set;
        for (ll j = 0; j < 4; j++) {
            dist_set.insert(dist[j][i]);
        }
        if (dist_set.size() == 1) {
            ans = i;
            break;
        }
    }
    cout << ans << "\n";

    // part 2
    ll ids = 0;
    for (ll i = 1; i <= 2026; i++) {
        if (adj[i].size()) ids++;
    }
    ll s = sqrtl(ids);

    vector<pll> coords = {{47,30},{29,59},{56,35}};
    vector<vector<ll>> dist2(4, vector<ll>(n + 1));
    for (ll i = 0; i <= 3; i++) {
        ll start = (i == 0) ? 2026 : i;
        queue<ll> q;
        vector<bool> seen(n + 1);
        q.push(start);
        seen[start] = true;

        while (!q.empty()) {
            ll u = q.front();
            q.pop();
            for (ll v : adj[u]) {
                if (seen[v]) continue;
                dist2[i][v] = dist2[i][u] + 1;
                seen[v] = true;
                q.push(v);
            }
        }
    }

    cout << "candidates: " << "\n";
    for (ll i = 1; i <= n; i++) {
        for (ll j = 1; j <= n; j++) {
            vector<ll> dist_vec;
            for (auto &[cx, cy] : coords) {
                dist_vec.push_back(abs(cx - i) + abs(cy - j));
            }

            bool valid = true;
            for (ll k = 1; k <= 3; k++) {
                if (dist_vec[k - 1] != dist2[k][2026]) {
                    valid = false;
                    break;
                }
            }
            if (!valid) continue;
            cout << i << " " << j << "\n";
        }
    }

    cout << "distances: " << "\n";
    cout << dist[0][1] << " " << dist[1][1] << " " << dist[2][1] << " " << dist[3][1] << "\n";
    cout << dist[0][2026] << " " << dist[1][2026] << " " << dist[2][2026] << " " << dist[3][2026] << "\n";
    // from here I used Geogebra
}

int main() {
    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

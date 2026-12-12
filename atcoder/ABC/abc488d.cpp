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

// functional graph v -> f[v]: each component is one cycle with in-trees hanging off it
//   cycles[c]     vertices of cycle c in order, cycles[c][i + 1] = f[cycles[c][i]]
//   cyc[v]        id of the cycle that v reaches; pos[v] = index of v in it, -1 if v is not on a cycle
//   root[v]       first cycle vertex reached from v; depth[v] = steps to get there (0 on a cycle)
//   FunctionalGraph(f)   O(n log n)
//   jump(v, k)           f^k(v) for any k >= 0, O(log n)
//   dist(u, v)           smallest k >= 0 with f^k(u) = v, -1 if there is none, O(log n)
// memory: n ceil(log2 n) ints of jump pointers, about 5n ints, and the cycles (at most n ints)
struct FunctionalGraph {
    int n, LOG = 1;
    vector<int> cyc, pos, root, depth;
    vector<vector<int>> cycles, up;  // up[j][v] = f^(2^j)(v)

    FunctionalGraph(const vector<int> &f): n(f.size()), cyc(n), pos(n, -1), root(n), depth(n) {
        vector<char> state(n);  // 0 unseen, 1 on the current walk, 2 done
        for (int s = 0; s < n; s++) {
            vector<int> walk;
            int v = s;
            while (!state[v]) state[v] = 1, walk.push_back(v), v = f[v];
            if (state[v] == 1) {  // the walk ran into itself: v starts a new cycle
                cycles.emplace_back();
                int u = v;
                do {
                    cyc[u] = cycles.size() - 1, pos[u] = cycles.back().size(), root[u] = u;
                    cycles.back().push_back(u);
                    u = f[u];
                } while (u != v);
            }
            for (int i = walk.size() - 1; i >= 0; i--) {
                int u = walk[i];
                state[u] = 2;
                if (pos[u] < 0) cyc[u] = cyc[f[u]], root[u] = root[f[u]], depth[u] = depth[f[u]] + 1;
            }
        }
        while ((1 << LOG) < n) LOG++;
        up.assign(LOG, f);
        for (int j = 1; j < LOG; j++) for (int v = 0; v < n; v++) up[j][v] = up[j - 1][up[j - 1][v]];
    }

    int jump(int v, ll k) const {
        if (k >= depth[v]) {
            auto &c = cycles[cyc[v]];
            return c[(pos[root[v]] + (k - depth[v])) % c.size()];
        }
        for (int j = 0; k; j++, k >>= 1) if (k & 1) v = up[j][v];
        return v;
    }

    ll dist(int u, int v) const {
        if (pos[v] >= 0) {
            if (cyc[u] != cyc[v]) return -1;
            int L = cycles[cyc[v]].size();
            return depth[u] + (pos[v] - pos[root[u]] + L) % L;
        }
        if (root[u] != root[v] || depth[u] < depth[v]) return -1;
        return jump(u, depth[u] - depth[v]) == v ? depth[u] - depth[v] : -1;
    }
};

void solve() {
    int n;
    cin >> n;
    vector<int> p(n);
    for (int i = 0; i < n; i++) {
        cin >> p[i];
        p[i]--;
    }

    FunctionalGraph fg(p);
    vector<int> anc(n);
    for (int i = 0; i < n; i++) {
        anc[i] = fg.jump(i, INF);
    }
    map<int, int> cnt;
    for (int i = 0; i < n; i++) {
        cnt[anc[i]]++;
    }
    ll ans = 0;
    for (auto &[a, c] : cnt) {
        ans += ((ll)c * (c - 1)) / 2;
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

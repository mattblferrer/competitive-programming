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
const ll MOD = 998'244'353;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

#ifdef LOCAL
#define dbg(x) cerr << #x << " = " << (x) << '\n'
#else
#define dbg(x)
#endif

// edges are added one by one: res[i] = the smallest t such that the ends of edge i are strongly connected using only
// the first t edges, m + 1 if they never are, O(n + m log m)
// to follow the components, unite the ends of every edge with res[i] = t in a DSU at time t
// divide and conquer on t: the edges inside a component of the first mid edges go left, the others go right with the
// components contracted; the SCCs (Tarjan, as in SCC above) share flat arrays instead of building an SCC each time
vector<int> incremental_scc(int n, const vector<pair<int, int>> &edges) {
    int m = edges.size();
    vector<int> res(m), id(n, -1), old(n), start(n + 1), ptr(n), to(m), num(n), low(n), comp(n), st, call;
    vector<array<int, 3>> es(m);  // {u, v, index}
    for (int i = 0; i < m; i++) es[i] = {edges[i].first, edges[i].second, i};
    auto go = [&](auto &self, int lo, int hi, int l, int r) -> void {  // the answers of es[l, r) are in [lo, hi]
        if (l == r) return;
        if (lo == hi) {
            for (int i = l; i < r; i++) res[es[i][2]] = lo;
            return;
        }
        int mid = hi > m ? m : (lo + hi) / 2, k = 0;  // first split off the edges that are never in a component
        for (int i = l; i < r; i++) for (int j : {0, 1}) {  // renumber the vertices in use as 0..k-1
            int &v = es[i][j];
            if (id[v] == -1) old[k] = v, id[v] = k++;
            v = id[v];
        }
        for (int u = 0; u < k; u++) id[old[u]] = -1, num[u] = 0, comp[u] = -1;
        fill(start.begin(), start.begin() + k + 1, 0);  // the edges u -> to[start[u]..start[u + 1])
        for (int i = l; i < r; i++) if (es[i][2] < mid) start[es[i][0]]++;
        for (int u = 0; u < k; u++) start[u + 1] += start[u];
        for (int i = l; i < r; i++) if (es[i][2] < mid) to[--start[es[i][0]]] = es[i][1];
        int timer = 0, count = 0;
        auto enter = [&](int u) { num[u] = low[u] = ++timer, ptr[u] = start[u], st.push_back(u), call.push_back(u); };
        for (int s = 0; s < k; s++) {
            if (!num[s]) enter(s);
            while (!call.empty()) {
                int u = call.back();
                if (ptr[u] < start[u + 1]) {
                    int v = to[ptr[u]++];
                    if (!num[v]) enter(v);
                    else if (comp[v] == -1) low[u] = min(low[u], num[v]);
                    continue;
                }
                call.pop_back();
                if (!call.empty()) low[call.back()] = min(low[call.back()], low[u]);
                if (low[u] < num[u]) continue;
                while (comp[u] == -1) comp[st.back()] = count, st.pop_back();
                count++;
            }
        }
        int cut = partition(es.begin() + l, es.begin() + r, [&](const array<int, 3> &e) {
            return e[2] < mid && comp[e[0]] == comp[e[1]];
        }) - es.begin();
        for (int i = cut; i < r; i++) es[i][0] = comp[es[i][0]], es[i][1] = comp[es[i][1]];
        self(self, lo, mid, l, cut);
        self(self, mid + 1, hi, cut, r);
    };
    go(go, 1, m + 1, 0, m);
    return res;
}

// disjoint set union with path compression and union by size
//   DSU(n)        n singleton sets {0}, ..., {n - 1}, O(n)
//   find(a)       representative of a's set, O(alpha(n)) amortized
//   unite(a, b)   merge the sets of a and b; false if already in the same set, O(alpha(n))
//   same(a, b)    whether a and b are in the same set, O(alpha(n))
//   size(a)       number of elements in a's set, O(alpha(n))
//   groups()      the elements of every set, O(n alpha(n))
//   comps         current number of sets
// memory: 2n ints (8n bytes)
struct DSU {
    vector<int> parent, sz;
    int comps;

    DSU(int n = 0): parent(n), sz(n, 1), comps(n) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int a) {
        if (parent[a] == a) return a;
        return parent[a] = find(parent[a]);
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        comps--;
        return true;
    }

    bool same(int a, int b) { return find(a) == find(b); }
    int size(int a) { return sz[find(a)]; }

    vector<vector<int>> groups() {
        vector<vector<int>> at(parent.size()), res;
        for (int a = 0; a < (int)parent.size(); a++) at[find(a)].push_back(a);
        for (auto &g : at) if (!g.empty()) res.push_back(move(g));
        return res;
    }
};

void solve() {
    ll n, m;
    cin >> n >> m;
    vector<ll> x(n);
    for (ll i = 0; i < n; i++) cin >> x[i];
    vector<pair<int, int>> edges(m);
    for (auto &[a, b] : edges) cin >> a >> b;
    vector<int> res = incremental_scc(n, edges);
    vector<vector<int>> at(m + 2);
    for (ll i = 0; i < m; i++) at[res[i]].push_back(i);
    DSU dsu(n);
    ll ans = 0;
    for (ll t = 1; t <= m; t++) {
        for (int i : at[t]) {
            ll a = dsu.find(edges[i].first), b = dsu.find(edges[i].second);
            if (!dsu.unite(a, b)) continue;
            ans = (ans + x[a] * x[b]) % MOD;
            x[dsu.find(a)] = (x[a] + x[b]) % MOD;
        }
        cout << ans << "\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

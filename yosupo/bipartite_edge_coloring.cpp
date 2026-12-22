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

// maximum bipartite matching (Hopcroft-Karp); left vertices 0..n-1, right vertices 0..m-1
// after max_matching: l[u] = right match of u, r[v] = left match of v, -1 if unmatched
//   HopcroftKarp(n, m)    empty graph, O(n + m)
//   add_edge(u, v)        add the edge from left u to right v, O(1)
//   max_matching()        size of the maximum matching, O(E sqrt V)
//   min_vertex_cover()    minimum vertex cover as {left vertices, right vertices} (Konig);
//                         call max_matching first, O(V + E)
// memory: 4 bytes per edge, about 36 per left vertex and 4 per right vertex
struct HopcroftKarp {
    int n, m;
    vector<vector<int>> adj;
    vector<int> l, r, dist;

    HopcroftKarp(int n = 0, int m = 0): n(n), m(m), adj(n), l(n, -1), r(m, -1), dist(n) {}

    void add_edge(int u, int v) { adj[u].push_back(v); }

    bool bfs() {  // build the layers; true if an augmenting path exists
        queue<int> q;
        for (int u = 0; u < n; u++) {
            dist[u] = l[u] == -1 ? 0 : -1;
            if (l[u] == -1) q.push(u);
        }
        bool found = false;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                if (r[v] == -1) found = true;
                else if (dist[r[v]] == -1) {
                    dist[r[v]] = dist[u] + 1;
                    q.push(r[v]);
                }
            }
        }
        return found;
    }

    bool dfs(int s) {  // augment from left s along the layers; call holds {left vertex, index of the edge tried}
        vector<pair<int, int>> call{{s, 0}};
        while (!call.empty()) {
            auto [u, i] = call.back();
            if (i == (int)adj[u].size()) {  // dead end: never try u again this phase
                dist[u] = -1;
                call.pop_back();
                if (!call.empty()) call.back().second++;
                continue;
            }
            int v = adj[u][i];
            if (r[v] == -1) {  // free right vertex: flip the matching along the whole path
                for (auto [x, j] : call) {
                    l[x] = adj[x][j];
                    r[adj[x][j]] = x;
                }
                return true;
            }
            if (dist[r[v]] == dist[u] + 1) call.push_back({r[v], 0});
            else call.back().second++;
        }
        return false;
    }

    int max_matching() {
        int res = 0;
        while (bfs()) {
            for (int u = 0; u < n; u++) if (l[u] == -1 && dfs(u)) res++;
        }
        return res;
    }

    pair<vector<int>, vector<int>> min_vertex_cover() {
        vector<char> vis_l(n, false), vis_r(m, false);
        vector<int> st;  // alternating paths from the free left vertices
        for (int s = 0; s < n; s++) {
            if (l[s] != -1) continue;
            vis_l[s] = true;
            st.push_back(s);
        }
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (int v : adj[u]) {
                if (vis_r[v]) continue;
                vis_r[v] = true;
                if (r[v] != -1 && !vis_l[r[v]]) {
                    vis_l[r[v]] = true;
                    st.push_back(r[v]);
                }
            }
        }
        vector<int> left, right;
        for (int u = 0; u < n; u++) if (!vis_l[u]) left.push_back(u);
        for (int v = 0; v < m; v++) if (vis_r[v]) right.push_back(v);
        return {left, right};
    }
};

// proper edge coloring of a bipartite multigraph (edges {left, right}, n left and m right vertices) with D = max degree
// colors, the fewest possible (Konig), using HopcroftKarp above: returns {D, color of each edge}, O(E sqrt V log D)
// vertices of small degree are merged and dummy edges added until every degree is D; then an odd D gives one color to a
// perfect matching, and an even D splits the edges into two graphs of degree D / 2 by walking along closed trails
pair<int, vector<int>> edge_coloring(int n, int m, const vector<pair<int, int>> &edges) {
    int E = edges.size(), D = 0, k = 0, colors = 0;
    vector<int> deg[2] = {vector<int>(n), vector<int>(m)}, id[2], load[2];
    for (auto [u, v] : edges) D = max({D, ++deg[0][u], ++deg[1][v]});
    if (!D) return {0, {}};
    for (int s : {0, 1}) {  // id = merged vertex, load = its degree; two neighbouring loads add up to more than D
        for (int d : deg[s]) {
            if (load[s].empty() || load[s].back() + d > D) load[s].push_back(0);
            load[s].back() += d;
            id[s].push_back(load[s].size() - 1);
        }
        k = max(k, (int)load[s].size());
    }
    vector<array<int, 2>> e;
    for (auto [u, v] : edges) e.push_back({id[0][u], id[1][v]});
    for (int s : {0, 1}) load[s].resize(k);
    for (int u = 0, v = 0; u < k; u++) {
        for (; load[0][u] < D; load[0][u]++) {
            while (load[1][v] == D) v++;
            e.push_back({u, v}), load[1][v]++;
        }
    }
    vector<int> color(e.size()), all(e.size());
    iota(all.begin(), all.end(), 0);
    vector<char> used(e.size());
    auto solve = [&](auto &self, vector<int> ids, int d) -> void {  // ids = edges of a d-regular graph
        if (d % 2) {
            HopcroftKarp hk(k, k);
            for (int i : ids) hk.add_edge(e[i][0], e[i][1]);
            hk.max_matching();
            vector<int> rest;
            for (int i : ids) {
                int &v = hk.l[e[i][0]];
                if (v == e[i][1]) color[i] = colors, v = -1;  // only one of several parallel edges
                else rest.push_back(i);
            }
            colors++, d--;
            swap(ids, rest);
        }
        if (!d) return;
        vector<vector<int>> adj(2 * k);
        for (int i : ids) adj[e[i][0]].push_back(i), adj[k + e[i][1]].push_back(i);
        vector<int> half[2];  // edges walked left to right, and right to left
        for (int i : ids) used[i] = false;
        for (int s = 0; s < k; s++) {
            for (int u = s; !adj[u].empty();) {  // all degrees are even, so the walk can only get stuck back at s
                int i = adj[u].back(), right = u >= k;
                adj[u].pop_back();
                if (used[i]) continue;
                used[i] = true;
                half[right].push_back(i);
                u = right ? e[i][0] : k + e[i][1];
            }
        }
        for (auto &h : half) self(self, h, d / 2);
    };
    solve(solve, all, D);
    color.resize(E);
    return {D, color};
}

void solve() {
    ll l, r, m;
    cin >> l >> r >> m;
    vector<pair<int, int>> edges(m);
    for (auto &[a, b] : edges) cin >> a >> b;
    auto [k, color] = edge_coloring(l, r, edges);
    cout << k << "\n";
    for (ll i = 0; i < m; i++) cout << color[i] << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

// Contents
//   topo_sort       Kahn's algorithm, O(V + E); returns vertices in topological order
//   dijkstra        single-source shortest paths and parents, non-negative weights only, O((V + E) log E)
//   get_path        vertices of the path from the source to t, from the parents of dijkstra / bellman_ford
//   bellman_ford    single-source shortest paths with negative weights; -INF where a negative cycle leads, O(VE)
//   floyd_warshall  all-pairs shortest paths from {u, v, w} edges; -INF through a negative cycle, O(n^3)
//   zero_one_bfs    shortest paths from s when every edge weight is 0 or 1 (0-1 BFS), INF if unreachable
//   RangeEdgeGraph  graph with edges from / to whole ranges of vertices, O(log n) edges each; run dijkstra on its adj
//   min_mean_cycle  smallest average edge weight over all directed cycles (Karp)

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pll = pair<ll, ll>;
const ll INF = 2e18;

// Kahn's algorithm, O(V + E); returns vertices in topological order,
// or an empty vector if the graph has a cycle
vector<int> topo_sort(const vector<vector<int>> &adj_list) {
    int n = adj_list.size();
    vector<int> indeg(n), order;
    for (auto &edges : adj_list) {
        for (int v : edges) indeg[v]++;
    }
    for (int u = 0; u < n; u++) {
        if (!indeg[u]) order.push_back(u);
    }
    for (int i = 0; i < (int)order.size(); i++) {
        for (int v : adj_list[order[i]]) {
            if (--indeg[v] == 0) order.push_back(v);
        }
    }
    if ((int)order.size() < n) return {};
    return order;
}

// single-source shortest paths, non-negative weights only; adj[u] = {v, w}, O((V + E) log E)
// returns {dist, par}: dist[v] = INF if v is unreachable, par[v] = previous vertex on a shortest path (-1 for s and
// unreachable vertices); get_path below rebuilds the path
pair<vector<ll>, vector<int>> dijkstra(const vector<vector<pair<int, ll>>> &adj, int s) {
    int n = adj.size();
    vector<ll> dist(n, INF);
    vector<int> par(n, -1);
    priority_queue<pll, vector<pll>, greater<pll>> pq;
    dist[s] = 0;
    pq.push({0, s});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d != dist[u]) continue;
        for (auto [v, w] : adj[u]) {
            if (d + w < dist[v]) {
                dist[v] = d + w, par[v] = u;
                pq.push({dist[v], v});
            }
        }
    }
    return {dist, par};
}

// vertices of the path from the source to t, from the par of dijkstra or bellman_ford; t must be reachable (with a
// finite distance), O(path length)
vector<int> get_path(const vector<int> &par, int t) {
    vector<int> path;
    for (int v = t; v != -1; v = par[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    return path;
}

// single-source shortest paths, negative weights allowed; edges are {u, v, w} for u -> v, O(VE)
// returns {dist, par} like dijkstra: dist[v] = INF if v is unreachable, -INF if a negative cycle reachable from s
// leads to v (no shortest path), else the distance
// n - 1 rounds of relaxing every edge settle all finite distances, so a relaxation in round n means a negative
// cycle; those vertices and everything reachable from them get -INF
pair<vector<ll>, vector<int>> bellman_ford(int n, const vector<array<ll, 3>> &edges, int s) {
    vector<ll> dist(n, INF);
    vector<int> par(n, -1);
    dist[s] = 0;
    for (int i = 0; i < n; i++) {
        bool changed = false;
        for (auto [u, v, w] : edges) {
            if (dist[u] == INF || dist[u] == -INF || dist[u] + w >= dist[v]) continue;
            dist[v] = i < n - 1 ? dist[u] + w : -INF;
            par[v] = u;
            changed = true;
        }
        if (!changed) return {dist, par};  // converged early: no negative cycle
    }
    for (int i = 0; i < n; i++)
        for (auto [u, v, w] : edges) if (dist[u] == -INF) dist[v] = -INF;
    return {dist, par};
}

// all-pairs shortest paths; edges are {u, v, w} for u -> v (repeats and zero or negative weights are fine), O(n^3)
// returns d: d[i][j] = INF if j is unreachable from i, -INF if a path from i to j can pass through a negative cycle
vector<vector<ll>> floyd_warshall(int n, const vector<array<ll, 3>> &edges) {
    vector<vector<ll>> d(n, vector<ll>(n, INF));
    for (int i = 0; i < n; i++) d[i][i] = 0;
    for (auto [u, v, w] : edges) d[u][v] = min(d[u][v], w);
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            if (d[i][k] == INF) continue;
            for (int j = 0; j < n; j++)
                if (d[k][j] != INF) d[i][j] = min(d[i][j], max(d[i][k] + d[k][j], -INF));  // max: no overflow
        }
    }
    for (int k = 0; k < n; k++) {
        if (d[k][k] >= 0) continue;  // k is on a negative cycle
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) if (d[i][k] != INF && d[k][j] != INF) d[i][j] = -INF;
    }
    return d;
}

// shortest paths from s when every edge weight is 0 or 1 (0-1 BFS), INF if unreachable, O(V + E)
// adj[u] = {v, w}
vector<ll> zero_one_bfs(const vector<vector<pair<int, int>>> &adj, int s) {
    vector<ll> dist(adj.size(), INF);
    deque<int> q;
    dist[s] = 0;
    q.push_back(s);
    while (!q.empty()) {
        int u = q.front();
        q.pop_front();
        for (auto [v, w] : adj[u]) {
            if (dist[u] + w >= dist[v]) continue;
            dist[v] = dist[u] + w;
            if (w) q.push_back(v);
            else q.push_front(v);
        }
    }
    return dist;
}

// graph with edges from or to whole ranges of vertices (two segment trees of weight 0 edges: one climbs from each
// vertex to the ranges containing it, the other descends from a range to its vertices)
// run dijkstra(g.adj, s) above: vertices 0..n-1 keep their numbers, so dist[0..n-1] are the answers; every weight in
// adj is 0 or one that was passed in, so the graph also suits a 0-1 BFS
//   RangeEdgeGraph(n)                 n vertices, no edges, O(n)
//   add_edge(u, v, w)                 edge u -> v, O(1)
//   from_range(l, r, v, w)            edge u -> v for every u in [l, r), O(log n)
//   to_range(u, l, r, w)              edge u -> v for every v in [l, r), O(log n)
//   range_to_range(l, r, a, b, w)     edge u -> v for every u in [l, r) and v in [a, b), O(log n)
// memory: 3n vertices (24 bytes each) and 4n edges, then 16 bytes per edge added
struct RangeEdgeGraph {
    int n;
    vector<vector<pair<int, ll>>> adj;  // the vertices, the climbing tree, the descending tree, then extra vertices

    int up(int i) const { return i >= n ? i - n : n + i; }  // tree node i is a leaf if i >= n
    int down(int i) const { return i >= n ? i - n : 2 * n + i; }

    RangeEdgeGraph(int n = 0): n(n), adj(3 * n) {
        for (int i = 1; i < n; i++) {
            for (int c : {2 * i, 2 * i + 1}) {
                adj[up(c)].push_back({up(i), 0});
                adj[down(i)].push_back({down(c), 0});
            }
        }
    }

    void add_edge(int u, int v, ll w) { adj[u].push_back({v, w}); }

    void from_range(int l, int r, int v, ll w) {
        for (l += n, r += n; l < r; l /= 2, r /= 2) {
            if (l & 1) add_edge(up(l++), v, w);
            if (r & 1) add_edge(up(--r), v, w);
        }
    }

    void to_range(int u, int l, int r, ll w) {
        for (l += n, r += n; l < r; l /= 2, r /= 2) {
            if (l & 1) add_edge(u, down(l++), w);
            if (r & 1) add_edge(u, down(--r), w);
        }
    }

    void range_to_range(int l, int r, int a, int b, ll w) {
        int x = adj.size();
        adj.emplace_back();
        from_range(l, r, x, w);
        to_range(x, a, b, 0);
    }
};

// smallest average edge weight over all directed cycles (Karp), INF if the graph is acyclic, O(VE)
// edges are {u, v, w} for u -> v
ld min_mean_cycle(int n, const vector<array<ll, 3>> &edges) {
    vector<vector<ll>> dp(n + 1, vector<ll>(n, INF));
    fill(dp[0].begin(), dp[0].end(), 0);
    for (int k = 1; k <= n; k++) {
        for (auto &[u, v, w] : edges) {
            if (dp[k - 1][u] < INF) dp[k][v] = min(dp[k][v], dp[k - 1][u] + w);
        }
    }
    ld best = INF;
    for (int u = 0; u < n; u++) {
        if (dp[n][u] == INF) continue;
        ld worst = -INF;
        for (int k = 0; k < n; k++) {
            if (dp[k][u] < INF) worst = max(worst, (ld)(dp[n][u] - dp[k][u]) / (n - k));
        }
        best = min(best, worst);
    }
    return best;
}

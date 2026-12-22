// Contents
//   Flow                Dinic's algorithm, O(V^2 E)
//   BoundedFlow         flow where each edge has a lower and an upper bound: circulation, max flow, min flow;
//                       uses Flow above
//   GomoryHu            all-pairs max flow on an undirected graph (Gomory-Hu tree), uses Flow above
//   max_weight_closure  best set of vertices where choosing u forces choosing v (project selection), uses Flow above

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pll = pair<ll, ll>;
const ll INF = 2e18;

// Dinic's algorithm, O(V^2 E); O(E sqrt V) on unit networks (e.g. bipartite matching), O(E min(sqrt E, V^(2/3)))
// with unit capacities
// after max_flow: e[id].f is the flow on edge id (returned by add_edge), and in_cut(v) says whether v is on the
// source side of a min cut
//   Flow(n)                      empty network on n vertices (0-indexed), O(n)
//   add_edge(u, v, cap, rcap)    add the directed edge u -> v with capacity cap (and rcap from v to u, default 0),
//                                returns its id, O(1)
//   add_undirected(u, v, cap)    add the undirected edge u - v with capacity cap, returns its id, O(1)
//   max_flow(s, t)               max flow from s to t
//   in_cut(v)                    after max_flow: true if v is on the source side of a min cut, O(1)
// memory: 56 bytes per edge (two 24-byte Edge entries and their two adjacency ints) and 32 per vertex
struct Flow {
    struct Edge { int to; ll cap, f; };
    vector<Edge> e;  // e[id ^ 1] is the reverse edge of e[id]
    vector<vector<int>> adj;  // edge ids leaving each vertex
    vector<int> level, ptr;

    Flow(int n = 0): adj(n), level(n), ptr(n) {}

    int add_edge(int u, int v, ll cap, ll rcap = 0) {
        adj[u].push_back(e.size()); e.push_back({v, cap, 0});
        adj[v].push_back(e.size()); e.push_back({u, rcap, 0});
        return e.size() - 2;
    }

    int add_undirected(int u, int v, ll cap) { return add_edge(u, v, cap, cap); }

    bool in_cut(int v) const { return level[v] != -1; }

    bool bfs(int s, int t) {  // build the level graph from s; true if t is reachable
        fill(level.begin(), level.end(), -1);
        level[s] = 0;
        queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int id : adj[u]) {
                if (e[id].cap > e[id].f && level[e[id].to] == -1) {
                    level[e[id].to] = level[u] + 1;
                    q.push(e[id].to);
                }
            }
        }
        return level[t] != -1;
    }

    ll dfs(int s, int t, ll pushed) {  // push flow along one path of the level graph; iterative, path = edge ids
        vector<int> path;
        for (int u = s; pushed;) {
            if (u == t) {
                for (int id : path) pushed = min(pushed, e[id].cap - e[id].f);
                for (int id : path) e[id].f += pushed, e[id ^ 1].f -= pushed;
                return pushed;
            }
            int &i = ptr[u];
            while (i < (int)adj[u].size() &&
                   (level[e[adj[u][i]].to] != level[u] + 1 || e[adj[u][i]].cap == e[adj[u][i]].f)) i++;
            if (i < (int)adj[u].size()) {
                path.push_back(adj[u][i]);
                u = e[adj[u][i]].to;
            } else {  // dead end: back up one edge and skip it from now on
                if (path.empty()) return 0;
                u = e[path.back() ^ 1].to;
                path.pop_back();
                ptr[u]++;
            }
        }
        return 0;
    }

    ll max_flow(int s, int t) {
        ll f = 0;
        while (bfs(s, t)) {
            fill(ptr.begin(), ptr.end(), 0);
            while (ll pushed = dfs(s, t, INF)) f += pushed;
        }
        return f;
    }
};

// flow where every edge must carry between lo and hi units, uses Flow above
// call only ONE of circulation, max_flow and min_flow, and only once per object
//   BoundedFlow(n)             empty network on n vertices (0-indexed), O(n)
//   add_edge(u, v, lo, hi)     add the directed edge u -> v with 0 <= lo <= hi, returns its id (0, 1, ...), O(1)
//   flow(id)                   flow on edge id, after one of the calls below succeeded, O(1)
//   circulation()              true if some flow is balanced at every vertex, one max flow
//   max_flow(s, t)             largest flow from s to t, -1 if no flow of value >= 0 meets the bounds, two max flows
//   min_flow(s, t)             smallest flow (>= 0) from s to t, -1 if there is none, two max flows
// how it works: lo units are forced through each edge, and a new source and sink repair the balance of every vertex; an
// s-t flow is a circulation with an extra edge t -> s
// memory: 64 bytes per edge and 40 per vertex
struct BoundedFlow {
    int n;
    Flow g;  // vertices n and n + 1 are the new source and sink, n + 2 limits min_flow; edge id is g.e[2 * id]
    vector<ll> low, excess;

    BoundedFlow(int n = 0): n(n), g(n + 3), excess(n) {}

    int add_edge(int u, int v, ll lo, ll hi) {
        low.push_back(lo);
        excess[v] += lo, excess[u] -= lo;
        return g.add_edge(u, v, hi - lo) / 2;
    }

    ll flow(int id) const { return low[id] + g.e[2 * id].f; }

    bool circulation() {
        ll need = 0;
        for (int v = 0; v < n; v++) {
            if (excess[v] > 0) g.add_edge(n, v, excess[v]), need += excess[v];
            if (excess[v] < 0) g.add_edge(v, n + 1, -excess[v]);
        }
        return g.max_flow(n, n + 1) == need;
    }

    ll any_flow(int s, int t) {  // value of some valid flow, -1 if none
        int id = g.add_edge(t, s, INF);
        if (!circulation()) return -1;
        ll f = g.e[id].f;
        for (int i : {id, id ^ 1}) g.e[i].cap = g.e[i].f = 0;
        return f;
    }

    ll max_flow(int s, int t) {
        ll f = any_flow(s, t);
        return f < 0 ? -1 : f + g.max_flow(s, t);
    }

    ll min_flow(int s, int t) {  // cancel as much of the flow as possible, but no more than all of it
        ll f = any_flow(s, t);
        if (f < 0) return -1;
        g.add_edge(n + 2, t, f);
        return f - g.max_flow(n + 2, s);
    }
};

// all-pairs max flow on an undirected graph (Gomory-Hu tree), uses Flow above
// build g with add_undirected; the flows stored in g are reset
//   GomoryHu(g)      build the tree with n - 1 max flows, O(V^3 E)
//   query(s, t)      max flow between s and t, O(V)
// memory: 16 bytes per vertex, besides the Flow
struct GomoryHu {
    int n;
    vector<int> dep, par;
    vector<ll> w;  // w[v] = capacity of the tree edge from v to par[v]

    GomoryHu(Flow &g): n(g.adj.size()), dep(n, 0), par(n, 0), w(n, 0) {
        for (int u = 1; u < n; u++) {
            for (auto &ed : g.e) ed.f = 0;
            w[u] = g.max_flow(u, par[u]);
            for (int v = u + 1; v < n; v++)
                if (g.in_cut(v) && par[v] == par[u]) par[v] = u;
            dep[u] = dep[par[u]] + 1;
        }
    }

    ll query(int s, int t) const {
        ll ans = INF;
        while (s != t) {
            if (dep[s] < dep[t]) swap(s, t);
            ans = min(ans, w[s]);
            s = par[s];
        }
        return ans;
    }
};

// project selection: choose vertices with the largest total weight, where {u, v} in needs means "if you choose u, you
// must also choose v"; returns {total weight, chosen vertices}, one max flow on n + 2 vertices (uses Flow above)
// a project has its profit as weight and a tool has minus its cost; choosing nothing is allowed, so the total is >= 0
// how it works: the min cut pays for the positive weights left out and the negative ones taken
pair<ll, vector<int>> max_weight_closure(const vector<ll> &w, const vector<pair<int, int>> &needs) {
    int n = w.size();
    Flow g(n + 2);
    ll total = 0;
    for (int v = 0; v < n; v++) {
        if (w[v] > 0) g.add_edge(n, v, w[v]), total += w[v];
        else if (w[v] < 0) g.add_edge(v, n + 1, -w[v]);
    }
    for (auto [u, v] : needs) g.add_edge(u, v, INF);
    total -= g.max_flow(n, n + 1);
    vector<int> chosen;
    for (int v = 0; v < n; v++) if (g.in_cut(v)) chosen.push_back(v);
    return {total, chosen};
}

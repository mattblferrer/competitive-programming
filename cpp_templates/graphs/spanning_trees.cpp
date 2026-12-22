// Contents
//   kruskal              minimum spanning forest (Kruskal), edges are {u, v, w}
//   KruskalTree          Kruskal reconstruction tree: minimax paths, and components under a weight limit as ranges
//   Arborescence         minimum spanning arborescence (Chu-Liu/Edmonds)
//   manhattan_mst_edges  at most 4n candidate edges {i, j, w} containing a Manhattan MST; pass them to kruskal

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pll = pair<ll, ll>;
const ll INF = 2e18;

// minimum spanning forest (Kruskal), edges are {u, v, w}; returns {total weight, indices of the chosen edges},
// O(E log E)
pair<ll, vector<int>> kruskal(int n, const vector<array<ll, 3>> &edges) {
    vector<int> p(n), order(edges.size()), chosen;
    iota(p.begin(), p.end(), 0);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int a, int b) { return edges[a][2] < edges[b][2]; });
    auto find = [&](int x) {  // path halving, no recursion
        while (p[x] != x) x = p[x] = p[p[x]];
        return x;
    };
    ll total = 0;
    for (int i : order) {
        int u = find(edges[i][0]), v = find(edges[i][1]);
        if (u == v) continue;
        p[u] = v;
        total += edges[i][2];
        chosen.push_back(i);
    }
    return {total, chosen};
}

// Kruskal reconstruction tree: the vertices are the leaves, and each merge made by Kruskal is a new node whose
// children are the two components it joined; val is nondecreasing on the way up, and the LCA of u and v is the merge
// that first connected them. For maximin paths and edges of weight >= x, negate the weights
//   KruskalTree(n, edges)   build from edges {u, v, w} (the graph can be disconnected), O(E log E + n log n)
//   bottleneck(u, v)        smallest possible maximum edge weight on a path u - v (u != v), INF if none, O(log n)
//   component(u, x)         {l, r}: order[l..r) are the vertices reachable from u by edges of weight <= x, O(log n)
//   order                   the vertices in leaf order: put values in this order to query components as ranges
//   val[x], ch[x]           weight and the two children of node x (leaves 0..n-1 have val -INF and children -1);
//                           children come before parents, so a loop over x = n, n + 1, ... is a bottom-up tree DP
//   lo[x], hi[x]            order[lo[x]..hi[x]) are the leaves below node x
// memory: about 32 + 8 log2(2n) bytes per vertex, plus a copy of the edges during the build
struct KruskalTree {
    vector<ll> val;
    vector<array<int, 2>> ch;
    vector<int> order, lo, hi;
    vector<vector<int>> up;  // up[j][x] = 2^j-th ancestor of x, a root is its own parent

    KruskalTree(int n, vector<array<ll, 3>> edges): val(n, -INF), ch(n, {-1, -1}), order(n) {
        sort(edges.begin(), edges.end(), [](auto &a, auto &b) { return a[2] < b[2]; });
        vector<int> p(n), sz(n, 1);  // p = DSU whose roots are the tops of the current trees
        iota(p.begin(), p.end(), 0);
        auto find = [&](int x) {
            while (p[x] != x) x = p[x] = p[p[x]];
            return x;
        };
        up.assign(1, p);
        for (auto [u, v, w] : edges) {
            int a = find(u), b = find(v), x = val.size();
            if (a == b) continue;
            p[a] = p[b] = up[0][a] = up[0][b] = x;
            p.push_back(x), up[0].push_back(x);
            val.push_back(w), ch.push_back({a, b}), sz.push_back(sz[a] + sz[b]);
        }
        int m = val.size(), pos = 0;
        lo.resize(m), hi.resize(m);
        for (int x = m - 1; x >= 0; x--) {  // parents first; a parent has already set lo of its children
            if (up[0][x] == x) lo[x] = pos, pos += sz[x];
            hi[x] = lo[x] + sz[x];
            if (x < n) order[lo[x]] = x;
            else lo[ch[x][0]] = lo[x], lo[ch[x][1]] = lo[x] + sz[ch[x][0]];
        }
        for (int j = 0; 2 << j < m; j++) {
            up.push_back(up[j]);
            for (int x = 0; x < m; x++) up[j + 1][x] = up[j][up[j][x]];
        }
    }

    ll bottleneck(int u, int v) const {
        auto has = [&](int x) { return lo[x] <= lo[v] && lo[v] < hi[x]; };
        for (int j = (int)up.size() - 1; j >= 0; j--) if (!has(up[j][u])) u = up[j][u];
        u = up[0][u];
        return has(u) ? val[u] : INF;
    }

    pair<int, int> component(int u, ll x) const {
        for (int j = (int)up.size() - 1; j >= 0; j--) if (val[up[j][u]] <= x) u = up[j][u];
        return {lo[u], hi[u]};
    }
};

// minimum spanning arborescence (Chu-Liu/Edmonds, Tarjan's version with mergeable heaps): every vertex is reachable
// from root by chosen edges; call find_min only once per object, since it uses up the heaps
//   Arborescence(n)     empty graph on n vertices, O(n)
//   add_edge(u, v, w)   add the directed edge u -> v, returns its id, O(log E)
//   find_min(root)      for each vertex, the id of the edge entering it (-1 for root); empty if impossible, O(E log E);
//                       the total weight is the sum of e[id].w over them
// find_min follows cheapest entering edges from each vertex until it reaches the root's tree or closes a cycle; a cycle
// is contracted (DSU) with its heaps merged and charged its chosen weights, and contractions are undone at the end
// memory: about 44 bytes per edge (16-byte Edge, 3 heap ints, 2 ll) and 4 per vertex; find_min uses O(V) more
struct Arborescence {
    struct Edge { int from, to; ll w; };
    int n;
    vector<Edge> e;
    vector<int> heap, lc, rc, rk;  // leftist heap of edge ids entering each vertex; rk = length of the right spine
    vector<ll> key, lazy;          // key = weight minus what was charged so far, lazy = pending add for the subtree

    Arborescence(int n = 0): n(n), heap(n, -1) {}

    void push(int x) {
        for (int c : {lc[x], rc[x]}) if (c >= 0) lazy[c] += lazy[x];
        key[x] += lazy[x];
        lazy[x] = 0;
    }

    int merge(int a, int b) {  // recurses down right spines only, so O(log E) deep
        if (a < 0 || b < 0) return a < 0 ? b : a;
        push(a), push(b);
        if (key[b] < key[a]) swap(a, b);
        rc[a] = merge(rc[a], b);
        if (lc[a] < 0 || rk[lc[a]] < rk[rc[a]]) swap(lc[a], rc[a]);
        rk[a] = rc[a] < 0 ? 1 : rk[rc[a]] + 1;
        return a;
    }

    int add_edge(int u, int v, ll w) {
        int id = e.size();
        e.push_back({u, v, w});
        lc.push_back(-1), rc.push_back(-1), rk.push_back(1), key.push_back(w), lazy.push_back(0);
        heap[v] = merge(heap[v], id);
        return id;
    }

    vector<int> find_min(int r) {
        vector<int> p(n, -1), seen(n, -1), path(n), q(n), in(n, -1);  // p = DSU without path compression, for undo
        vector<pair<int, int>> hist;                                   // {merged root, its old p}
        vector<tuple<int, int, vector<int>>> cycles;                   // {contracted vertex, hist size, cycle edges}
        auto find = [&](int x) {
            while (p[x] >= 0) x = p[x];
            return x;
        };
        auto join = [&](int a, int b) {
            a = find(a), b = find(b);
            if (a == b) return false;
            if (p[a] > p[b]) swap(a, b);
            hist.push_back({b, p[b]});
            p[a] += p[b], p[b] = a;
            return true;
        };
        seen[r] = r;
        for (int s = 0; s < n; s++) {
            int u = s, len = 0;
            while (seen[u] < 0) {
                if (heap[u] < 0) return {};
                int x = heap[u];
                push(x);
                heap[u] = merge(lc[x], rc[x]);
                if (heap[u] >= 0) lazy[heap[u]] -= key[x];  // charge the chosen weight to the other entering edges
                q[len] = x, path[len++] = u, seen[u] = s;
                u = find(e[x].from);
                if (seen[u] == s) {  // closed a cycle: contract it into one vertex
                    int h = -1, end = len, t = hist.size(), w;
                    do h = merge(h, heap[w = path[--len]]);
                    while (join(u, w));
                    u = find(u), heap[u] = h, seen[u] = -1;
                    cycles.push_back({u, t, vector<int>(q.begin() + len, q.begin() + end)});
                }
            }
            for (int i = 0; i < len; i++) in[find(e[q[i]].to)] = q[i];
        }
        for (int k = (int)cycles.size() - 1; k >= 0; k--) {  // expand, last contracted first
            auto &[u, t, cyc] = cycles[k];
            for (; (int)hist.size() > t; hist.pop_back()) {
                auto [b, old] = hist.back();
                p[p[b]] -= old, p[b] = old;
            }
            int keep = in[u];  // the edge entering the cycle stays, the cycle edge into the same vertex goes
            for (int x : cyc) in[find(e[x].to)] = x;
            in[find(e[keep].to)] = keep;
        }
        return in;
    }
};

// at most 4n candidate edges {i, j, w} (w = Manhattan distance) that contain a Manhattan MST of the points
// (x[i], y[i]); kruskal(n, manhattan_mst_edges(x, y)) gives the MST. For each point, the nearest point in each
// of the 8 octants around it suffices; each pass sweeps one octant (then the points are reflected), O(n log n)
vector<array<ll, 3>> manhattan_mst_edges(vector<ll> x, vector<ll> y) {
    int n = x.size();
    vector<int> id(n);
    iota(id.begin(), id.end(), 0);
    vector<array<ll, 3>> edges;
    for (int pass = 0; pass < 4; pass++) {
        sort(id.begin(), id.end(), [&](int i, int j) { return x[i] + y[i] < x[j] + y[j]; });
        map<ll, int> open;  // -y -> point still waiting for its nearest neighbour in this octant
        for (int i : id) {
            for (auto it = open.lower_bound(-y[i]); it != open.end(); it = open.erase(it)) {
                int j = it->second;
                ll dx = x[i] - x[j], dy = y[i] - y[j];
                if (dy > dx) break;
                edges.push_back({i, j, dx + dy});
            }
            open[-y[i]] = i;
        }
        for (int i = 0; i < n; i++) {
            if (pass % 2) x[i] = -x[i];
            else swap(x[i], y[i]);
        }
    }
    return edges;
}

// Contents
//   SCC                    strongly connected components
//                          (Tarjan, iterative so deep graphs can't overflow the stack), 0-indexed
//   TwoSat                 2-SAT, uses SCC above
//   incremental_scc        when the ends of each edge first share a component as edges are added in order (offline),
//                          O((V + E) log E)
//   complement_components  connected components of the complement of a simple graph, O(n + m)

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pll = pair<ll, ll>;

// strongly connected components (Tarjan, iterative so deep graphs can't overflow the stack), 0-indexed
// component ids are in reverse topological order: an edge u -> v between components has comp[u] > comp[v]
//   SCC(n)         empty graph on n vertices, O(n)
//   SCC(adj)       the graph with these adjacency lists, already run, O(V + E)
//   add_edge(u, v) add the directed edge u -> v, O(1)
//   run()          compute comp[] and returns the number of components, O(V + E)
// memory: 4 bytes per edge and about 40 per vertex (plus the stacks during run)
struct SCC {
    int n, timer = 0, count = 0;
    vector<vector<int>> adj;
    vector<int> id, low, comp, st;

    SCC(int n = 0): n(n), adj(n), id(n, -1), low(n), comp(n, -1) {}

    SCC(const vector<vector<int>> &g): SCC((int)g.size()) { adj = g, run(); }

    void add_edge(int u, int v) { adj[u].push_back(v); }

    void dfs(int s) {  // visit everything reachable from s and pop the finished components
        vector<pair<int, int>> call;  // {vertex, index of its next edge}, the recursion stack
        auto enter = [&](int u) {
            id[u] = low[u] = timer++;
            st.push_back(u);
            call.push_back({u, 0});
        };
        enter(s);
        while (!call.empty()) {
            int u = call.back().first, i = call.back().second;
            if (i < (int)adj[u].size()) {
                call.back().second++;
                int v = adj[u][i];
                if (id[v] == -1) enter(v);
                else if (comp[v] == -1) low[u] = min(low[u], id[v]);
                continue;
            }
            call.pop_back();  // u is finished: return to its parent
            if (!call.empty()) low[call.back().first] = min(low[call.back().first], low[u]);
            if (id[u] == low[u]) {
                int v;
                do {
                    v = st.back();
                    st.pop_back();
                    comp[v] = count;
                } while (v != u);
                count++;
            }
        }
    }

    int run() {
        for (int u = 0; u < n; u++) if (id[u] == -1) dfs(u);
        return count;
    }
};

// 2-SAT, uses SCC above; variables are 0..n-1 and a literal is a variable with a value, written (a, fa) for "a == fa"
// (the same convention as SAT in sat.cpp)
//   TwoSat(n)                  n boolean variables, O(n)
//   add_var()                  add a variable and return it, O(1)
//   add_or(a, fa, b, fb)       require (a == fa) or (b == fb), O(1)
//   add_imply(a, fa, b, fb)    require (a == fa) implies (b == fb), O(1)
//   set_value(a, v)            require a == v, O(1)
//   add_xor(a, b)              require a != b, O(1)
//   add_equal(a, b)            require a == b, O(1)
//   at_most_one(lits)          require at most one of the literals {a, fa} to hold (adds |lits| variables), O(|lits|)
//   solve()                    true if satisfiable, and fills val[i] with a valid assignment, O(n + clauses)
// memory: 16 bytes per clause (two 8-byte implications); solve() builds an SCC on 2n vertices
struct TwoSat {
    int n;
    vector<pair<int, int>> edges;  // implications between literal nodes 2 * a + fa
    vector<char> val;

    TwoSat(int n = 0): n(n) {}

    int add_var() { return n++; }

    void add_imply(int a, bool fa, int b, bool fb) {
        edges.push_back({2 * a + fa, 2 * b + fb});
        edges.push_back({2 * b + !fb, 2 * a + !fa});  // the contrapositive
    }

    void add_or(int a, bool fa, int b, bool fb) { add_imply(a, !fa, b, fb); }
    void set_value(int a, bool v) { add_or(a, v, a, v); }
    void add_xor(int a, int b) { add_or(a, true, b, true), add_or(a, false, b, false); }
    void add_equal(int a, int b) { add_imply(a, true, b, true), add_imply(a, false, b, false); }

    void at_most_one(const vector<pair<int, bool>> &lits) {
        if (lits.size() <= 1) return;
        auto [a, fa] = lits[0];  // (a, fa): some literal so far holds
        for (size_t i = 1; i < lits.size(); i++) {
            auto [b, fb] = lits[i];
            int p = add_var();
            add_imply(a, fa, p, true);
            add_imply(b, fb, p, true);
            add_or(a, !fa, b, !fb);
            a = p, fa = true;
        }
    }

    bool solve() {
        SCC scc(2 * n);
        for (auto [u, v] : edges) scc.add_edge(u, v);
        scc.run();
        val.assign(n, 0);
        for (int i = 0; i < n; i++) {
            if (scc.comp[2 * i] == scc.comp[2 * i + 1]) return false;
            val[i] = scc.comp[2 * i + 1] < scc.comp[2 * i];  // node 2i + 1 is "i is true"
        }
        return true;
    }
};

// connected components of the complement of a simple undirected graph, 0-indexed; BFS that only scans vertices not
// yet visited, keeping the ones adjacent to the current vertex for later (each kept vertex is paid for by an edge),
// O(n + m)
vector<vector<int>> complement_components(const vector<vector<int>> &adj) {
    int n = adj.size();
    vector<int> left(n), mark(n, -1);
    iota(left.begin(), left.end(), 0);
    vector<vector<int>> comps;
    while (!left.empty()) {
        vector<int> comp{left.back()};
        left.pop_back();
        for (size_t i = 0; i < comp.size(); i++) {
            int u = comp[i];
            for (int v : adj[u]) mark[v] = u;
            vector<int> keep;
            for (int v : left) (mark[v] == u ? keep : comp).push_back(v);
            left.swap(keep);
        }
        comps.push_back(comp);
    }
    return comps;
}

// edges are added one by one: res[i] = the smallest t such that the ends of edge i are strongly connected using only
// the first t edges, m + 1 if they never are; uses SCC above, O(n + m log m)
// to follow the components, unite the ends of every edge with res[i] = t in a DSU at time t
// divide and conquer on t: the edges inside a component of the first mid edges go left, the others go right with the
// components contracted
vector<int> incremental_scc(int n, const vector<pair<int, int>> &edges) {
    int m = edges.size();
    vector<int> res(m), id(n, -1);
    vector<array<int, 3>> all(m);  // {u, v, index}
    for (int i = 0; i < m; i++) all[i] = {edges[i].first, edges[i].second, i};
    auto go = [&](auto &self, int lo, int hi, vector<array<int, 3>> &es) -> void {  // the answers are in [lo, hi]
        if (es.empty()) return;
        if (lo == hi) {
            for (auto &e : es) res[e[2]] = lo;
            return;
        }
        int mid = (lo + hi) / 2, k = 0;
        vector<int> vs;  // renumber the vertices in use as 0..k-1
        for (auto &e : es) for (int j : {0, 1}) {
            if (id[e[j]] == -1) id[e[j]] = k++, vs.push_back(e[j]);
            e[j] = id[e[j]];
        }
        for (int v : vs) id[v] = -1;
        SCC g(k);
        for (auto &[u, v, i] : es) if (i < mid) g.add_edge(u, v);
        g.run();
        vector<array<int, 3>> left, right;
        for (auto &[u, v, i] : es) {
            if (i < mid && g.comp[u] == g.comp[v]) left.push_back({u, v, i});
            else right.push_back({g.comp[u], g.comp[v], i});
        }
        vector<array<int, 3>>().swap(es);
        self(self, lo, mid, left);
        self(self, mid + 1, hi, right);
    };
    go(go, 1, m + 1, all);
    return res;
}

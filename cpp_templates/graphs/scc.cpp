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

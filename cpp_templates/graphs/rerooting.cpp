// Contents
//   SumDist         rerooting DP example: sum of distances from each vertex to all others
//   rerooting       answer of a tree DP for every choice of root; returns ans[v] for each v
//   MaxDist         rerooting example: distance to the farthest vertex, weighted edges (merge with no inverse)
//   PathComposite   rerooting example: sum over all paths of edge maps b x + c applied to vertex values

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pll = pair<ll, ll>;

// rerooting DP example: sum of distances from each vertex to all others, T = {sum of distances, vertex count}
// id = empty merge, merge combines children (need not be invertible), lift(x, from, to, e) moves a value across the
// edge e = from -> to, finish adds vertex v to the merged children; e is the edge id from adj, so edge data (weights)
// can be read from a plain vector indexed by it
// the functions can be static (as here) or const members of a spec object passed to rerooting, which can then
// hold the data they need, such as vertex values or edge weights
// memory: none (stateless); rerooting itself keeps 3n T and the order, O(n)
struct SumDist {
    using T = pll;
    static T id() { return {0, 0}; }
    static T merge(const T &a, const T &b) { return {a.first + b.first, a.second + b.second}; }
    static T lift(const T &x, int, int, int) { return {x.first + x.second, x.second}; }
    static T finish(const T &x, int) { return {x.first, x.second + 1}; }
};

// answer of a tree DP for every choice of root; returns ans[v] for each v, O(n)
// adj[u] = {v, edge id} (the i-th input edge u - v goes in both lists with id i)
// s is a spec shaped like SumDist above: rerooting<SumDist>(adj) for static specs, rerooting(adj, s) to pass one
template <class S>
vector<typename S::T> rerooting(const vector<vector<pair<int, int>>> &adj, const S &s = S()) {
    using T = typename S::T;
    int n = adj.size();
    vector<int> order{0}, par(n, -1), pe(n, -1);  // parent, and the id of the edge to it
    for (int i = 0; i < (int)order.size(); i++) {
        int v = order[i];
        for (auto [u, id] : adj[v]) {
            if (id == pe[v]) continue;
            par[u] = v, pe[u] = id;
            order.push_back(u);
        }
    }
    vector<T> down(n, s.id()), up(n, s.id()), ans(n);  // up[v] = what v's parent contributes to v
    for (int i = n - 1; i >= 0; i--) {
        int v = order[i];
        T cur = s.id();
        for (auto [u, id] : adj[v]) if (id != pe[v]) cur = s.merge(cur, s.lift(down[u], u, v, id));
        down[v] = s.finish(cur, v);
    }
    for (int v : order) {
        int k = adj[v].size();
        vector<T> val(k), pre(k + 1, s.id()), suf(k + 1, s.id());  // prefix / suffix merges: no inverse needed
        for (int i = 0; i < k; i++) {
            auto [u, id] = adj[v][i];
            val[i] = id == pe[v] ? up[v] : s.lift(down[u], u, v, id);
        }
        for (int i = 0; i < k; i++) pre[i + 1] = s.merge(pre[i], val[i]);
        for (int i = k - 1; i >= 0; i--) suf[i] = s.merge(val[i], suf[i + 1]);
        ans[v] = s.finish(pre[k], v);
        for (int i = 0; i < k; i++) {
            auto [u, id] = adj[v][i];
            if (id != pe[v]) up[u] = s.lift(s.finish(s.merge(pre[i], suf[i + 1]), v), v, u, id);
        }
    }
    return ans;
}

// rerooting example: distance from each vertex to the farthest vertex, with edge weights; T = farthest distance.
// merge is max, which has no inverse; the weights live in the spec object: rerooting(adj, MaxDist{w}), w[id] = the
// weight of edge id
// memory: one ll per edge
struct MaxDist {
    using T = ll;
    vector<ll> w;

    T id() const { return LLONG_MIN; }
    T merge(const T &a, const T &b) const { return max(a, b); }
    T lift(const T &x, int, int, int e) const { return x + w[e]; }
    T finish(const T &x, int) const { return max(x, 0LL); }
};

// rerooting example: each edge e is a map f_e(x) = b x + c mod `mod` and each vertex v has a value a[v];
// for every x, the sum over all y of f along the path from x to y applied to a[y] (the edge nearest y first)
// T = {sum of the values reaching this side's top vertex, number of vertices on this side}
// memory: one ll per vertex and one pll per edge
struct PathComposite {
    using T = pll;
    ll mod = 998'244'353;
    vector<ll> val;
    vector<pll> edge;  // {b, c} of each edge, by edge id

    T id() const { return {0, 0}; }
    T merge(const T &a, const T &b) const { return {(a.first + b.first) % mod, a.second + b.second}; }
    T lift(const T &x, int, int, int e) const {
        auto [b, c] = edge[e];
        return {(b * x.first + c * x.second) % mod, x.second};
    }
    T finish(const T &x, int v) const { return {(x.first + val[v]) % mod, x.second + 1}; }
};

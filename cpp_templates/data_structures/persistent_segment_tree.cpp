// Contents
//   PersistentSegTree      persistent segment tree, point update, query on [l, r)
//   PersistentLazySegTree  persistent lazy segment tree, range update and query on [l, r)
//   LeqCounter             counts and sums the values <= x in any subarray, online; values can be any integers
//   UniqueCounter          counts distinct values in any subarray, online; uses LeqCounter above
//   PathKth                k-th smallest value on a tree path, and how many are <= x, online

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pll = pair<ll, ll>;

// persistent segment tree, point update, query on [l, r); version 0 is all identity or the built array
// each update makes a new version and leaves the old ones unchanged
// PersistentSegTree<M>: works with any monoid M shaped like Monoid in segment_tree.cpp (more in monoids.cpp)
//   PersistentSegTree(n)    version 0 is n identity elements, O(1)
//   PersistentSegTree(a)    version 0 is a, O(n)
//   set(ver, p, v)          a[p] = v on a copy of ver, returns the new version, O(log n) time and memory
//   update(ver, p, v)       a[p] = op(a[p], v) on a copy of ver, returns the new version, O(log n) time and memory
//   get(ver, p)             a[p] in ver, O(log n)
//   query(ver, l, r)        op over [l, r) in ver, O(log n)
// memory: nodes of sizeof(T) + 8 bytes: 1 for (n) or 2n for (a), plus ceil(log2 n) + 1 per set / update; 4 bytes per
//         version
template <class M>
struct PersistentSegTree {
    using T = typename M::T;
    struct Node { int l, r; T val; };
    int n;
    vector<Node> t;  // t[0] is the empty node: identity value, children are itself
    vector<int> roots;

    PersistentSegTree(int n = 0): n(n), t(1, Node{0, 0, M::id()}), roots(1, 0) {}

    PersistentSegTree(const vector<T> &a): PersistentSegTree((int)a.size()) {
        if (n) roots[0] = build(a, 0, n);
    }

    int build(const vector<T> &a, int lo, int hi) {
        if (hi - lo == 1) {
            t.push_back({0, 0, a[lo]});
            return t.size() - 1;
        }
        int mid = (lo + hi) / 2;
        int l = build(a, lo, mid), r = build(a, mid, hi);
        t.push_back({l, r, M::op(t[l].val, t[r].val)});
        return t.size() - 1;
    }

    int set(int ver, int p, const T &v) {
        roots.push_back(set_node(roots[ver], 0, n, p, v));
        return roots.size() - 1;
    }

    int set_node(int x, int lo, int hi, int p, const T &v) {
        Node cur = t[x];
        if (hi - lo == 1) {
            cur.val = v;
        } else {
            int mid = (lo + hi) / 2;
            if (p < mid) cur.l = set_node(cur.l, lo, mid, p, v);
            else cur.r = set_node(cur.r, mid, hi, p, v);
            cur.val = M::op(t[cur.l].val, t[cur.r].val);
        }
        t.push_back(cur);
        return t.size() - 1;
    }

    int update(int ver, int p, const T &v) { return set(ver, p, M::op(get(ver, p), v)); }

    T get(int ver, int p) const {
        int x = roots[ver], lo = 0, hi = n;
        while (x && hi - lo > 1) {
            int mid = (lo + hi) / 2;
            if (p < mid) x = t[x].l, hi = mid;
            else x = t[x].r, lo = mid;
        }
        return t[x].val;
    }

    T query(int ver, int l, int r) const { return query_node(roots[ver], 0, n, l, r); }

    T query_node(int x, int lo, int hi, int l, int r) const {
        if (!x || r <= lo || hi <= l) return M::id();
        if (l <= lo && hi <= r) return t[x].val;
        int mid = (lo + hi) / 2;
        return M::op(query_node(t[x].l, lo, mid, l, r), query_node(t[x].r, mid, hi, l, r));
    }
};

// persistent lazy segment tree, range update and query on [l, r); version 0 is the built array
// a node's tag is always newer than everything below it, so queries apply tags on the way up and allocate nothing;
// updates hand pending tags down to fresh copies of the children, so F does not need to be commutative
// PersistentLazySegTree<S>: works with any S shaped like Spec in segment_tree.cpp (more in monoids.cpp)
//   PersistentLazySegTree(n, init)  version 0 is n copies of init, O(n); init defaults to id(), which is WRONG for a
//                                   spec that keeps a length (sums): pass a leaf such as {0, 1} or S::leaf(0)
//   PersistentLazySegTree(a)    version 0 is a, O(n)
//   update(ver, l, r, f)        apply f to every element of [l, r) on a copy of ver, returns the new version,
//                               O(log n) time and memory
//   copy_range(ver, src, l, r)  a copy of ver with [l, r) taken from version src, returns the new version,
//                               O(log n) time and memory
//   get(ver, p)                 a[p] in ver, O(log n)
//   query(ver, l, r)            op over [l, r) in ver, O(log n)
// memory: nodes of sizeof(T) + sizeof(F) + 8 bytes: 2n at build, plus at most about 4 log2 n per update / copy_range; 4
//         bytes per version
template <class S>
struct PersistentLazySegTree {
    using T = typename S::T;
    using F = typename S::F;
    struct Node { int l, r; T val; F lz; };
    int n;
    vector<Node> t;  // t[0] is a placeholder, used only as the root when n = 0
    vector<int> roots;

    PersistentLazySegTree(int n = 0, const T &init = S::id()): PersistentLazySegTree(vector<T>(n, init)) {}

    PersistentLazySegTree(const vector<T> &a): n(a.size()), t(1, Node{0, 0, S::id(), S::fid()}), roots(1, 0) {
        if (n) roots[0] = build(a, 0, n);
    }

    int build(const vector<T> &a, int lo, int hi) {
        if (hi - lo == 1) {
            t.push_back({0, 0, a[lo], S::fid()});
            return t.size() - 1;
        }
        int mid = (lo + hi) / 2;
        int l = build(a, lo, mid), r = build(a, mid, hi);
        t.push_back({l, r, S::op(t[l].val, t[r].val), S::fid()});
        return t.size() - 1;
    }

    int applied(int x, const F &f) {  // a copy of node x with f applied to its whole subtree
        Node cur = t[x];
        cur.val = S::apply(f, cur.val);
        cur.lz = S::compose(f, cur.lz);
        t.push_back(cur);
        return t.size() - 1;
    }

    int update(int ver, int l, int r, const F &f) {
        roots.push_back(l < r && n ? update_node(roots[ver], 0, n, l, r, f, S::fid()) : roots[ver]);
        return roots.size() - 1;
    }

    // g is the pending tag from the ancestors, which is newer than anything stored in x's subtree
    int update_node(int x, int lo, int hi, int l, int r, const F &f, const F &g) {
        if (r <= lo || hi <= l) return applied(x, g);
        if (l <= lo && hi <= r) return applied(x, S::compose(f, g));
        Node cur = t[x];
        F h = S::compose(g, cur.lz);
        int mid = (lo + hi) / 2;
        cur.l = update_node(cur.l, lo, mid, l, r, f, h);
        cur.r = update_node(cur.r, mid, hi, l, r, f, h);
        cur.val = S::op(t[cur.l].val, t[cur.r].val);
        cur.lz = S::fid();
        t.push_back(cur);
        return t.size() - 1;
    }

    int copy_range(int ver, int src, int l, int r) {
        roots.push_back(l < r && n ? copy_node(roots[ver], roots[src], 0, n, l, r, S::fid(), S::fid()) : roots[ver]);
        return roots.size() - 1;
    }

    // walks both trees together; gx and gy are the pending tags from the ancestors of x (in ver) and y (in src)
    int copy_node(int x, int y, int lo, int hi, int l, int r, const F &gx, const F &gy) {
        if (r <= lo || hi <= l) return applied(x, gx);
        if (l <= lo && hi <= r) return applied(y, gy);
        Node cur = t[x];
        F hx = S::compose(gx, t[x].lz), hy = S::compose(gy, t[y].lz);
        int mid = (lo + hi) / 2, yl = t[y].l, yr = t[y].r;
        cur.l = copy_node(cur.l, yl, lo, mid, l, r, hx, hy);
        cur.r = copy_node(cur.r, yr, mid, hi, l, r, hx, hy);
        cur.val = S::op(t[cur.l].val, t[cur.r].val);
        cur.lz = S::fid();
        t.push_back(cur);
        return t.size() - 1;
    }

    T get(int ver, int p) const { return query(ver, p, p + 1); }

    T query(int ver, int l, int r) const { return query_node(roots[ver], 0, n, l, r); }

    T query_node(int x, int lo, int hi, int l, int r) const {
        if (r <= lo || hi <= l) return S::id();
        if (l <= lo && hi <= r) return t[x].val;
        int mid = (lo + hi) / 2;
        return S::apply(t[x].lz, S::op(query_node(t[x].l, lo, mid, l, r), query_node(t[x].r, mid, hi, l, r)));
    }
};

// counts and sums the values <= x in any subarray, online; values can be any integers
//   LeqCounter(a)      build from a, O(n log n)
//   query(l, r, x)     {count, sum} of the a[i] <= x with i in [l, r), O(log n)
//   count(l, r, x)     number of i in [l, r) with a[i] <= x, O(log n)
//   sum(l, r, x)       sum of the a[i] <= x with i in [l, r), O(log n)
// memory: about n (log2 n + 3) nodes of 24 bytes, plus n ll
struct LeqCounter {
    struct Count {  // {count, sum}
        using T = pll;
        static T id() { return {0, 0}; }
        static T op(const T &a, const T &b) { return {a.first + b.first, a.second + b.second}; }
    };
    vector<ll> sorted_vals;
    PersistentSegTree<Count> tree;

    LeqCounter(const vector<ll> &a): tree((int)a.size()) {
        int n = a.size();
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int i, int j) { return a[i] < a[j]; });
        for (int i : order) {
            sorted_vals.push_back(a[i]);
            tree.set(tree.roots.size() - 1, i, {1, a[i]});
        }
    }

    pll query(int l, int r, ll x) const {
        int ver = upper_bound(sorted_vals.begin(), sorted_vals.end(), x) - sorted_vals.begin();
        return tree.query(ver, l, r);
    }

    int count(int l, int r, ll x) const { return query(l, r, x).first; }

    ll sum(int l, int r, ll x) const { return query(l, r, x).second; }
};

// counts distinct values in any subarray, online; uses LeqCounter above
//   UniqueCounter(a)    build from a, O(n log n)
//   count(l, r)         number of distinct values in a[l..r), O(log n)
// memory: a LeqCounter (about n (log2 n + 3) nodes of 24 bytes, plus n ll)
struct UniqueCounter {
    LeqCounter counter;

    static vector<ll> previous(const vector<ll> &a) {  // 1-indexed position of the previous equal value, 0 if none
        map<ll, int> last;
        vector<ll> b(a.size());
        for (int i = 0; i < (int)a.size(); i++) {
            b[i] = last[a[i]];
            last[a[i]] = i + 1;
        }
        return b;
    }

    UniqueCounter(const vector<ll> &a): counter(previous(a)) {}

    int count(int l, int r) const { return counter.count(l, r, l); }  // a[i] is new if its previous copy is before l
};

// k-th smallest vertex value on a tree path, online; uses PersistentSegTree above, with one version per vertex that
// counts the values on its path from the root, so a path u - v is the versions u + v - lca - parent of lca
//   PathKth(adj, a)     a[v] = value of vertex v (any integers), O(n log n)
//   kth(u, v, k)        k-th smallest value on the path u - v (0-indexed), 0 <= k <= dist(u, v), O(log n)
//   count(u, v, x)      number of vertices on the path u - v with value <= x, O(log n)
// memory: about n (log2 n + 2) nodes of 12 bytes, an LCA, and n ll
// NEEDS: LCA (graphs/trees.cpp)
struct LCA;
template <class L = LCA>  // a template only so that this compiles without LCA pasted yet
struct PathKth {
    struct Count {
        using T = int;
        static T id() { return 0; }
        static T op(T a, T b) { return a + b; }
    };
    L lca;
    vector<ll> vals;  // sorted distinct values
    PersistentSegTree<Count> t;
    vector<int> ver;

    PathKth(const vector<vector<int>> &adj, const vector<ll> &a): lca(adj), vals(a), ver(a.size()) {
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        t = PersistentSegTree<Count>((int)vals.size());
        for (int i = 0; i < (int)a.size(); i++) {  // parents come first in DFS order
            int u = lca.order[i], p = lca.order[lca.st[0][i]];
            ver[u] = t.update(i ? ver[p] : 0, lower_bound(vals.begin(), vals.end(), a[u]) - vals.begin(), 1);
        }
    }

    array<int, 4> versions(int u, int v) const {  // the path is the first two minus the last two
        int w = lca.lca(u, v), i = lca.tin[w];
        return {ver[u], ver[v], ver[w], i ? ver[lca.order[lca.st[0][i]]] : 0};
    }

    ll kth(int u, int v, int k) const {
        array<int, 4> x = versions(u, v);
        for (int &y : x) y = t.roots[y];
        int lo = 0, hi = vals.size();
        while (hi - lo > 1) {
            auto left = [&](int i) { return t.t[t.t[x[i]].l].val; };
            int mid = (lo + hi) / 2, c = left(0) + left(1) - left(2) - left(3);
            for (int &y : x) y = k < c ? t.t[y].l : t.t[y].r;
            if (k < c) hi = mid;
            else k -= c, lo = mid;
        }
        return vals[lo];
    }

    int count(int u, int v, ll x) const {
        int r = upper_bound(vals.begin(), vals.end(), x) - vals.begin();
        array<int, 4> y = versions(u, v);
        return t.query(y[0], 0, r) + t.query(y[1], 0, r) - t.query(y[2], 0, r) - t.query(y[3], 0, r);
    }
};

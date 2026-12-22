// Contents
//   DSU              disjoint set union with path compression and union by size
//   PotentialDSU     DSU with potentials: value(u) - value(v) under constraints, for any additive group
//   PersistentArray  persistent array (path-copied segment tree), O(log n) get and set
//   PersistentDSU    persistent DSU: every unite makes a new version, O(log^2 n) per operation
//   RollbackDSU      DSU with undo (no path compression); also the example structure for OfflineDynamic below
//   SumDSU           RollbackDSU with component sums and point adds, for OfflineDynamic
//   OfflineDynamic   segment tree over time: apply each operation only while it is active, answer offline
//   QueueUndo        undo the oldest operation instead of the newest, online, for a structure with rollback

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pll = pair<ll, ll>;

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

// DSU with differences: you give facts value(u) - value(v) = x, and it answers differences that follow from them
// T is the type of the values: ll, ModInt, ... (anything with +, -, == where T() is zero); for parity (same / other
// side), use T = a ModInt mod 2
//   PotentialDSU(n)    n singleton sets, O(n)
//   find(v)            root of v's set, O(log n)
//   same(u, v)         true if u and v are in the same set, O(log n)
//   diff(u, v)         value(u) - value(v); u and v must be in the same set, O(log n)
//   unite(u, v, x)     add the constraint value(u) - value(v) = x; false if it contradicts the others, O(log n)
// memory: 2n ints + n T
template <class T>
struct PotentialDSU {
    vector<int> p, sz;
    vector<T> pot;  // pot[v] = value(v) - value(p[v])

    PotentialDSU(int n = 0): p(n), sz(n, 1), pot(n) { iota(p.begin(), p.end(), 0); }

    int find(int v) {
        if (p[v] == v) return v;
        int r = find(p[v]);
        pot[v] = pot[v] + pot[p[v]];
        p[v] = r;
        return r;
    }

    bool same(int u, int v) { return find(u) == find(v); }

    T diff(int u, int v) {
        find(u);
        find(v);
        return pot[u] - pot[v];
    }

    bool unite(int u, int v, T x) {
        int ru = find(u), rv = find(v);
        if (ru == rv) return pot[u] - pot[v] == x;
        if (sz[ru] < sz[rv]) {
            p[ru] = rv;
            pot[ru] = x - pot[u] + pot[v];
            sz[rv] += sz[ru];
        } else {
            p[rv] = ru;
            pot[rv] = pot[u] - pot[v] - x;
            sz[ru] += sz[rv];
        }
        return true;
    }
};

// persistent array: a version is the root of a path-copied segment tree, so set leaves every old version unchanged
//   PersistentArray(a)   version root holds a (a must be nonempty), O(n)
//   get(ver, p)          a[p] in ver, O(log n)
//   set(ver, p, v)       a copy of ver with a[p] = v, returns the new version, O(log n) time and memory
// memory: nodes of sizeof(T) + 8 bytes: 2n - 1 at build, plus ceil(log2 n) + 1 per set
template <class T>
struct PersistentArray {
    struct Node { int l, r; T val; };
    int n, root;
    vector<Node> t;

    PersistentArray(const vector<T> &a): n(a.size()) { root = n ? build(a, 0, n) : 0; }

    int build(const vector<T> &a, int lo, int hi) {
        if (hi - lo == 1) {
            t.push_back({0, 0, a[lo]});
            return t.size() - 1;
        }
        int mid = (lo + hi) / 2, l = build(a, lo, mid), r = build(a, mid, hi);
        t.push_back({l, r, T()});
        return t.size() - 1;
    }

    T get(int ver, int p) const {
        for (int lo = 0, hi = n; hi - lo > 1;) {
            int mid = (lo + hi) / 2;
            if (p < mid) ver = t[ver].l, hi = mid;
            else ver = t[ver].r, lo = mid;
        }
        return t[ver].val;
    }

    int set(int ver, int p, const T &v) { return set(ver, 0, n, p, v); }

    int set(int x, int lo, int hi, int p, const T &v) {
        Node cur = t[x];
        if (hi - lo == 1) cur.val = v;
        else {
            int mid = (lo + hi) / 2;
            if (p < mid) cur.l = set(cur.l, lo, mid, p, v);
            else cur.r = set(cur.r, mid, hi, p, v);
        }
        t.push_back(cur);
        return t.size() - 1;
    }
};

// persistent DSU: union by size without path compression, on PersistentArray above; version 0 is n singletons
// every unite makes a new version (even when a and b are already in the same set) and leaves the old ones unchanged
//   PersistentDSU(n)        n singleton sets, O(n)
//   find(ver, a)            root of a's set in ver, O(log^2 n)
//   same(ver, a, b)         true if a and b are in the same set in ver, O(log^2 n)
//   size(ver, a)            size of a's set in ver, O(log^2 n)
//   unite(ver, a, b)        a copy of ver with the sets of a and b merged, returns the new version, O(log^2 n) time,
//                           O(log n) memory
// memory: 12-byte nodes: 2n - 1 at build, plus 2 (ceil(log2 n) + 1) per merging unite; 4 bytes per version
struct PersistentDSU {
    PersistentArray<int> p;  // negative size at roots
    vector<int> roots;

    PersistentDSU(int n): p(vector<int>(n, -1)), roots{p.root} {}

    int find(int ver, int a) const {
        for (int x; (x = p.get(roots[ver], a)) >= 0;) a = x;
        return a;
    }

    bool same(int ver, int a, int b) const { return find(ver, a) == find(ver, b); }
    int size(int ver, int a) const { return -p.get(roots[ver], find(ver, a)); }

    int unite(int ver, int a, int b) {
        int r = roots[ver];
        a = find(ver, a), b = find(ver, b);
        if (a != b) {
            int sa = p.get(r, a), sb = p.get(r, b);
            if (sa > sb) swap(a, b), swap(sa, sb);
            r = p.set(p.set(r, a, sa + sb), b, a);
        }
        roots.push_back(r);
        return roots.size() - 1;
    }
};

// DSU with undo: union by size without path compression, so every unite can be rolled back; also the example
// structure for OfflineDynamic below, which needs Op, snapshot(), apply(op) and rollback(s)
//   RollbackDSU(n)     n singleton sets, O(n)
//   find(a)            root of a's set, O(log n)
//   same(a, b)         true if a and b are in the same set, O(log n)
//   size(a)            number of elements in a's set, O(log n)
//   unite(a, b)        merge the sets of a and b; false if already in the same set, O(log n)
//   snapshot()         token for the current state, O(1)
//   rollback(s)        undo every unite since snapshot s, O(changes)
//   apply(op)          unite(op.first, op.second), for OfflineDynamic
//   comps              current number of sets
// memory: n ints, plus 16 bytes per successful unite until it is rolled back
struct RollbackDSU {
    using Op = pair<int, int>;
    vector<int> p;  // negative size at roots
    vector<pair<int, int>> changes;  // {index, old value}
    int comps;

    RollbackDSU(int n = 0): p(n, -1), comps(n) {}

    int find(int a) const {
        while (p[a] >= 0) a = p[a];
        return a;
    }

    bool same(int a, int b) const { return find(a) == find(b); }
    int size(int a) const { return -p[find(a)]; }

    int snapshot() const { return changes.size(); }

    bool unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return false;
        if (p[a] > p[b]) swap(a, b);
        changes.push_back({a, p[a]});
        changes.push_back({b, p[b]});
        p[a] += p[b];
        p[b] = a;
        comps--;
        return true;
    }

    void apply(const Op &op) { unite(op.first, op.second); }

    void rollback(int s) {
        if ((int)changes.size() > s) comps += (changes.size() - s) / 2;
        while ((int)changes.size() > s) {
            p[changes.back().first] = changes.back().second;
            changes.pop_back();
        }
    }
};

// RollbackDSU above with a value per vertex and the sum of each component at its root, for OfflineDynamic
// ops are {0, u, v} (union u and v) and {1, v, x} (add x to the value of v)
//   SumDSU(a)            singleton sets with values a, O(n)
//   snapshot()           token for the current state, O(1)
//   apply(op)            apply one op, O(log n)
//   rollback(s)          undo every apply since snapshot s, O(changes)
//   component_sum(v)     sum of the values in v's set, O(log n)
// memory: a RollbackDSU + n ll, plus 16 bytes per apply until it is rolled back
struct SumDSU {
    using Op = array<ll, 3>;
    RollbackDSU dsu;
    vector<ll> sum;
    vector<pair<int, ll>> changes;  // {root, old sum}

    SumDSU(const vector<ll> &a): dsu(a.size()), sum(a) {}

    pair<int, int> snapshot() const { return {dsu.snapshot(), (int)changes.size()}; }

    void apply(const Op &op) {
        if (op[0] == 1) {
            int r = dsu.find(op[1]);
            changes.push_back({r, sum[r]});
            sum[r] += op[2];
            return;
        }
        int a = dsu.find(op[1]), b = dsu.find(op[2]);
        if (a == b) return;
        dsu.unite(a, b);
        int r = dsu.find(a);
        changes.push_back({r, sum[r]});
        sum[r] = sum[a] + sum[b];
    }

    void rollback(pair<int, int> s) {
        dsu.rollback(s.first);
        while ((int)changes.size() > s.second) {
            sum[changes.back().first] = changes.back().second;
            changes.pop_back();
        }
    }

    ll component_sum(int v) const { return sum[dsu.find(v)]; }
};

// offline: operations active only in known time intervals, e.g. edges that appear and disappear; solve(f) calls f(t)
// for each time t in order, while ds holds exactly the operations active at t, so f can ask ds anything
// ds is any D that can undo: it needs Op, snapshot(), apply(op), rollback(s) like RollbackDSU above
// k = number of operations added, T = cost of one D::apply
//   OfflineDynamic(n, ds)   n time points, O(n)
//   add(l, r, op)           op is active at times [l, r), O(log n)
//   solve(f)                call f(time) for every time with exactly the active ops applied, O(n + k T log n)
// memory: 4n vectors of ops (24 bytes each when empty), each added op stored in at most 2 log2 n of them; plus D's own
//         memory
template <class D>
struct OfflineDynamic {
    int n;
    D &ds;
    vector<vector<typename D::Op>> t;

    OfflineDynamic(int n, D &ds): n(n), ds(ds), t(4 * max(n, 1)) {}

    void add(int l, int r, const typename D::Op &op) { add(1, 0, n, l, r, op); }

    void add(int k, int lo, int hi, int l, int r, const typename D::Op &op) {
        if (r <= lo || hi <= l) return;
        if (l <= lo && hi <= r) {
            t[k].push_back(op);
            return;
        }
        int mid = (lo + hi) / 2;
        add(2 * k, lo, mid, l, r, op);
        add(2 * k + 1, mid, hi, l, r, op);
    }

    template <class F>
    void solve(F f) { if (n > 0) solve(1, 0, n, f); }

    template <class F>
    void solve(int k, int lo, int hi, F &f) {
        auto s = ds.snapshot();
        for (auto &op : t[k]) ds.apply(op);
        if (hi - lo == 1) {
            f(lo);
        } else {
            int mid = (lo + hi) / 2;
            solve(2 * k, lo, mid, f);
            solve(2 * k + 1, mid, hi, f);
        }
        ds.rollback(s);
    }
};

// undo the OLDEST operation (a queue), using a structure ds that can only undo its newest one, e.g. a sliding window of
// edges with ds = RollbackDSU; D needs Op, snapshot(), apply(op) and rollback(s) like RollbackDSU, and the result must
// not depend on the order in which operations are applied
// how it works: each pop moves the older operations toward the top of the stack, so k operations cost O(k log k) calls
// to D
//   QueueUndo(ds)   no operations; use ds itself for queries
//   push(op)        apply op, one call to D::apply
//   pop()           undo the oldest operation still applied, O(log k) calls to D amortized
//   size()          number of operations applied
// memory: one Op, one snapshot and a flag per operation applied
template <class D>
struct QueueUndo {
    using Op = typename D::Op;
    struct Item { Op op; decltype(declval<D &>().snapshot()) before; bool old; };
    D &ds;
    vector<Item> st;  // the old items have their oldest on top; the others were pushed after all of the old ones
    int olds = 0;

    QueueUndo(D &ds): ds(ds) {}

    void put(const Op &op, bool old) {
        st.push_back({op, ds.snapshot(), old});
        ds.apply(op);
        olds += old;
    }

    Item take() {
        Item x = st.back();
        st.pop_back();
        ds.rollback(x.before);
        olds -= x.old;
        return x;
    }

    void push(const Op &op) { put(op, false); }

    void pop() {
        if (!olds) {  // reverse the whole stack, so the oldest ends up on top
            vector<Item> all;
            while (!st.empty()) all.push_back(take());
            for (Item &x : all) put(x.op, true);
        } else if (!st.back().old) {  // bring up as many old items as there are newer ones above them, if possible
            vector<Item> part[2];
            do {
                Item x = take();
                part[x.old].push_back(x);
            } while (part[0].size() != part[1].size() && olds);
            for (int k : {0, 1}) for (int i = (int)part[k].size() - 1; i >= 0; i--) put(part[k][i].op, k);
        }
        take();
    }

    int size() const { return st.size(); }
};

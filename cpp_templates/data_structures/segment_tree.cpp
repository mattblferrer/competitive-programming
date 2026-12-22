// Contents
//   Monoid          example monoid (sum) for SegTree
//   SegTree         iterative segment tree, point update, query on [l, r), binary search on prefix folds
//   Spec            example lazy spec (range add, range sum) for LazySegTree
//   LazySegTree     lazy segment tree (iterative), range update and query on [l, r), binary search on prefix folds
//   rect_union_area area of the union of axis-parallel rectangles, O(n log n)
//   SegTree2D       2D segment tree (iterative), point update, query on [r1, r2) x [c1, c2)
//   DynamicSegTree  implicit segment tree on any integer range [lo, hi)
//   SegTreeBeats    segment tree beats on [l, r): range chmin, chmax and add with sum, max and min queries
//   SortableSegTree sequence of (key, value) pairs: point set, sort a range by key, fold a range
//   MergeSegTree    sparse segment trees sharing a node pool: point add, merge, split at a position, query on [l, r)

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pll = pair<ll, ll>;

// example monoid (sum): id() = value of an empty segment, op(a, b) joins two neighboring segments and must be
// associative (more in monoids.cpp)
// memory: T = 8 bytes (a SegTree node holds one T)
struct Monoid {
    using T = ll;
    static T id() { return 0; }
    static T op(const T &a, const T &b) { return a + b; }
};

// SegTree<M>: iterative segment tree, point update, query on [l, r); works with any monoid M shaped like Monoid above
//   SegTree(n)            n identity elements, O(n)
//   SegTree(a)            build from a, O(n)
//   set(p, v)             a[p] = v, O(log n)
//   get(p)                a[p], O(1)
//   query(l, r)           op over [l, r), O(log n)
//   all()                 op over the whole array, O(1)
//   max_right(l, pred)    largest r >= l with pred(query(l, r)) true, for pred monotone (true, ..., true, false, ...)
//                         with pred(id()) true; e.g. the first r where a prefix sum from l exceeds k is
//                         max_right(l, [&](ll s) { return s <= k; }), O(log n)
//   min_left(r, pred)     smallest l <= r with pred(query(l, r)) true, same conditions, O(log n)
// memory: 2 sz T, sz = n rounded up to a power of 2: 2n T when n is a power of 2, under 4n T always
template <class M>
struct SegTree {
    using T = typename M::T;
    int n, sz;
    vector<T> t;  // t[sz + i] = a[i], padded with id() up to a power of 2

    SegTree(int n = 0): SegTree(vector<T>(n, M::id())) {}

    SegTree(const vector<T> &a): n(a.size()), sz(1) {
        while (sz < n) sz <<= 1;
        t.assign(2 * sz, M::id());
        for (int i = 0; i < n; i++) t[sz + i] = a[i];
        for (int i = sz - 1; i > 0; i--) t[i] = M::op(t[2 * i], t[2 * i + 1]);
    }

    void set(int p, T v) {
        for (t[p += sz] = v; p >>= 1;) t[p] = M::op(t[2 * p], t[2 * p + 1]);
    }

    T get(int p) const { return t[p + sz]; }

    T query(int l, int r) const {
        T L = M::id(), R = M::id();
        for (l += sz, r += sz; l < r; l >>= 1, r >>= 1) {
            if (l & 1) L = M::op(L, t[l++]);
            if (r & 1) R = M::op(t[--r], R);
        }
        return M::op(L, R);
    }

    T all() const { return t[1]; }

    template <class P>
    int max_right(int l, P pred) const {
        if (l == n) return n;
        T acc = M::id();
        l += sz;
        do {
            while (l % 2 == 0) l >>= 1;
            if (!pred(M::op(acc, t[l]))) {  // the answer is inside node l: walk down to it
                while (l < sz) {
                    l = 2 * l;
                    if (pred(M::op(acc, t[l]))) acc = M::op(acc, t[l++]);
                }
                return l - sz;
            }
            acc = M::op(acc, t[l++]);
        } while ((l & -l) != l);
        return n;
    }

    template <class P>
    int min_left(int r, P pred) const {
        if (r == 0) return 0;
        T acc = M::id();
        r += sz;
        do {
            r--;
            while (r > 1 && r % 2) r >>= 1;
            if (!pred(M::op(t[r], acc))) {
                while (r < sz) {
                    r = 2 * r + 1;
                    if (pred(M::op(t[r], acc))) acc = M::op(t[r--], acc);
                }
                return r + 1 - sz;
            }
            acc = M::op(t[r], acc);
        } while ((r & -r) != r);
        return 0;
    }
};

// example lazy spec (range add, range sum): T = {sum, length}, F = amount added; an element x is {x, 1}
// apply(f, x) = segment x after update f, compose(f, g) = first g, then f
// memory: T = 16 bytes, F = 8 bytes (a LazySegTree node holds one T, and one F above the leaves)
struct Spec {
    using T = pll;
    using F = ll;
    static T id() { return {0, 0}; }
    static T op(const T &a, const T &b) { return {a.first + b.first, a.second + b.second}; }
    static F fid() { return 0; }
    static T apply(const F &f, const T &x) { return {x.first + f * x.second, x.second}; }
    static F compose(const F &f, const F &g) { return f + g; }
};

// LazySegTree<S>: iterative, range update and query on [l, r); S is shaped like Spec above (ready ones in monoids.cpp)
//   LazySegTree(n, init)   n copies of init, O(n); init defaults to id(), which is WRONG for a spec that keeps a
//                          length (sums, Spec above): id() has length 0, so pass a leaf, e.g. {0, 1} or S::leaf(0)
//   LazySegTree(a)         build from a, O(n)
//   set(p, v)              a[p] = v, O(log n)
//   get(p)                 a[p], O(log n)
//   query(l, r)            op over [l, r), O(log n)
//   all()                  op over the whole array, O(1)
//   update(l, r, f)        apply f to every element in [l, r), O(log n)
//   max_right(l, pred)     largest r >= l with pred(query(l, r)) true, pred monotone with pred(id()) true, O(log n)
//   min_left(r, pred)      smallest l <= r with pred(query(l, r)) true, same conditions, O(log n)
// memory: 2 sz T + sz F, sz = n rounded up to a power of 2 (under 4n T + 2n F)
template <class S>
struct LazySegTree {
    using T = typename S::T;
    using F = typename S::F;
    int n, sz, lg;
    vector<T> d;
    vector<F> lz;

    LazySegTree(int n = 0, const T &init = S::id()): LazySegTree(vector<T>(n, init)) {}

    LazySegTree(const vector<T> &a): n(a.size()) {
        sz = 1; lg = 0;
        while (sz < n) sz <<= 1, lg++;
        d.assign(2 * sz, S::id());
        lz.assign(sz, S::fid());
        for (int i = 0; i < n; i++) d[sz + i] = a[i];
        for (int i = sz - 1; i >= 1; i--) pull(i);
    }

    void pull(int k) { d[k] = S::op(d[2 * k], d[2 * k + 1]); }  // recompute node k from its children

    void all_apply(int k, const F &f) {  // apply f to node k and keep it as k's pending tag
        d[k] = S::apply(f, d[k]);
        if (k < sz) lz[k] = S::compose(f, lz[k]);
    }

    void push(int k) {  // hand node k's pending tag to its children
        all_apply(2 * k, lz[k]);
        all_apply(2 * k + 1, lz[k]);
        lz[k] = S::fid();
    }

    void set(int p, T v) {
        p += sz;
        for (int i = lg; i >= 1; i--) push(p >> i);
        d[p] = v;
        for (int i = 1; i <= lg; i++) pull(p >> i);
    }

    T get(int p) {
        p += sz;
        for (int i = lg; i >= 1; i--) push(p >> i);
        return d[p];
    }

    T query(int l, int r) {
        if (l >= r) return S::id();
        l += sz; r += sz;
        for (int i = lg; i >= 1; i--) {
            if (((l >> i) << i) != l) push(l >> i);
            if (((r >> i) << i) != r) push((r - 1) >> i);
        }
        T L = S::id(), R = S::id();
        for (; l < r; l >>= 1, r >>= 1) {
            if (l & 1) L = S::op(L, d[l++]);
            if (r & 1) R = S::op(d[--r], R);
        }
        return S::op(L, R);
    }

    T all() const { return d[1]; }

    void update(int l, int r, const F &f) {
        if (l >= r) return;
        l += sz; r += sz;
        for (int i = lg; i >= 1; i--) {
            if (((l >> i) << i) != l) push(l >> i);
            if (((r >> i) << i) != r) push((r - 1) >> i);
        }
        int l2 = l, r2 = r;
        for (; l < r; l >>= 1, r >>= 1) {
            if (l & 1) all_apply(l++, f);
            if (r & 1) all_apply(--r, f);
        }
        l = l2; r = r2;
        for (int i = 1; i <= lg; i++) {
            if (((l >> i) << i) != l) pull(l >> i);
            if (((r >> i) << i) != r) pull((r - 1) >> i);
        }
    }

    template <class P>
    int max_right(int l, P pred) {
        if (l == n) return n;
        l += sz;
        for (int i = lg; i >= 1; i--) push(l >> i);
        T acc = S::id();
        do {
            while (l % 2 == 0) l >>= 1;
            if (!pred(S::op(acc, d[l]))) {  // the answer is inside node l: walk down to it
                while (l < sz) {
                    push(l);
                    l = 2 * l;
                    if (pred(S::op(acc, d[l]))) acc = S::op(acc, d[l++]);
                }
                return l - sz;
            }
            acc = S::op(acc, d[l++]);
        } while ((l & -l) != l);
        return n;
    }

    template <class P>
    int min_left(int r, P pred) {
        if (r == 0) return 0;
        r += sz;
        for (int i = lg; i >= 1; i--) push((r - 1) >> i);
        T acc = S::id();
        do {
            r--;
            while (r > 1 && r % 2) r >>= 1;
            if (!pred(S::op(d[r], acc))) {
                while (r < sz) {
                    push(r);
                    r = 2 * r + 1;
                    if (pred(S::op(d[r], acc))) acc = S::op(d[r--], acc);
                }
                return r + 1 - sz;
            }
            acc = S::op(d[r], acc);
        } while ((r & -r) != r);
        return 0;
    }
};

// area of the union of axis-parallel rectangles {l, d, r, u} = [l, r) x [d, u), using LazySegTree above
// sweep over x with one leaf {cover count, height} per gap between consecutive y's, so the uncovered height
// is the count of the min when it is 0; the area must fit in ll, O(n log n)
// NEEDS: AddMinCount (monoids.cpp)
struct AddMinCount;
template <class S = AddMinCount>  // a template only so that this compiles without AddMinCount pasted yet
ll rect_union_area(const vector<array<ll, 4>> &rects) {
    vector<array<ll, 4>> events;  // {x, d, u, +1 / -1}
    vector<ll> ys;
    for (auto [l, d, r, u] : rects) {
        events.push_back({l, d, u, 1});
        events.push_back({r, d, u, -1});
        ys.push_back(d);
        ys.push_back(u);
    }
    if (ys.empty()) return 0;
    sort(events.begin(), events.end());
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    int m = ys.size() - 1;
    vector<pll> leaves(m);
    for (int i = 0; i < m; i++) leaves[i] = {0, ys[i + 1] - ys[i]};
    LazySegTree<S> seg(leaves);
    ll total = ys.back() - ys[0], area = 0;
    for (int i = 0; i < (int)events.size(); i++) {
        auto [x, d, u, w] = events[i];
        if (i) {
            pll mc = seg.query(0, m);
            area += (x - events[i - 1][0]) * (total - (mc.first == 0 ? mc.second : 0));
        }
        int lo = lower_bound(ys.begin(), ys.end(), d) - ys.begin(),
            hi = lower_bound(ys.begin(), ys.end(), u) - ys.begin();
        seg.update(lo, hi, w);
    }
    return area;
}

// 2D segment tree (iterative), point update, query on [r1, r2) x [c1, c2); works with any monoid like Monoid above
// whose op is also COMMUTATIVE (sum, min, max, gcd, xor), since each row's columns are combined out of order
//   SegTree2D(n, m)         n x m grid of identity elements, O(nm)
//   SegTree2D(a)            build from grid a, O(nm)
//   set(x, y, v)            a[x][y] = v, O(log n log m)
//   get(x, y)               a[x][y], O(1)
//   query(r1, c1, r2, c2)   op over the rectangle [r1, r2) x [c1, c2), O(log n log m)
// memory: 4 n m T (2n rows of 2m)
template <class M>
struct SegTree2D {
    using T = typename M::T;
    int n, m;
    vector<vector<T>> t;

    SegTree2D(int n = 0, int m = 0): n(n), m(m), t(2 * n, vector<T>(2 * m, M::id())) {}

    SegTree2D(const vector<vector<T>> &a): SegTree2D(a.size(), a.empty() ? 0 : a[0].size()) {
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) t[n + i][m + j] = a[i][j];
        for (int i = n; i < 2 * n; i++)
            for (int j = m - 1; j > 0; j--) t[i][j] = M::op(t[i][2 * j], t[i][2 * j + 1]);
        for (int i = n - 1; i > 0; i--)
            for (int j = 1; j < 2 * m; j++) t[i][j] = M::op(t[2 * i][j], t[2 * i + 1][j]);
    }

    void set(int x, int y, T v) {
        x += n; y += m;
        t[x][y] = v;
        for (int j = y; j > 1; j >>= 1) t[x][j >> 1] = M::op(t[x][j & ~1], t[x][j | 1]);
        for (int i = x; i > 1; i >>= 1) {
            t[i >> 1][y] = M::op(t[i & ~1][y], t[i | 1][y]);
            for (int j = y; j > 1; j >>= 1)
                t[i >> 1][j >> 1] = M::op(t[i >> 1][j & ~1], t[i >> 1][j | 1]);
        }
    }

    T get(int x, int y) const { return t[x + n][y + m]; }

    T row_query(int i, int l, int r) const {  // op over columns [l, r) of tree row i
        T res = M::id();
        for (l += m, r += m; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res = M::op(res, t[i][l++]);
            if (r & 1) res = M::op(res, t[i][--r]);
        }
        return res;
    }

    T query(int r1, int c1, int r2, int c2) const {
        T res = M::id();
        for (int i = r1 + n, k = r2 + n; i < k; i >>= 1, k >>= 1) {
            if (i & 1) res = M::op(res, row_query(i++, c1, c2));
            if (k & 1) res = M::op(res, row_query(--k, c1, c2));
        }
        return res;
    }
};

// implicit segment tree on any integer range [lo, hi), nodes are created as needed (uses a monoid like Monoid above)
//   DynamicSegTree(lo, hi)   all identity elements, O(1)
//   set(p, v)                a[p] = v, O(log(hi - lo)) time and memory
//   update(p, v)             a[p] = op(a[p], v) (e.g. add to a count), O(log(hi - lo)) time and memory
//   get(p)                   a[p], O(log(hi - lo))
//   query(l, r)              op over [l, r), O(log(hi - lo))
// memory: nodes of sizeof(T) + 8 bytes: 2, plus at most ceil(log2(hi - lo)) per set / update
template <class M>
struct DynamicSegTree {
    using T = typename M::T;
    struct Node { T val; int l, r; };
    ll lo, hi;
    vector<Node> t;  // t[1] is the root; child index 0 means no child, and t[0] holds id()

    DynamicSegTree(ll lo, ll hi): lo(lo), hi(hi), t(2, Node{M::id(), 0, 0}) {}

    void set(ll p, const T &v) { modify(1, lo, hi, p, v, false); }
    void update(ll p, const T &v) { modify(1, lo, hi, p, v, true); }

    void modify(int x, ll a, ll b, ll p, const T &v, bool combine) {
        if (b - a == 1) {
            t[x].val = combine ? M::op(t[x].val, v) : v;
            return;
        }
        ll m = a + (b - a) / 2;
        bool left = p < m;
        if (!(left ? t[x].l : t[x].r)) {
            int c = t.size();
            t.push_back({M::id(), 0, 0});
            (left ? t[x].l : t[x].r) = c;
        }
        if (left) modify(t[x].l, a, m, p, v, combine);
        else modify(t[x].r, m, b, p, v, combine);
        t[x].val = M::op(t[t[x].l].val, t[t[x].r].val);
    }

    T get(ll p) const { return query(p, p + 1); }

    T query(ll l, ll r) const { return query(1, lo, hi, l, r); }

    T query(int x, ll a, ll b, ll l, ll r) const {
        if (!x || r <= a || b <= l) return M::id();
        if (l <= a && b <= r) return t[x].val;
        ll m = a + (b - a) / 2;
        return M::op(query(t[x].l, a, m, l, r), query(t[x].r, m, b, l, r));
    }
};

// segment tree beats on [l, r): range chmin, chmax and add with sum, max and min queries
// O((n + q) log n) without add, O((n + q) log^2 n) with add, amortized
//   SegTreeBeats(a)        build from a, O(n)
//   chmin(l, r, x)         a[i] = min(a[i], x) on [l, r)
//   chmax(l, r, x)         a[i] = max(a[i], x) on [l, r)
//   add(l, r, x)           a[i] += x on [l, r)
//   sum(l, r)              sum on [l, r)
//   max_val(l, r)          maximum on [l, r); requires l < r
//   min_val(l, r)          minimum on [l, r); requires l < r
// memory: 4n nodes of 56 bytes (224n bytes)
struct SegTreeBeats {
    static constexpr ll LIM = 4e18;
    struct Node { ll mx, mx2, mn, mn2, sum, lazy; int mxc, mnc; };
    int n;
    vector<Node> t;

    SegTreeBeats(const vector<ll> &a): n(a.size()), t(4 * max<size_t>(a.size(), 1)) {
        if (n) build(1, 0, n, a);
    }

    void pull(int k) {
        const Node &a = t[2 * k], &b = t[2 * k + 1];
        Node &c = t[k];
        c.sum = a.sum + b.sum;
        if (a.mx > b.mx) c.mx = a.mx, c.mxc = a.mxc, c.mx2 = max(a.mx2, b.mx);
        else if (a.mx < b.mx) c.mx = b.mx, c.mxc = b.mxc, c.mx2 = max(a.mx, b.mx2);
        else c.mx = a.mx, c.mxc = a.mxc + b.mxc, c.mx2 = max(a.mx2, b.mx2);
        if (a.mn < b.mn) c.mn = a.mn, c.mnc = a.mnc, c.mn2 = min(a.mn2, b.mn);
        else if (a.mn > b.mn) c.mn = b.mn, c.mnc = b.mnc, c.mn2 = min(a.mn, b.mn2);
        else c.mn = a.mn, c.mnc = a.mnc + b.mnc, c.mn2 = min(a.mn2, b.mn2);
    }

    void build(int k, int lo, int hi, const vector<ll> &a) {
        t[k].lazy = 0;
        if (hi - lo == 1) {
            t[k].mx = t[k].mn = t[k].sum = a[lo];
            t[k].mx2 = -LIM;
            t[k].mn2 = LIM;
            t[k].mxc = t[k].mnc = 1;
            return;
        }
        int mid = (lo + hi) / 2;
        build(2 * k, lo, mid, a);
        build(2 * k + 1, mid, hi, a);
        pull(k);
    }

    void tag_add(int k, int len, ll x) {
        Node &c = t[k];
        c.mx += x;
        c.mn += x;
        if (c.mx2 != -LIM) c.mx2 += x;
        if (c.mn2 != LIM) c.mn2 += x;
        c.sum += x * len;
        c.lazy += x;
    }

    void tag_chmin(int k, ll x) {  // requires mx2 < x < mx
        Node &c = t[k];
        c.sum += (x - c.mx) * c.mxc;
        if (c.mx == c.mn) c.mn = x;
        else if (c.mx == c.mn2) c.mn2 = x;
        c.mx = x;
    }

    void tag_chmax(int k, ll x) {  // requires mn < x < mn2
        Node &c = t[k];
        c.sum += (x - c.mn) * c.mnc;
        if (c.mn == c.mx) c.mx = x;
        else if (c.mn == c.mx2) c.mx2 = x;
        c.mn = x;
    }

    void push(int k, int lo, int hi) {
        int mid = (lo + hi) / 2;
        if (t[k].lazy) {
            tag_add(2 * k, mid - lo, t[k].lazy);
            tag_add(2 * k + 1, hi - mid, t[k].lazy);
            t[k].lazy = 0;
        }
        for (int c = 2 * k; c <= 2 * k + 1; c++) {
            if (t[c].mx > t[k].mx) tag_chmin(c, t[k].mx);
            if (t[c].mn < t[k].mn) tag_chmax(c, t[k].mn);
        }
    }

    void chmin(int l, int r, ll x) { if (n) chmin(1, 0, n, l, r, x); }

    void chmin(int k, int lo, int hi, int l, int r, ll x) {
        if (r <= lo || hi <= l || t[k].mx <= x) return;
        if (l <= lo && hi <= r && t[k].mx2 < x) {
            tag_chmin(k, x);
            return;
        }
        push(k, lo, hi);
        int mid = (lo + hi) / 2;
        chmin(2 * k, lo, mid, l, r, x);
        chmin(2 * k + 1, mid, hi, l, r, x);
        pull(k);
    }

    void chmax(int l, int r, ll x) { if (n) chmax(1, 0, n, l, r, x); }

    void chmax(int k, int lo, int hi, int l, int r, ll x) {
        if (r <= lo || hi <= l || t[k].mn >= x) return;
        if (l <= lo && hi <= r && t[k].mn2 > x) {
            tag_chmax(k, x);
            return;
        }
        push(k, lo, hi);
        int mid = (lo + hi) / 2;
        chmax(2 * k, lo, mid, l, r, x);
        chmax(2 * k + 1, mid, hi, l, r, x);
        pull(k);
    }

    void add(int l, int r, ll x) { if (n) add(1, 0, n, l, r, x); }

    void add(int k, int lo, int hi, int l, int r, ll x) {
        if (r <= lo || hi <= l) return;
        if (l <= lo && hi <= r) {
            tag_add(k, hi - lo, x);
            return;
        }
        push(k, lo, hi);
        int mid = (lo + hi) / 2;
        add(2 * k, lo, mid, l, r, x);
        add(2 * k + 1, mid, hi, l, r, x);
        pull(k);
    }

    // combines f over the nodes covering [l, r), starting from init
    template <class F>
    ll fold(int k, int lo, int hi, int l, int r, ll init, F f) {
        if (r <= lo || hi <= l) return init;
        if (l <= lo && hi <= r) return f(init, k);
        push(k, lo, hi);
        int mid = (lo + hi) / 2;
        return fold(2 * k + 1, mid, hi, l, r, fold(2 * k, lo, mid, l, r, init, f), f);
    }

    ll sum(int l, int r) { return n ? fold(1, 0, n, l, r, 0, [&](ll a, int k) { return a + t[k].sum; }) : 0; }
    ll max_val(int l, int r) { return fold(1, 0, n, l, r, -LIM, [&](ll a, int k) { return max(a, t[k].mx); }); }
    ll min_val(int l, int r) { return fold(1, 0, n, l, r, LIM, [&](ll a, int k) { return min(a, t[k].mn); }); }
};

// sortable segment tree: a sequence of (key, value) pairs where you can sort any range by key and fold any range
// (combine its values with the monoid M; op need not commute). Uses SegTree above
// keys are ints in [0, K), so compress large ones, and no two current elements may have the same key
// amortized O(log n + log K) per call, O((n + q) log K) memory
// how it works: the sequence is kept as runs sorted by key, each a segment tree over the keys holding its fold in both
// key orders, and the outer SegTree holds each run's fold at its first position. Sorting merges runs (segment tree
// merge), and a run is cut in two by rank where an operation starts or ends
//   SortableSegTree(K, key, val)   element i is (key[i], val[i]), O(n log K)
//   set(i, k, v)                   element i becomes (k, v)
//   sort(l, r, desc)               sort [l, r) by key, increasing (decreasing if desc)
//   query(l, r)                    op over [l, r) in the current order
// memory: key-tree nodes of 2 sizeof(T) + 12 bytes: n (ceil(log2 K) + 1) at build, about 2 log2 K more per cut
//         (merged-away nodes are reused), plus a SegTree over n
template <class M>
struct SortableSegTree {
    using T = typename M::T;
    struct Node { int l, r, cnt; T fwd, bwd; };  // fold in increasing / decreasing key order
    int n, K;
    vector<Node> t;  // t[0] is the empty node
    vector<int> freed, root;  // root[s] = key tree of the run starting at s
    vector<char> desc;
    std::set<int> starts;
    SegTree<M> outer;

    SortableSegTree(int K, const vector<int> &key, const vector<T> &val)
        : n(key.size()), K(K), t(1, Node{0, 0, 0, M::id(), M::id()}), root(n), desc(n, 0), outer(val) {
        for (int i = 0; i < n; i++) {
            root[i] = leaf(key[i], val[i]);
            starts.insert(i);
        }
    }

    int alloc() {
        if (freed.empty()) {
            t.push_back(t[0]);
            return t.size() - 1;
        }
        int x = freed.back();
        freed.pop_back();
        t[x] = t[0];
        return x;
    }

    void release(int x) {
        if (!x) return;
        release(t[x].l);
        release(t[x].r);
        freed.push_back(x);
    }

    int leaf(int k, const T &v) {  // a key tree with the single element (k, v)
        int res = alloc(), x = res;
        for (int lo = 0, hi = K;;) {
            t[x].cnt = 1;
            t[x].fwd = t[x].bwd = v;
            if (hi - lo == 1) return res;
            int mid = (lo + hi) / 2, c = alloc();
            if (k < mid) t[x].l = c, hi = mid;
            else t[x].r = c, lo = mid;
            x = c;
        }
    }

    void pull(int x) {
        const Node &a = t[t[x].l], &b = t[t[x].r];
        t[x].cnt = a.cnt + b.cnt;
        t[x].fwd = M::op(a.fwd, b.fwd);
        t[x].bwd = M::op(b.bwd, a.bwd);
    }

    int merge(int a, int b) {  // the keys are distinct, so two leaves never meet
        if (!a || !b) return a | b;
        t[a].l = merge(t[a].l, t[b].l);
        t[a].r = merge(t[a].r, t[b].r);
        freed.push_back(b);
        pull(a);
        return a;
    }

    pair<int, int> split(int a, int k) {  // {the k smallest keys, the rest}
        if (!a || k <= 0) return {0, a};
        if (k >= t[a].cnt) return {a, 0};
        int b = alloc(), c = t[a].l;
        if (k <= t[c].cnt) {
            auto [x, y] = split(c, k);
            t[b].l = y, t[b].r = t[a].r, t[a].l = x, t[a].r = 0;
        } else {
            auto [x, y] = split(t[a].r, k - t[c].cnt);
            t[b].r = y, t[a].r = x;
        }
        pull(a);
        pull(b);
        return {a, b};
    }

    T fold(int s) const { return desc[s] ? t[root[s]].bwd : t[root[s]].fwd; }

    void cut(int i) {  // make a run start at i
        if (i >= n || starts.count(i)) return;
        int s = *prev(starts.upper_bound(i)), k = i - s;
        auto [x, y] = split(root[s], desc[s] ? t[root[s]].cnt - k : k);
        if (desc[s]) swap(x, y);  // a decreasing run keeps its largest keys first
        root[s] = x, root[i] = y, desc[i] = desc[s];
        starts.insert(i);
        outer.set(s, fold(s));
        outer.set(i, fold(i));
    }

    void set(int i, int k, const T &v) {
        cut(i);
        cut(i + 1);
        release(root[i]);
        root[i] = leaf(k, v);
        desc[i] = 0;
        outer.set(i, v);
    }

    void sort(int l, int r, bool d = false) {
        if (l >= r) return;
        cut(l);
        cut(r);
        for (auto it = starts.upper_bound(l); it != starts.end() && *it < r; it = starts.erase(it)) {
            root[l] = merge(root[l], root[*it]);
            outer.set(*it, M::id());
        }
        desc[l] = d;
        outer.set(l, fold(l));
    }

    T query(int l, int r) {
        cut(l);
        cut(r);
        return outer.query(l, r);
    }
};

// segment tree merging: many segment trees over positions [0, n) that share one node pool. A tree is an int (its root),
// and 0 is the empty tree. Typical use: one tree per vertex, then a DFS merges the children's trees into the parent's,
// O(n log n) in total, since each merge step uses up a node
// when both trees have a value at a position, the two are combined with M::op (counts add up for a sum monoid), so op
// should be commutative if the order of the merges is not fixed
//   MergeSegTree(n)    empty pool, O(1)
//   add(x, p, v)       a[p] = op(a[p], v) in tree x (0 starts a new tree); returns the root, O(log n)
//   merge(x, y)        tree with a[p] = op(x's a[p], y's a[p]); x and y can't be used afterwards, O(common nodes)
//   split(x, k)        {positions < k, positions >= k} of tree x, which can't be used afterwards, O(log n)
//   query(x, l, r)     op over [l, r) in tree x, O(log n)
// memory: nodes of sizeof(T) + 8 bytes: at most ceil(log2 n) + 1 per add and ceil(log2 n) per split; merge allocates
//         nothing
template <class M>
struct MergeSegTree {
    using T = typename M::T;
    struct Node { T val; int l, r; };
    int n;
    vector<Node> t;

    MergeSegTree(int n): n(n), t(1, Node{M::id(), 0, 0}) {}

    int node() {
        t.push_back(Node{M::id(), 0, 0});
        return t.size() - 1;
    }

    void pull(int x) { t[x].val = M::op(t[t[x].l].val, t[t[x].r].val); }

    int add(int x, int p, const T &v) { return add(x, p, v, 0, n); }

    int add(int x, int p, const T &v, int lo, int hi) {
        if (!x) x = node();
        if (hi - lo == 1) {
            t[x].val = M::op(t[x].val, v);
            return x;
        }
        int m = (lo + hi) / 2;
        if (p < m) {
            int c = add(t[x].l, p, v, lo, m);
            t[x].l = c;
        } else {
            int c = add(t[x].r, p, v, m, hi);
            t[x].r = c;
        }
        pull(x);
        return x;
    }

    int merge(int x, int y) { return merge(x, y, 0, n); }

    int merge(int x, int y, int lo, int hi) {
        if (!x || !y) return x | y;
        if (hi - lo == 1) {
            t[x].val = M::op(t[x].val, t[y].val);
            return x;
        }
        int m = (lo + hi) / 2;
        t[x].l = merge(t[x].l, t[y].l, lo, m);
        t[x].r = merge(t[x].r, t[y].r, m, hi);
        pull(x);
        return x;
    }

    pair<int, int> split(int x, int k) { return split(x, k, 0, n); }

    pair<int, int> split(int x, int k, int lo, int hi) {
        if (!x) return {0, 0};
        if (k <= lo) return {0, x};
        if (k >= hi) return {x, 0};
        int m = (lo + hi) / 2, y = node();
        auto [a, b] = split(t[x].l, k, lo, m);
        auto [c, d] = split(t[x].r, k, m, hi);
        t[x].l = a, t[x].r = c, t[y].l = b, t[y].r = d;
        pull(x), pull(y);
        return {x, y};
    }

    T query(int x, int l, int r) const { return query(x, l, r, 0, n); }

    T query(int x, int l, int r, int lo, int hi) const {
        if (!x || r <= lo || hi <= l) return M::id();
        if (l <= lo && hi <= r) return t[x].val;
        int m = (lo + hi) / 2;
        return M::op(query(t[x].l, l, r, lo, m), query(t[x].r, l, r, m, hi));
    }
};

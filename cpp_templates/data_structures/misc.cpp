// Contents
//   Compressor       coordinate compression
//   MinStack         stack with minimum query
//   MinQueue         queue with minimum query
//   FoldDeque        deque with the fold of a monoid over all its elements in order (two stacks)
//   nearest_smaller  nearest smaller element on each side of every index (monotone stack), O(n)
//   max_rectangle    area of the largest rectangle in a histogram, using nearest_smaller above, O(n)
//   PersistentQueue  persistent queue: every push and pop makes a new version, O(1) memory per push
//   BitMultiset      multiset of integers in [0, 2^BITS)
//   FastSet          set of integers in [0, n) with successor and predecessor (64-ary bitset tree)
//   RangeMode        static range mode, online: a mode of a[l, r) and its count (sqrt decomposition),
//                    O(sqrt n) per query
//   IntervalMap      interval map (Chtholly tree): assign a value on [l, r) and iterate over the runs
//   IntervalSet      set of integers kept as disjoint intervals: add or remove [l, r), next uncovered integer
//   PrefixSum2D      static rectangle sums of a grid, O(1)
//   Difference2D     offline rectangle adds on a grid, O(1) each, then the resulting grid

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pll = pair<ll, ll>;
using ull = unsigned long long;

// coordinate compression
//   Compressor(a)   sorted distinct values of a, O(n log n)
//   id(x)           index of x, or of the first value above x if x is absent, O(log n)
//   val(i)          the i-th smallest distinct value, O(1)
//   size()          number of distinct values, O(1)
// memory: the distinct values (at most n T)
template <class T>
struct Compressor {
    vector<T> v;

    Compressor(vector<T> a = {}): v(move(a)) {
        sort(v.begin(), v.end());
        v.erase(unique(v.begin(), v.end()), v.end());
    }

    int id(const T &x) const { return lower_bound(v.begin(), v.end(), x) - v.begin(); }
    T val(int i) const { return v[i]; }
    int size() const { return v.size(); }
};

// stack with minimum query
//   empty()    true if the stack is empty, O(1)
//   push(x)    push x, O(1)
//   pop()      pop the top, O(1)
//   top()      top element, O(1)
//   min()      smallest element in the stack, O(1)
// memory: 16 bytes per element
struct MinStack {
    vector<pll> st;  // {value, min up to here}

    bool empty() const { return st.empty(); }
    void push(ll x) { st.push_back({x, st.empty() ? x : std::min(x, st.back().second)}); }
    void pop() { st.pop_back(); }
    ll top() const { return st.back().first; }
    ll min() const { return st.back().second; }
};

// queue with minimum query
//   empty()    true if the queue is empty, O(1)
//   push(x)    push x at the back, O(1)
//   pop()      pop the front, O(1) amortized
//   front()    front element, O(1) amortized
//   min()      smallest element in the queue, O(1)
// memory: 16 bytes per element
struct MinQueue {
    MinStack in, out;

    void flip() {
        if (!out.empty()) return;
        while (!in.empty()) {
            out.push(in.top());
            in.pop();
        }
    }

    bool empty() const { return in.empty() && out.empty(); }
    void push(ll x) { in.push(x); }
    void pop() { flip(); out.pop(); }
    ll front() { flip(); return out.top(); }

    ll min() const {
        if (in.empty()) return out.min();
        if (out.empty()) return in.min();
        return std::min(in.min(), out.min());
    }
};

// deque that knows the fold of all its elements, front to back: their sum, gcd, matrix product, ..., as given by the
// monoid M (see monoids.cpp); use push_back and pop_front for a sliding window
// how it works: two stacks, each keeping the fold of everything below; an empty side takes half of the other
//   push_front(x), push_back(x)   add x at that end, O(1)
//   pop_front(), pop_back()       remove from that end; the deque must not be empty, O(1) amortized
//   front(), back()               the element at that end; the deque must not be empty, O(1) amortized
//   fold()                        op over all elements from front to back, M::id() if empty, O(1)
//   size(), empty()               number of elements / whether there are none, O(1)
// memory: 2 T per element (the value and a fold), plus n T during a rebuild
template <class M>
struct FoldDeque {
    using T = typename M::T;
    vector<T> fv, fa, bv, ba;  // front stack (top = front) and back stack (top = back): values and folds

    void push_front(const T &x) {
        fv.push_back(x);
        fa.push_back(M::op(x, fa.empty() ? M::id() : fa.back()));
    }

    void push_back(const T &x) {
        bv.push_back(x);
        ba.push_back(M::op(ba.empty() ? M::id() : ba.back(), x));
    }

    void rebuild(bool front) {  // split all elements in half between the two stacks
        vector<T> all(fv.rbegin(), fv.rend());
        all.insert(all.end(), bv.begin(), bv.end());
        fv.clear(), fa.clear(), bv.clear(), ba.clear();
        int k = all.size(), m = front ? (k + 1) / 2 : k / 2;  // the side being popped gets at least one
        for (int i = m - 1; i >= 0; i--) push_front(all[i]);
        for (int i = m; i < k; i++) push_back(all[i]);
    }

    void pop_front() {
        if (fv.empty()) rebuild(true);
        fv.pop_back(), fa.pop_back();
    }

    void pop_back() {
        if (bv.empty()) rebuild(false);
        bv.pop_back(), ba.pop_back();
    }

    T front() {
        if (fv.empty()) rebuild(true);
        return fv.back();
    }

    T back() {
        if (bv.empty()) rebuild(false);
        return bv.back();
    }

    T fold() const { return M::op(fa.empty() ? M::id() : fa.back(), ba.empty() ? M::id() : ba.back()); }

    int size() const { return fv.size() + bv.size(); }
    bool empty() const { return fv.empty() && bv.empty(); }
};

// nearest smaller element on each side of every index (monotone stack): returns {l, r}, where l[i] = the last j < i
// with a[j] <= a[i] (-1 if none) and r[i] = the first j > i with a[j] < a[i] (n if none), O(n)
// a[i] is the leftmost minimum of a[x, y) exactly when l[i] < x <= i < y <= r[i], so each subarray is counted once:
// the sum of all subarray minimums is the sum of a[i] * (i - l[i]) * (r[i] - i)
// for the nearest greater element pass greater<>(); less_equal<>() moves the equality from l to r, so its l and the
// r of less<>() are strict on both sides
template <class T, class Cmp = less<>>
pair<vector<int>, vector<int>> nearest_smaller(const vector<T> &a, Cmp cmp = {}) {
    int n = a.size();
    vector<int> l(n, -1), r(n, n), st;  // st = indices still waiting for a smaller element, values nondecreasing
    for (int i = 0; i < n; i++) {
        while (!st.empty() && cmp(a[i], a[st.back()])) r[st.back()] = i, st.pop_back();
        if (!st.empty()) l[i] = st.back();
        st.push_back(i);
    }
    return {l, r};
}

// area of the largest rectangle in a histogram with bars of width 1 and heights h >= 0, using nearest_smaller above,
// O(n); for the largest all-ones rectangle in a grid, call it on each row's heights (ones in a row ending there)
ll max_rectangle(const vector<ll> &h) {
    auto [l, r] = nearest_smaller(h);
    ll best = 0;
    for (int i = 0; i < (int)h.size(); i++) best = max(best, h[i] * (r[i] - l[i] - 1));
    return best;
}

// persistent queue: push and pop make a new version and leave the old ones unchanged; version 0 is empty
// every element ever pushed is a node of a tree whose parent is the back of the version it was pushed onto;
// a version is {back node, size}, and its front is the ancestor of the back node at depth dep(back) - size + 1,
// found in O(log n) with skew-binary jump pointers (Myers), so each node costs O(1) memory
//   push(ver, x)    x pushed at the back of ver, returns the new version, O(1)
//   pop(ver)        ver without its front; ver must not be empty, returns the new version, O(1)
//   front(ver)      front element of ver; ver must not be empty, O(log n)
//   back(ver)       back element of ver; ver must not be empty, O(1)
//   size(ver)       number of elements in ver, O(1)
// memory: one node of sizeof(T) + 12 bytes per push, and 8 bytes per version
template <class T>
struct PersistentQueue {
    struct Node { int par, jump, dep; T val; };
    vector<Node> t{{0, 0, 0, T()}};  // t[0] is the root, below every element
    vector<pair<int, int>> vers{{0, 0}};  // {back node, size}

    int push(int ver, const T &x) {
        int p = vers[ver].first, j = t[p].jump;
        int jump = t[p].dep - t[j].dep == t[j].dep - t[t[j].jump].dep ? t[j].jump : p;
        t.push_back({p, jump, t[p].dep + 1, x});
        vers.push_back({(int)t.size() - 1, vers[ver].second + 1});
        return vers.size() - 1;
    }

    int pop(int ver) {
        vers.push_back({vers[ver].first, vers[ver].second - 1});
        return vers.size() - 1;
    }

    T front(int ver) const {
        auto [u, s] = vers[ver];
        int d = t[u].dep - s + 1;
        while (t[u].dep > d) u = t[t[u].jump].dep < d ? t[u].par : t[u].jump;
        return t[u].val;
    }

    T back(int ver) const { return t[vers[ver].first].val; }
    int size(int ver) const { return vers[ver].second; }
};

// multiset of integers in [0, 2^BITS)
//   insert(x)    add one copy of x, O(BITS)
//   erase(x)     remove one copy of x; x must be present, O(BITS)
//   nth(k)       k-th smallest element (0-indexed); requires k < size, O(BITS)
//   rank(x)      number of elements < x, for x <= 2^BITS (x = 2^BITS gives the size), O(BITS);
//                with nth: successor = nth(rank(x)) if rank(x) < size, predecessor = nth(rank(x + 1) - 1) if
//                rank(x + 1) > 0
//   size()       number of elements, O(1)
//   cnt[0][x]    number of copies of x
// memory: 2^(BITS + 1) - 2 ints (8 MB for BITS = 20)
template <int BITS = 20>
struct BitMultiset {
    vector<vector<int>> cnt;

    BitMultiset(): cnt(BITS) {
        for (int i = 0; i < BITS; i++) cnt[i].assign(1 << (BITS - i), 0);
    }

    void insert(int x) {
        for (int i = 0; i < BITS; i++, x >>= 1) cnt[i][x]++;
    }

    void erase(int x) {
        assert(cnt[0][x] > 0);  // x must be present
        for (int i = 0; i < BITS; i++, x >>= 1) cnt[i][x]--;
    }

    int size() const { return cnt[BITS - 1][0] + cnt[BITS - 1][1]; }

    int nth(int k) const {
        int res = 0;
        for (int i = BITS - 1; i >= 0; i--) {
            res <<= 1;
            if (cnt[i][res] <= k) {
                k -= cnt[i][res];
                res |= 1;
            }
        }
        return res;
    }

    int rank(int x) const {
        if (x >> BITS) return size();
        int res = 0;
        for (int i = 0; i < BITS; i++, x >>= 1) if (x & 1) res += cnt[i][x - 1];  // the left sibling is all smaller
        return res;
    }
};

// set of integers in [0, n) with successor and predecessor (64-ary bitset tree): a much faster std::set<int>; the
// O(log n) below is base 64, so at most 4 steps for n <= 1.6e7
//   FastSet(n)     empty set, O(n / 64)
//   insert(x)      add x (nothing happens if it is present), O(log n)
//   erase(x)       remove x (nothing happens if it is absent), O(log n)
//   contains(x)    true if x is in the set, O(1)
//   next(x)        smallest element >= x, -1 if none; any x works, O(log n)
//   prev(x)        largest element <= x, -1 if none; any x works, O(log n)
// memory: about n / 8 bytes
struct FastSet {
    int n;
    vector<vector<ull>> t;  // bit x of t[h] says whether word x of t[h - 1] is nonzero; t[0] is the set itself

    FastSet(int n = 0): n(n) {
        int m = max(n, 1);
        do t.emplace_back(m = (m + 63) / 64);
        while (m > 1);
    }

    bool contains(int x) const { return t[0][x >> 6] >> (x & 63) & 1; }

    void insert(int x) {
        for (auto &v : t) v[x >> 6] |= 1ULL << (x & 63), x >>= 6;
    }

    void erase(int x) {
        for (auto &v : t) {
            v[x >> 6] &= ~(1ULL << (x & 63));
            if (v[x >> 6]) break;
            x >>= 6;
        }
    }

    int next(int x) const {
        x = max(x, 0);
        for (int h = 0; h < (int)t.size() && x >> 6 < (int)t[h].size(); h++, x = (x >> 6) + 1) {
            ull w = t[h][x >> 6] >> (x & 63);
            if (!w) continue;
            x += __builtin_ctzll(w);
            while (h--) x = x << 6 | __builtin_ctzll(t[h][x]);
            return x;
        }
        return -1;
    }

    int prev(int x) const {
        x = min(x, n - 1);
        for (int h = 0; h < (int)t.size() && x >= 0; h++, x = (x >> 6) - 1) {
            ull w = t[h][x >> 6] << (63 - (x & 63));
            if (!w) continue;
            x -= __builtin_clzll(w);
            while (h--) x = x << 6 | (63 - __builtin_clzll(t[h][x]));
            return x;
        }
        return -1;
    }
};

// static range mode, online: {a mode of a[l, r), its count}; values can be any integers
// blocks of about sqrt n elements with the mode of every run of whole blocks precomputed; a query starts from that and
// tries each leftover element by jumping in its value's position list (a value whose first occurrence in [l, r) is a
// left leftover is counted from there forward, one whose last occurrence is a right leftover backward)
//   RangeMode(a)   build, O(n sqrt n) time, O(n) memory
//   query(l, r)    {mode, count} of a[l, r), l < r, O(sqrt n)
// memory: O(n): n ll, 3n ints, one position list per distinct value, and about n int pairs for the block table
struct RangeMode {
    int n, bs;
    vector<ll> vals;
    vector<int> c, at;                    // compressed value of a[i], index of i in pos[c[i]]
    vector<vector<int>> pos;              // positions of each value, increasing
    vector<vector<pair<int, int>>> blk;  // blk[i][j] = {mode, count} of blocks i..j

    RangeMode(const vector<ll> &a): n(a.size()), vals(a), c(n), at(n) {
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        pos.resize(vals.size());
        for (int i = 0; i < n; i++) {
            c[i] = lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin();
            at[i] = pos[c[i]].size();
            pos[c[i]].push_back(i);
        }
        bs = max(1, (int)sqrt(n));
        int nb = (n + bs - 1) / bs;
        blk.assign(nb, vector<pair<int, int>>(nb));
        vector<int> cnt(vals.size());
        for (int i = 0; i < nb; i++) {
            pair<int, int> best{0, 0};
            for (int j = i; j < nb; j++) {
                for (int p = j * bs; p < min(n, (j + 1) * bs); p++) {
                    if (++cnt[c[p]] > best.second) best = {c[p], cnt[c[p]]};
                }
                blk[i][j] = best;
            }
            for (int p = i * bs; p < n; p++) cnt[c[p]]--;
        }
    }

    pair<ll, int> query(int l, int r) const {
        int bl = (l + bs - 1) / bs, br = r / bs, lend = r, rbeg = r;  // whole blocks bl..br-1
        int mode = c[l], best = 0;
        if (bl < br) tie(mode, best) = blk[bl][br - 1], lend = bl * bs, rbeg = br * bs;
        for (int p = l; p < lend; p++) {
            const vector<int> &ps = pos[c[p]];
            while (at[p] + best < (int)ps.size() && ps[at[p] + best] < r) best++, mode = c[p];
        }
        for (int p = rbeg; p < r; p++) {
            const vector<int> &ps = pos[c[p]];
            while (at[p] - best >= 0 && ps[at[p] - best] >= l) best++, mode = c[p];
        }
        return {vals[mode], best};
    }
};

// interval map (Chtholly tree / ODT): the values of positions [lo, hi), kept as runs of equal value. assign makes a
// whole range one run, and any other operation is a loop over the runs of a range. It is fast when there are many
// assigns (random ones give O(n log log n) runs visited in all, expected), and slow (all runs every time) when there
// are few. m maps the start of each run to its value, and a run ends at the next key (hi is a sentinel key);
// neighboring runs may hold the same value, since nothing merges them
// every position passed in must lie in [lo, hi] (assign and for_each need lo <= l and r <= hi)
//   IntervalMap(lo, hi, x)   positions [lo, hi) all set to x, O(1)
//   split(x)                 make a run start at x, lo <= x <= hi; returns it, O(log runs)
//   assign(l, r, x)          set positions [l, r) to x, O(log runs) amortized
//   for_each(l, r, f)        f(a, b, value) for each run [a, b) of [l, r), in order; value is a reference, so f can
//                            change it (e.g. add to it), O(log runs + runs touched)
//   get(x)                   the value at position x, O(log runs)
// memory: one map node (about 40 + sizeof(T) bytes) per run
template <class T>
struct IntervalMap {
    map<ll, T> m;

    IntervalMap(ll lo, ll hi, T x) { m[lo] = x, m[hi] = x; }

    typename map<ll, T>::iterator split(ll x) {
        auto it = m.lower_bound(x);
        if (it->first == x) return it;
        return m.emplace_hint(it, x, prev(it)->second);
    }

    void assign(ll l, ll r, T x) {
        if (l >= r) return;
        auto il = split(l), ir = split(r);
        il->second = x;
        m.erase(next(il), ir);
    }

    template <class F>
    void for_each(ll l, ll r, F f) {
        if (l >= r) return;
        for (auto it = split(l), ir = split(r); it != ir; it++) f(it->first, next(it)->first, it->second);
    }

    T get(ll x) const { return prev(m.upper_bound(x))->second; }
};

// set of integers kept as disjoint intervals [a, b), merged when they touch
//   add(l, r)         insert every integer of [l, r), O(log n) amortized
//   remove(l, r)      erase every integer of [l, r), O(log n) amortized
//   covers(l, r)      true if all of [l, r) is in the set, O(log n)
//   next_free(x)      smallest y >= x that is not in the set, O(log n)
//   len               number of integers in the set
//   m                 the intervals, as a map from a to b
// memory: one map node (about 48 bytes) per interval
struct IntervalSet {
    map<ll, ll> m;
    ll len = 0;

    void add(ll l, ll r) {
        if (l >= r) return;
        auto it = m.upper_bound(l);
        if (it != m.begin() && prev(it)->second >= l) it--;
        for (; it != m.end() && it->first <= r; it = m.erase(it)) {
            len -= it->second - it->first;
            l = min(l, it->first), r = max(r, it->second);
        }
        m[l] = r;
        len += r - l;
    }

    void remove(ll l, ll r) {
        if (l >= r) return;
        auto it = m.upper_bound(l);
        if (it != m.begin() && prev(it)->second > l) it--;
        while (it != m.end() && it->first < r) {
            auto [a, b] = *it;
            it = m.erase(it);
            len -= min(b, r) - max(a, l);
            if (a < l) m[a] = l;
            if (b > r) m[r] = b;
        }
    }

    ll next_free(ll x) const {
        auto it = m.upper_bound(x);
        return it != m.begin() && prev(it)->second > x ? prev(it)->second : x;
    }

    bool covers(ll l, ll r) const { return l >= r || next_free(l) >= r; }
};

// static rectangle sums of an n x m grid over any T with + and -
//   PrefixSum2D(a)           build from the grid a, O(nm)
//   sum(r1, c1, r2, c2)      sum over [r1, r2) x [c1, c2), O(1)
// memory: (n + 1) (m + 1) T
template <class T = ll>
struct PrefixSum2D {
    vector<vector<T>> s;  // s[i][j] = sum over [0, i) x [0, j)

    PrefixSum2D(const vector<vector<T>> &a): s(a.size() + 1, vector<T>(a.empty() ? 1 : a[0].size() + 1)) {
        for (int i = 0; i + 1 < (int)s.size(); i++) {
            for (int j = 0; j + 1 < (int)s[0].size(); j++)
                s[i + 1][j + 1] = a[i][j] + s[i][j + 1] + s[i + 1][j] - s[i][j];
        }
    }

    T sum(int r1, int c1, int r2, int c2) const { return s[r2][c2] - s[r1][c2] - s[r2][c1] + s[r1][c1]; }
};

// rectangle adds on an n x m grid of zeros, all before reading it, over any T with + and -
//   Difference2D(n, m)           zeros, O(nm)
//   add(r1, c1, r2, c2, v)       add v to every cell of [r1, r2) x [c1, c2), O(1)
//   grid()                       the n x m grid after all the adds, O(nm)
// memory: (n + 1) (m + 1) T
template <class T = ll>
struct Difference2D {
    vector<vector<T>> d;

    Difference2D(int n, int m): d(n + 1, vector<T>(m + 1)) {}

    void add(int r1, int c1, int r2, int c2, T v) {
        d[r1][c1] += v, d[r2][c2] += v;
        d[r1][c2] -= v, d[r2][c1] -= v;
    }

    vector<vector<T>> grid() const {
        int n = d.size() - 1, m = d[0].size() - 1;
        vector<vector<T>> a(n, vector<T>(m));
        for (int i = 0; i < n; i++) {
            T row = T();  // sum of d[i][0..j]
            for (int j = 0; j < m; j++) row += d[i][j], a[i][j] = i ? a[i - 1][j] + row : row;
        }
        return a;
    }
};

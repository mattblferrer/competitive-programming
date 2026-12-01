// github.com/mattblferrer/competitive-programming

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pll = pair<ll, ll>;
using ull = unsigned long long;
using i128 = __int128;
using u128 = unsigned __int128;
const ld PI = acosl(-1);
const ld EPS = 1e-9;
const ll INF = 2e18;
const ll MOD = 1'000'000'007;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

#ifdef LOCAL
#define dbg(x) cerr << #x << " = " << (x) << '\n'
#else
#define dbg(x)
#endif

// iterative segment tree, point update, query on [l, r)
// example monoid (sum): id() is the identity, op must be associative (more in monoids.cpp)
// memory: T = 8 bytes (a SegTree node holds one T)
struct Monoid {
    using T = ll;
    static T id() { return LLONG_MAX; }
    static T op(const T &a, const T &b) { return min(a, b); }
};

// SegTree<M>: works with any monoid M shaped like Monoid above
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

void solve() {
    ll n, q;
    cin >> n >> q;
    vector<ll> a(n);
    for (ll i = 0; i < n; i++) cin >> a[i];

    SegTree<Monoid> tree(a);
    for (ll qi = 0; qi < q; qi++) {
        ll type;
        cin >> type;
        if (type == 1) {
            ll i, x;
            cin >> i >> x;
            i--;
            tree.set(i, x);
        }
        else if (type == 2) {
            ll l, r;
            cin >> l >> r;
            l--; r--;
            cout << tree.query(l, r + 1) << "\n";
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

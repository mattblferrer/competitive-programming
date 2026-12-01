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

struct MinM {
    using T = ll;
    static T id() { return LLONG_MAX; }
    static T op(const T &a, const T &b) { return min(a, b); }
};

// range add, range min / max (the id() checks keep padding at infinity)
// memory: T = 8 bytes, F = 8 bytes (AddMin and AddMax)
struct AddMin: MinM {
    using F = ll;
    static F fid() { return 0; }
    static T apply(const F &f, const T &x) { return x == LLONG_MAX ? x : x + f; }
    static F compose(const F &f, const F &g) { return f + g; }
};

// LazySegTree<S>: works with any S shaped like Spec above (ready-made ones in monoids.cpp)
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

void solve() {
    ll n, q;
    cin >> n >> q;
    vector<ll> a(n);
    for (ll i = 0; i < n; i++) cin >> a[i];

    LazySegTree<AddMin> tree(a);
    for (ll qi = 0; qi < q; qi++) {
        ll type;
        cin >> type;
        if (type == 1) {
            ll l, r, x;
            cin >> l >> r >> x;
            l--; r--;
            tree.update(l, r + 1, x);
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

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

// Fenwick tree (0-indexed) over any T with + and - (ll, ModInt, double, ...); Fenwick<> is ll
//   Fenwick(n)           n zeros, O(n)
//   Fenwick(a)           build from a, O(n)
//   add(i, v)            a[i] += v, O(log n)
//   sum(r)               sum of a[0..r), O(log n)
//   sum(l, r)            sum of a[l..r), O(log n)
//   get(i)               a[i], O(log n)
//   set(i, v)            a[i] = v, O(log n)
//   lower_bound(s)       smallest p with sum(p + 1) >= s, n if none; requires a[i] >= 0, O(log n)
// memory: n + 1 T
template <class T = ll>
struct Fenwick {
    int n;
    vector<T> t;

    Fenwick(int n = 0): n(n), t(n + 1, T()) {}

    Fenwick(const vector<T> &a): Fenwick((int)a.size()) {
        for (int i = 1; i <= n; i++) {
            t[i] += a[i - 1];
            int j = i + (i & -i);
            if (j <= n) t[j] += t[i];
        }
    }

    void add(int i, T v) {
        for (i++; i <= n; i += i & -i) t[i] += v;
    }

    T sum(int r) const {
        T res = T();
        for (; r > 0; r -= r & -r) res += t[r];
        return res;
    }

    T sum(int l, int r) const { return sum(r) - sum(l); }

    T get(int i) const { return sum(i, i + 1); }

    void set(int i, T v) { add(i, v - get(i)); }

    int lower_bound(T s) const {
        int p = 0;
        for (int k = n ? __lg(n) : 0; k >= 0 && n; k--) {
            if (p + (1 << k) <= n && t[p + (1 << k)] < s) {
                p += 1 << k;
                s -= t[p];
            }
        }
        return p;
    }
};

// centroid decomposition, 0-indexed: each step removes a centroid c (no remaining component bigger than half), so
// the centroid tree has depth O(log n), and every path u - v passes through the lowest common centroid ancestor of
// u and v; so a query over all paths from u is a loop over anc[u] (example: NearestPainted below)
//   CentroidDecomp(adj)   build the decomposition, O(n log n)
//   cpar[c]               parent of centroid c in the centroid tree, -1 for the first centroid
//   anc[u]                {centroid, distance from u} for every centroid tree ancestor of u, u itself last
// memory: a copy of adj, about 7 ints per vertex, and the anc lists: at most n (floor(log2 n) + 1) pairs of ints
struct CentroidDecomp {
    int n;
    vector<vector<int>> adj;
    vector<char> removed;
    vector<int> sz, par, dist, cpar;
    vector<vector<pair<int, int>>> anc;

    CentroidDecomp(const vector<vector<int>> &adj)
        : n(adj.size()), adj(adj), removed(n), sz(n), par(n), dist(n), cpar(n, -1), anc(n) {
        if (n) build(0, -1);
    }

    vector<int> bfs(int s) {  // unremoved component of s in BFS order, filling par[] and dist[] from s
        vector<int> order{s};
        par[s] = -1;
        dist[s] = 0;
        for (int i = 0; i < (int)order.size(); i++) {
            int u = order[i];
            for (int v : adj[u]) {
                if (v == par[u] || removed[v]) continue;
                par[v] = u;
                dist[v] = dist[u] + 1;
                order.push_back(v);
            }
        }
        return order;
    }

    void build(int s, int p) {  // decompose the component of s, whose centroid gets parent p
        vector<int> order = bfs(s);
        for (int i = (int)order.size() - 1; i >= 0; i--) {  // subtree sizes, children before parents
            int u = order[i];
            sz[u] = 1;
            for (int v : adj[u]) if (v != par[u] && !removed[v]) sz[u] += sz[v];
        }
        int total = order.size(), c = s;
        for (bool moved = true; moved;) {  // walk toward the heavy child until none has more than half
            moved = false;
            for (int v : adj[c]) {
                if (v != par[c] && !removed[v] && sz[v] * 2 > total) {
                    c = v;
                    moved = true;
                    break;
                }
            }
        }
        cpar[c] = p;
        for (int u : bfs(c)) anc[u].push_back({c, dist[u]});
        removed[c] = true;
        for (int v : adj[c]) if (!removed[v]) build(v, c);
    }
};

// queries on the vertices at distance [l, r) from a vertex u, using CentroidDecomp above; T needs + and -
// at each centroid c above u, the vertices of its component are counted by their distance from c, and those in the
// same child component as u are taken back out. Use only one of the two pairs of calls on an object:
//   ContourQuery(adj)          all values 0, O(n log n)
//   add(u, x)                  value of u += x, O(log^2 n)
//   sum(u, l, r)               sum of the values at distance [l, r) from u, O(log^2 n)
//   add_range(u, l, r, x)      value += x for every vertex at distance [l, r) from u, O(log^2 n)
//   get(u)                     value of u, O(log^2 n)
// memory: a CentroidDecomp, plus 2 Fenwick trees per vertex, at most 2 n (log2 n + 1) T in total
template <class T = ll>
struct ContourQuery {
    CentroidDecomp cd;
    vector<Fenwick<T>> t;  // over the component of c, by distance: t[2c] from c, t[2c + 1] from cpar[c]

    ContourQuery(const vector<vector<int>> &adj): cd(adj) {
        int n = adj.size();
        vector<int> a(n, 0), b(n, 0);
        for (auto &anc : cd.anc) {
            for (int i = 0; i < (int)anc.size(); i++) {
                int c = anc[i].first;
                a[c] = max(a[c], anc[i].second + 1);
                if (i) b[c] = max(b[c], anc[i - 1].second + 1);
            }
        }
        for (int c = 0; c < n; c++) t.emplace_back(a[c]), t.emplace_back(b[c]);
    }

    template <class F>
    void visit(int u, F f) const {  // f(k, distance from u to where t[k] measures from) for every tree holding u
        auto &anc = cd.anc[u];
        for (int i = 0; i < (int)anc.size(); i++) {
            f(2 * anc[i].first, anc[i].second);
            if (i) f(2 * anc[i].first + 1, anc[i - 1].second);
        }
    }

    void add(int u, T x) {
        visit(u, [&](int k, int d) { t[k].add(d, x); });
    }

    T sum(int u, int l, int r) const {
        T res = T();
        visit(u, [&](int k, int d) {
            T s = t[k].sum(clamp(l - d, 0, t[k].n), clamp(r - d, 0, t[k].n));
            if (k % 2) res -= s;
            else res += s;
        });
        return res;
    }

    void add_range(int u, int l, int r, T x) {
        visit(u, [&](int k, int d) {  // on the differences; adding at the end of a tree does nothing
            t[k].add(clamp(l - d, 0, t[k].n), x), t[k].add(clamp(r - d, 0, t[k].n), T() - x);
        });
    }

    T get(int u) const {
        T res = T();
        visit(u, [&](int k, int d) {
            if (k % 2) res -= t[k].sum(d + 1);
            else res += t[k].sum(d + 1);
        });
        return res;
    }
};

void solve() {
    ll n, q;
    cin >> n >> q;
    vector<ll> a(n);
    for (ll i = 0; i < n; i++) cin >> a[i];
    vector<vector<int>> adj(n);
    for (ll i = 0; i < n - 1; i++) {
        ll u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    ContourQuery cq(adj);
    for (ll i = 0; i < n; i++) cq.add(i, a[i]);
    for (ll i = 0; i < q; i++) {
        ll type;
        cin >> type;
        if (type == 0) {
            ll p, x;
            cin >> p >> x;
            cq.add(p, x);
        }
        if (type == 1) {
            ll p, l, r;
            cin >> p >> l >> r;
            cout << cq.sum(p, l, r) << "\n";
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

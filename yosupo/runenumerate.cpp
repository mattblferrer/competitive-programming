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

// SparseTable<S>: static range query; S is a monoid from monoids.cpp (MinM, MaxM, GcdM, ...) whose op is idempotent
// (op(x, x) = x); only S::T and S::op are used, so a struct with just those two works too
//   SparseTable(a)   build from a, O(n log n)
//   query(l, r)      op over [l, r); requires l < r, O(1)
// memory: at most n (floor(log2 n) + 1) T
template <class S>
struct SparseTable {
    using T = typename S::T;
    vector<vector<T>> t;

    SparseTable(const vector<T> &a = {}): t(1, a) {
        int n = a.size();
        for (int j = 1; (1 << j) <= n; j++) {
            t.emplace_back(n - (1 << j) + 1);
            for (int i = 0; i + (1 << j) <= n; i++)
                t[j][i] = S::op(t[j - 1][i], t[j - 1][i + (1 << (j - 1))]);
        }
    }

    T query(int l, int r) const {
        int k = __lg(r - l);
        return S::op(t[k][l], t[k][r - (1 << k)]);
    }
};

// suffix array and LCP array
//   SuffixArray(s)   sa[i] = start of the i-th smallest suffix, rank = inverse of sa,
//                    lcp[i] = longest common prefix of suffixes sa[i] and sa[i + 1], O(n log n)
//   count(p)         number of occurrences of p in s, O(|p| log n)
// memory: the string and 3 int arrays (sa, rank, lcp): about 13n bytes; building uses about 20n more
struct SuffixArray {
    string s;
    int n;
    vector<int> sa, rank, lcp;

    SuffixArray(const string &str): s(str), n(str.size()) {
        string t = s + char(0);  // the sentinel sorts before every other character
        int m = n + 1, classes = 1;
        vector<int> p(m), c(m), np(m), nc(m), cnt(max(m, 256) + 1, 0);
        for (int i = 0; i < m; i++) cnt[(unsigned char)t[i]]++;
        for (int i = 1; i < 256; i++) cnt[i] += cnt[i - 1];
        for (int i = m - 1; i >= 0; i--) p[--cnt[(unsigned char)t[i]]] = i;
        c[p[0]] = 0;
        for (int i = 1; i < m; i++) {
            if (t[p[i]] != t[p[i - 1]]) classes++;
            c[p[i]] = classes - 1;
        }
        for (int h = 0; (1 << h) < m; h++) {
            for (int i = 0; i < m; i++) np[i] = (p[i] - (1 << h) + m) % m;
            fill(cnt.begin(), cnt.begin() + classes, 0);
            for (int i = 0; i < m; i++) cnt[c[np[i]]]++;
            for (int i = 1; i < classes; i++) cnt[i] += cnt[i - 1];
            for (int i = m - 1; i >= 0; i--) p[--cnt[c[np[i]]]] = np[i];
            nc[p[0]] = 0;
            classes = 1;
            for (int i = 1; i < m; i++) {
                pair<int, int> cur = {c[p[i]], c[(p[i] + (1 << h)) % m]};
                pair<int, int> prev = {c[p[i - 1]], c[(p[i - 1] + (1 << h)) % m]};
                if (cur != prev) classes++;
                nc[p[i]] = classes - 1;
            }
            c.swap(nc);
        }
        sa.assign(p.begin() + 1, p.end());  // drop the sentinel
        rank.assign(n, 0);
        for (int i = 0; i < n; i++) rank[sa[i]] = i;
        lcp.assign(max(n - 1, 0), 0);
        for (int i = 0, k = 0; i < n; i++) {
            if (rank[i] == n - 1) {
                k = 0;
                continue;
            }
            int j = sa[rank[i] + 1];
            while (i + k < n && j + k < n && s[i + k] == s[j + k]) k++;
            lcp[rank[i]] = k;
            if (k) k--;
        }
    }

    int count(const string &q) const {
        int m = q.size();
        int lo = partition_point(sa.begin(), sa.end(), [&](int i) { return s.compare(i, m, q) < 0; }) - sa.begin();
        int hi = partition_point(sa.begin(), sa.end(), [&](int i) { return s.compare(i, m, q) <= 0; }) - sa.begin();
        return hi - lo;
    }
};

// longest common prefix of the suffixes starting at i and j, in O(1) per query after O(n log n)
//   SuffixLcp L(sa)   range-min table over sa.lcp, O(n log n)
//   L.lcp(i, j)       length of the longest common prefix of s[i..] and s[j..], O(1)
// memory: about (n - 1)(floor(log2 n) + 1) ints (a sparse table over lcp)
// NEEDS: SparseTable (data_structures/sparse_table.cpp)
template <class S> struct SparseTable;
struct LcpMin {
    using T = int;
    static T op(T a, T b) { return min(a, b); }
};
template <class M = LcpMin>  // a template only so that this compiles without SparseTable pasted yet
struct SuffixLcp {
    const SuffixArray &sa;
    SparseTable<M> st;

    SuffixLcp(const SuffixArray &sa): sa(sa), st(sa.lcp) {}

    int lcp(int i, int j) const {
        if (i == j) return sa.n - i;
        int a = sa.rank[i], b = sa.rank[j];
        if (a > b) swap(a, b);
        return st.query(a, b);  // lcp[k] is for the neighbours sa[k], sa[k + 1]
    }
};

// all runs of s: {p, l, r} for every maximal s[l, r) with smallest period p and r - l >= 2p, sorted, O(n log n)
// (Runs theorem: each run has a Lyndon root s[i, i + p) that, under < or reversed <, is the longest Lyndon word at i;
// that root is s[i, j) for the first j > i whose suffix is smaller, then extend by the common suffix and prefix)
// s must not contain char(0); there are fewer than n runs
// NEEDS: SuffixArray, SuffixLcp above, SparseTable (data_structures/sparse_table.cpp)
template <class M = LcpMin>  // a template only so that this compiles without SparseTable pasted yet
vector<array<int, 3>> runs(const string &s) {
    int n = s.size();
    SuffixArray fa(s), ba(string(s.rbegin(), s.rend()));
    SuffixLcp<M> F(fa), B(ba);
    auto lcp = [&](int i, int j) { return j == n ? 0 : F.lcp(i, j); };      // of s[i..] and s[j..]
    auto lcs = [&](int i, int j) { return i == 0 ? 0 : B.lcp(n - i, n - j); };  // of s[..i) and s[..j)
    vector<array<int, 3>> res;
    vector<int> nxt(n);
    for (int inv = 0; inv < 2; inv++) {
        auto smaller = [&](int i, int j) {  // s[i..] < s[j..] under this order, the end of s being smallest
            int l = lcp(i, j);
            return j + l < n && ((s[i + l] < s[j + l]) ^ inv);
        };
        for (int i = n - 1; i >= 0; i--) {
            int j = i + 1;
            while (j < n && smaller(i, j)) j = nxt[j];
            nxt[i] = j;
        }
        for (int i = 0; i < n; i++) {
            int j = nxt[i], p = j - i, l = i - lcs(i, j), r = j + lcp(i, j);
            if (r - l >= 2 * p) res.push_back({p, l, r});
        }
    }
    sort(res.begin(), res.end());
    res.erase(unique(res.begin(), res.end()), res.end());
    return res;
}

void solve() {
    string s;
    cin >> s;
    vector<array<int, 3>> res = runs(s);
    cout << res.size() << "\n";
    for (auto [t, l, r] : res) cout << t << " " << l << " " << r << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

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

template <class T>
struct Matrix {
    static T zero, one;
    int n, m;  // n rows, m cols
    vector<vector<T>> a;

    Matrix(int n, int m, bool identity = false): n(n), m(m), a(n, vector<T>(m, zero)) {
        if (identity) for (int i = 0; i < min(n, m); i++) a[i][i] = one;
    }

    Matrix(const vector<vector<T>> &vals): n(vals.size()), m(vals.empty() ? 0 : vals[0].size()), a(vals) {}

    vector<T> &operator[](int i) { return a[i]; }
    const vector<T> &operator[](int i) const { return a[i]; }

    Matrix operator+(const Matrix &o) const {
        assert(n == o.n && m == o.m);
        Matrix res = *this;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) res.a[i][j] = res.a[i][j] + o.a[i][j];
        return res;
    }

    Matrix operator*(const Matrix &o) const {
        assert(m == o.n);
        Matrix res(n, o.m);
        for (int i = 0; i < n; i++) {
            for (int k = 0; k < m; k++) {
                if (a[i][k] == zero) continue;  // skips sparse rows; 0 * x = 0 in any ring
                const T &aik = a[i][k];
                for (int j = 0; j < o.m; j++) res.a[i][j] = res.a[i][j] + aik * o.a[k][j];
            }
        }
        return res;
    }

    vector<T> operator*(const vector<T> &v) const {
        assert((int)v.size() == m);
        vector<T> res(n, zero);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) res[i] = res[i] + a[i][j] * v[j];
        return res;
    }

    Matrix pow(ll p) const {
        assert(n == m);
        Matrix result(n, n, true), base = *this;
        for (; p > 0; p >>= 1, base = base * base) if (p & 1) result = result * base;
        return result;
    }

    void print() const {
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) cout << a[i][j] << " \n"[j == m - 1];
    }
};
template <class T> T Matrix<T>::zero = T(0);
template <class T> T Matrix<T>::one = T(1);

// (min, +) semiring for Matrix, which sets its zero = INF and one = 0: entry [i][j] is the cheapest walk i -> j, INF
// if there is none (a default MinPlus), so fill the adjacency matrix with min(adj[u][v].x, w); weights may be negative.
// a * b joins walks, so pow(k) gives the cheapest walks with exactly k edges. (max, +): swap min for max, INF for -INF
struct MinPlus {
    ll x;
    MinPlus(ll x = INF): x(x) {}
    MinPlus operator+(const MinPlus &o) const { return min(x, o.x); }
    MinPlus operator*(const MinPlus &o) const { return x == INF || o.x == INF ? INF : x + o.x; }
    bool operator==(const MinPlus &o) const { return x == o.x; }
    friend ostream &operator<<(ostream &os, const MinPlus &v) { return os << v.x; }
};
template <> MinPlus Matrix<MinPlus>::zero = INF;
template <> MinPlus Matrix<MinPlus>::one = 0;

void solve() {
    ll n, m, k;
    cin >> n >> m >> k;
    vector<vector<MinPlus>> adj(n, vector<MinPlus>(n));
    for (ll i = 0; i < m; i++) {
        ll ai, bi, ci;
        cin >> ai >> bi >> ci;
        ai--; bi--;
        adj[ai][bi] = MinPlus(ci);
    }
    Matrix<MinPlus> mat(adj);
    mat = mat.pow(k);
    ll ans = INF;
    for (ll i = 0; i < n; i++) {
        for (ll j = 0; j < n; j++) {
            ans = min(ans, mat[i][j].x);
        }
    }
    if (ans == INF) cout << "IMPOSSIBLE\n";
    else cout << ans;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

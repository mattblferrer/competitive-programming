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

// dense matrix over T, which needs +, * and ==: Matrix<mint> (ModInt from modint.cpp) for a modulus, Matrix<ll> or
// Matrix<double> otherwise. zero and one are T(0) and T(1); for a (min, +) matrix (e.g. shortest walks with exactly k
// edges via pow), make T a struct whose + is min and * is +, and set Matrix<T>::zero = INF, Matrix<T>::one = 0 first
// ((max, +): + is max and zero = -INF)
//   Matrix(n, m, identity)   n x m zero matrix (identity if requested), O(nm)
//   Matrix(vals)             from a 2D vector, O(nm)
//   a[i]                     row access, O(1)
//   a + b                    sum, O(nm)
//   a * b                    product; requires a.m == b.n, O(n * m * b.m)
//   a * v                    matrix times the column vector v; requires v.size() == m, O(nm)
//   pow(p)                   a^p for a square matrix, O(n^3 log p)
//   print()                  print the matrix, one row per line, O(nm)
// memory: n m T, plus 24 bytes per row
template <class T>
struct Matrix {
    static inline T zero = T(0), one = T(1);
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

void solve() {
    ll n;
    ld p;
    cin >> n >> p;
    vector<vector<ld>> feed = {{1 - p, p},{p, 1 - p}};
    Matrix<ld> m(feed);
    cout << m.pow(n).a[0][0];
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

// Contents
//   Matrix   dense matrix over any ring T (ModInt, ll, double, a (min, +) semiring, ...): +, *, pow, matrix * vector
//   MinPlus  (min, +) semiring for Matrix: pow(k) gives the cheapest walks with exactly k edges

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pll = pair<ll, ll>;
const ll INF = 2e18;

// dense matrix over T, which needs +, * and ==: Matrix<mint> (ModInt from modint.cpp) for a modulus, Matrix<ll> or
// Matrix<double> otherwise. zero and one are T(0) and T(1); for a (min, +) matrix use MinPlus below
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

// number type for Matrix where + means min and * means +, so that Matrix<MinPlus>::pow(k) gives the cheapest walks with
// exactly k edges. Start from Matrix<MinPlus> a(n, n), which has no edges (all INF), and set a[u][v] to the weight of
// each edge u -> v (the smallest one if there are several); weights may be negative
// for the most expensive walks, swap min for max and INF for -INF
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

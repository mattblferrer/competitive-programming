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

void solve() {
    ll n;
    cin >> n;
    string s;
    cin >> s;
    vector<int> curr(n);
    int ones = 0;
    for (int i = 0; i < n; i++) {
        curr[i] = (s[i] == '1');
        if (curr[i]) ones++;
    }
    Fenwick fen(curr);
    int max_window = 0;
    for (int i = 0; i < n - ones + 1; i++) {
        max_window = max(max_window, fen.sum(i, i + ones));
    }
    cout << ones - max_window;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

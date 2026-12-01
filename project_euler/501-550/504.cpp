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

// 2D point / vector over T: Point (long double) for everything below, PointI (ll) for the exact integer functions
// (lattice_*, delaunay_edges, TriangleCounter); dot, cross and norm work on both and stay exact on PointI
//   +, -, * scalar, / scalar   vector arithmetic, O(1)
//   ==, <                      exact comparisons (< is by x, then y), O(1)
// memory: 2 T: 32 bytes for Point, 16 for PointI
template <class T>
struct PointT {
    T x, y;
    PointT(T x = 0, T y = 0): x(x), y(y) {}
    PointT operator+(const PointT &o) const { return {x + o.x, y + o.y}; }
    PointT operator-(const PointT &o) const { return {x - o.x, y - o.y}; }
    PointT operator*(T k) const { return {x * k, y * k}; }
    PointT operator/(T k) const { return {x / k, y / k}; }
    bool operator==(const PointT &o) const { return x == o.x && y == o.y; }
    bool operator<(const PointT &o) const { return x != o.x ? x < o.x : y < o.y; }
};
using Point = PointT<ld>;
using PointI = PointT<ll>;

// cross product, O(1)
template <class T>
T cross(PointT<T> a, PointT<T> b) { return a.x * b.y - a.y * b.x; }

// number of lattice points on the boundary of a polygon with integer vertices, O(n log C)
ll lattice_boundary(const vector<PointI> &p) {
    ll ans = 0;
    for (int i = 0, n = p.size(), j = n - 1; i < n; j = i++) ans += gcd(llabs(p[i].x - p[j].x), llabs(p[i].y - p[j].y));
    return ans;
}

// number of lattice points strictly inside a polygon with integer vertices (Pick's theorem), O(n log C)
ll lattice_interior(const vector<PointI> &p) {
    ll area2 = 0;
    for (int i = 0, n = p.size(), j = n - 1; i < n; j = i++) area2 += cross(p[j], p[i]);
    return (llabs(area2) - lattice_boundary(p) + 2) / 2;
}

// true if x is a perfect square, O(1)
bool is_square(ll x) {
    static const ull M = [] {
        ull m = 0;
        for (int i = 0; i < 64; i++) m |= 1ULL << (63 - (i * i) % 64);
        return m;
        }();  // bit 63 - r is set iff r is a square mod 64
    if (x < 0) return false;
    if (x == 0) return true;
    if (!((M << (x & 63)) >> 63)) return false;
    int c = __builtin_ctzll(x);
    if (c & 1) return false;
    x >>= c;
    if ((x & 7) != 1) return false;
    ll r = llroundl(sqrtl(x));
    return (ull)r * r == (ull)x;
}

void solve() {
    ll ans = 0, m = 100;
    for (ll a = 1; a <= m; a++) {
        cout << "checked a: " << a << "\n";
        for (ll b = 1; b <= m; b++) {
            for (ll c = 1; c <= m; c++) {
                for (ll d = 1; d <= m; d++) {
                    vector<PointI> pts = {{a, 0},{0, b},{-c, 0},{0, -d}};
                    if (is_square(lattice_interior(pts))) ans++;
                }
            }
        }
    }
    cout << ans << "\n";
}

int main() {
    cout << fixed << setprecision(20);

    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

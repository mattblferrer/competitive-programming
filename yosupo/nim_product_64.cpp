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

// product of two nimbers below 2^64: in a product of two games (Tartan theorem), a position (x, y) has Grundy value
// nim_mul(g1(x), g2(y)); xor is the addition, and together they form a field, so a^(2^64 - 2) is the inverse of a
// splits a and b into halves of k bits (Karatsuba) with F = 2^k: F * F = F ^ (F / 2); the products of 8-bit numbers are
// kept in a table (64 KB, filled on demand)
ull nim_mul(ull a, ull b, int k = 32) {
    if (a <= 1 || b <= 1) return a * b;
    static unsigned char memo[256][256];
    if (k == 4 && memo[a][b]) return memo[a][b];
    ull mask = (1ULL << k) - 1, a1 = a >> k, a0 = a & mask, b1 = b >> k, b0 = b & mask;
    ull lo = nim_mul(a0, b0, k / 2), hi = nim_mul(a1, b1, k / 2), mid = nim_mul(a0 ^ a1, b0 ^ b1, k / 2);
    ull res = (mid ^ lo) << k | (lo ^ nim_mul(hi, 1ULL << (k - 1), k / 2));
    if (k == 4) memo[a][b] = res;
    return res;
}

void solve() {
    ull a, b;
    cin >> a >> b;
    cout << nim_mul(a, b) << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(20);

    int t = 1;
    cin >> t;  // comment out for single test
    while (t--) solve();
}

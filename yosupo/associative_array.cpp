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

// hash for unordered_map / unordered_set that anti-hash tests can't target, since the seed changes on every run
// works for integer keys and pairs of integers
//   splitmix64(x)    mixes the bits of x, O(1)
//   operator()(x)    hash of an integer, O(1)
//   operator()(p)    hash of a pair of integers, O(1)
// memory: none (stateless; one static seed)
struct SafeHash {
    static ull splitmix64(ull x) {
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }

    static ull seed() {
        static const ull s = chrono::steady_clock::now().time_since_epoch().count();
        return s;
    }

    size_t operator()(ull x) const { return splitmix64(x + seed()); }

    size_t operator()(const pll &p) const {
        return splitmix64(splitmix64(p.first + seed()) ^ (p.second + 0x9e3779b97f4a7c15));
    }
};

template <class K, class V>
using SafeMap = unordered_map<K, V, SafeHash>;

template <class K>
using SafeSet = unordered_set<K, SafeHash>;

// open-addressing hash map using SafeHash (gp_hash_table from pb_ds), several times faster than SafeMap
// m[k], m.find(k) != m.end(), m.erase(k), m.size() and loops work as in unordered_map, but there is no count() or
// reserve(), and inserting can move the elements, so don't keep references or iterators
// memory: 2-4 slots of about sizeof(pair<K, V>) + 8 bytes per element (48-96 bytes for ll to ll, SafeMap takes 48),
//         up to 8 slots after many erases
#include <ext/pb_ds/assoc_container.hpp>
template <class K, class V>
using FastMap = __gnu_pbds::gp_hash_table<K, V, SafeHash>;

void solve() {
    ll q;
    cin >> q;
    FastMap<ll, ll> a;
    for (ll i = 0; i < q; i++) {
        ll type;
        cin >> type;
        if (type == 0) {
            ll k, v;
            cin >> k >> v;
            a[k] = v;
        }
        if (type == 1) {
            ll k;
            cin >> k;
            cout << a[k] << "\n";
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

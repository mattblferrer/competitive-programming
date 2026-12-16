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

// disjoint set union with path compression and union by size
//   DSU(n)        n singleton sets {0}, ..., {n - 1}, O(n)
//   find(a)       representative of a's set, O(alpha(n)) amortized
//   unite(a, b)   merge the sets of a and b; false if already in the same set, O(alpha(n))
//   same(a, b)    whether a and b are in the same set, O(alpha(n))
//   size(a)       number of elements in a's set, O(alpha(n))
//   comps         current number of sets
// memory: 2n ints (8n bytes)
struct DSU {
    vector<int> parent, sz;
    int comps;

    DSU(int n): parent(n), sz(n, 1), comps(n) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int a) {
        if (parent[a] == a) return a;
        return parent[a] = find(parent[a]);
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        comps--;
        return true;
    }

    bool same(int a, int b) { return find(a) == find(b); }
    int size(int a) { return sz[find(a)]; }
};

// Sieve of Eratosthenes: is_prime[i] for 0 <= i <= n, O(n log log n)
vector<bool> sieve(int n) {
    vector<bool> is_prime(n + 1, true);
    is_prime[0] = false;
    if (n >= 1) is_prime[1] = false;
    for (ll i = 2; i * i <= n; i++)
        if (is_prime[i])
            for (ll j = i * i; j <= n; j += i) is_prime[j] = false;
    return is_prime;
}

ll n = 1e7;
vector<bool> seen(n + 1), is_prime(n + 1);
DSU dsu(n + 1);

void solve() {
    is_prime = sieve(n + 1);
    ll prog = 0;  // progress

    map<ll, ll> pq;
    pq[2] = 2;
    while (!pq.empty()) {
        ll k = pq.begin()->first;
        ll mx = pq.begin()->second;
        pq.erase(pq.begin());

        if (!is_prime[k]) continue;
        if (seen[k]) continue;
        if (k > mx) dsu.unite(k, mx);
        mx = max(mx, k);
        seen[k] = true;

        if (k > prog) {
            cout << "progress: " << prog << "\n";
            prog += 10'000;
        }

        string to_str = to_string(k);
        for (ll i = 0; i < to_str.size(); i++) {
            for (char d = '0'; d <= '9'; d++) {
                string next = to_str.substr(0, i) + d +
                    to_str.substr(i + 1, to_str.size() - i - 1);
                if (stoll(next) <= n) pq[stoll(next)] = mx;
            }
        }
        for (char d = '1'; d <= '9'; d++) {
            if (stoll(d + to_str) <= n) pq[stoll(d + to_str)] = mx;
        }
    }

    ll ans = 0;
    for (ll i = 0; i <= n; i++) {
        if ((is_prime[i]) && (!dsu.same(2, i))) {
            ans += i;
        }
    }
    cout << ans << "\n";
}

int main() {
    int t = 1;
    // cin >> t;  // comment out for single test
    while (t--) solve();
}

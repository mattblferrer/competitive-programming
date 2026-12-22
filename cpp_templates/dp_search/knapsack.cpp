// Contents
//   subset_sums        bitset of the sums [0, N) reachable by subsets of w (bitset knapsack), O(N sqrt(N) / 64)
//   k_subset_sums      the k smallest subset sums of a, with multiplicity, O(n log n + k log k)
//   k_pair_sums        the k smallest sums a[i] + b[j], with multiplicity, O(n log n + m log m + k log n)
//   bounded_knapsack   best value with weight at most j for every j <= W, item i used up to c[i] times, O(n W)

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pll = pair<ll, ll>;

// subset sums with a bitset: b[s] = 1 if some of the weights w (each used at most once) add up to s, for 0 <= s < N
//   subset_sums<N>(w)    N is a compile-time constant, above the largest sum needed (weights >= N are ignored)
// O(min(n, sqrt(sum w)) * N / 64) after O(n + N): each distinct weight costs one or two bitset shifts, because 3 or
// more copies of x are replaced by 1 or 2 copies of x and copies of 2x, which reach the same sums
template <int N>
bitset<N> subset_sums(const vector<int> &w) {
    vector<int> cnt(N);
    for (int x : w) if (x < N) cnt[x]++;
    bitset<N> b;
    b[0] = 1;
    for (int x = 1; x < N; x++) {
        if (cnt[x] > 2) {
            int pairs = (cnt[x] - 1) / 2;
            cnt[x] -= 2 * pairs;
            if (2 * x < N) cnt[2 * x] += pairs;
        }
        for (int k = 0; k < cnt[x]; k++) b |= b << x;
    }
    return b;
}

// the k smallest subset sums of a in increasing order (all 2^n of them if k is larger), O(n log n + k log k)
// the empty subset counts (sum 0), different subsets with the same sum are all listed, and a can have negative values
// for the k largest sums, negate a and then negate the results
// how it works: flipping the choice of each negative element reduces to |a|, sorted; a subset with largest index i then
// has two successors, both at least as large: add element i + 1, or replace element i by i + 1
vector<ll> k_subset_sums(vector<ll> a, ll k) {
    ll base = 0;
    for (ll &x : a) if (x < 0) base += x, x = -x;
    sort(a.begin(), a.end());
    vector<ll> res;
    if (k > 0) res.push_back(base);
    priority_queue<pll, vector<pll>, greater<pll>> pq;  // {sum, largest index used}
    if (!a.empty()) pq.push({base + a[0], 0});
    while ((ll)res.size() < k && !pq.empty()) {
        auto [s, i] = pq.top();
        pq.pop();
        res.push_back(s);
        if (i + 1 == (ll)a.size()) continue;
        pq.push({s + a[i + 1], i + 1});
        pq.push({s + a[i + 1] - a[i], i + 1});
    }
    return res;
}

// the k smallest sums a[i] + b[j] in nondecreasing order (all n * m of them if k is larger), with multiplicity,
// O(n log n + m log m + k log n); for the largest sums, negate a, b and the results
// for the k smallest sums of one element from each of several lists, fold the lists with it, keeping k sums each time
vector<ll> k_pair_sums(vector<ll> a, vector<ll> b, ll k) {
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    vector<ll> res;
    priority_queue<array<ll, 3>, vector<array<ll, 3>>, greater<array<ll, 3>>> pq;  // {a[i] + b[j], i, j}
    if (!a.empty() && !b.empty()) pq.push({a[0] + b[0], 0, 0});
    while ((ll)res.size() < k && !pq.empty()) {
        auto [s, i, j] = pq.top();
        pq.pop();
        res.push_back(s);
        if (j == 0 && i + 1 < (ll)a.size()) pq.push({a[i + 1] + b[0], i + 1, 0});
        if (j + 1 < (ll)b.size()) pq.push({a[i] + b[j + 1], i, j + 1});
    }
    return res;
}

// bounded knapsack: returns dp, where dp[j] = the best total value with total weight at most j, for every j in [0, W]
// item i has weight w[i] >= 1 and value v[i] and can be used up to c[i] times (set c[i] = W for "no limit"), O(n W)
// for weight EXACTLY j, start dp at -INF except dp[0] = 0 and skip -INF entries
// how it works: for each item, the weights j = r, r + w, r + 2w, ... with the same remainder r form a line; writing j =
// r + k w, new[j] = max over k - c <= k' <= k of old[r + k' w] - k' v, plus k v: a sliding window max (monotone deque)
vector<ll> bounded_knapsack(const vector<int> &w, const vector<ll> &v, const vector<ll> &c, int W) {
    vector<ll> dp(W + 1, 0), nd(W + 1);
    vector<pll> dq(W + 1);  // {k', old[r + k' w] - k' v}, decreasing in value
    for (size_t i = 0; i < w.size(); i++) {
        for (int r = 0; r < w[i] && r <= W; r++) {
            int head = 0, tail = 0;
            for (ll k = 0, j = r; j <= W; k++, j += w[i]) {
                ll val = dp[j] - k * v[i];
                while (tail > head && dq[tail - 1].second <= val) tail--;
                dq[tail++] = {k, val};
                while (dq[head].first < k - c[i]) head++;
                nd[j] = dq[head].second + k * v[i];
            }
        }
        swap(dp, nd);
    }
    return dp;
}

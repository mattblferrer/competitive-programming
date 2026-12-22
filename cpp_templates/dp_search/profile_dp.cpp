// Contents
//   profile_dp_simple  copy-and-edit grid DP for TILINGS: ways to cover the free cells with dominoes, mod MOD,
//                      O(n m 2^m)
//   profile_dp_pick    copy-and-edit grid DP for PICKING cells: ways to pick free cells, no two side by side, mod MOD,
//                      O(n m 2^m)

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pll = pair<ll, ll>;
const ll MOD = 1'000'000'007;

// copy-and-edit profile DP for tilings: the number of ways to cover every free cell ('.') of the grid g with dominoes
// (1 x 2 pieces, either way up), where '#' cells must stay empty, mod MOD
// O(n m 2^m) for n rows of m cells, so put the smaller side as m; adapt the EDIT lines (see _dp_search_docs.md)
// at cell (i, j), bit k of the mask = "already covered by an earlier domino", for the cell in column k of row i if
// k >= j, and of row i + 1 if k < j
ll profile_dp_simple(const vector<string> &g) {
    int n = g.size(), m = n ? g[0].size() : 0;
    vector<ll> dp(1 << m), nd(1 << m);  // dp before the current cell, dp after it
    dp[0] = 1;  // before the first cell nothing is covered
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            fill(nd.begin(), nd.end(), 0);
            for (int mask = 0; mask < 1 << m; mask++) {
                if (!dp[mask]) continue;
                ll ways = dp[mask];
                auto add = [&](int new_mask) { nd[new_mask] = (nd[new_mask] + ways) % MOD; };
                bool covered = mask >> j & 1;  // is (i, j) already covered?
                bool right_free = j + 1 < m && g[i][j + 1] == '.' && !(mask >> (j + 1) & 1);
                bool below_free = i + 1 < n && g[i + 1][j] == '.';
                int rest = mask & ~(1 << j);
                if (g[i][j] == '#' || covered) {
                    add(rest);  // EDIT: nothing to place here (a '#' is never covered, since no piece is put on it)
                } else {
                    if (below_free) add(rest | 1 << j);  // EDIT: vertical domino, covers the cell below
                    if (right_free) add(rest | 1 << (j + 1));  // EDIT: horizontal domino, covers the cell to the right
                }
            }
            swap(dp, nd);
        }
    }
    return dp[0];  // after the last cell, nothing may stick out below the grid
}

// copy-and-edit profile DP for picking cells: the number of ways to pick some free cells ('.') of the grid g so that no
// two picked cells share a side, mod MOD ('#' cells can't be picked, and picking nothing counts as one way)
// O(n m 2^m) for n rows of m cells, so put the smaller side as m; adapt the EDIT lines (see _dp_search_docs.md)
// at cell (i, j), bit k of the mask = "this cell was picked", for the cell in column k of row i - 1 if k >= j, and of
// row i if k < j
ll profile_dp_pick(const vector<string> &g) {
    int n = g.size(), m = n ? g[0].size() : 0;
    vector<ll> dp(1 << m), nd(1 << m);  // dp before the current cell, dp after it
    dp[0] = 1;  // before the first cell nothing is picked
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            fill(nd.begin(), nd.end(), 0);
            for (int mask = 0; mask < 1 << m; mask++) {
                if (!dp[mask]) continue;
                ll ways = dp[mask];
                auto add = [&](int new_mask) { nd[new_mask] = (nd[new_mask] + ways) % MOD; };
                bool up = mask >> j & 1;  // was (i - 1, j) picked?
                bool left = j > 0 && (mask >> (j - 1) & 1);  // was (i, j - 1) picked?
                int rest = mask & ~(1 << j);
                add(rest);  // EDIT: skip (i, j)
                if (g[i][j] == '.' && !up && !left) add(rest | 1 << j);  // EDIT: pick (i, j)
            }
            swap(dp, nd);
        }
    }
    ll res = 0;
    for (ll ways : dp) res = (res + ways) % MOD;  // the last row may look like anything
    return res;
}

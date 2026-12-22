// Contents
//   digit_dp_simple  copy-and-edit digit DP: how many x in [0, n] have digit sum divisible by K, O(len * K * 10)
//   digits_of        digits of a number (or of a decimal string), most significant first, empty for 0
//   digit_dp         count the x in [0, n] whose digits follow a rule, or add up a value over them; you pass the rule

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pll = pair<ll, ll>;

// copy-and-edit digit DP: how many x in [0, n] have digit sum divisible by K, O(len * K * 10), len = digits of n
// a range [l, r] is digit_dp_simple(r) - digit_dp_simple(l - 1); adapt the EDIT lines (see _dp_search_docs.md)
// go(pos, sum, tight, started) = in how many good ways can we fill in the digits from position pos to the end?
//   sum       the state: what we remember about the digits so far, here their sum mod K
//   tight     true while all digits so far equal those of n, so the next digit can be at most s[pos]
//   started   true once a nonzero digit was placed; before that we are only placing leading zeros
ll digit_dp_simple(ll n, int K) {
    if (n < 0) return 0;  // happens for the range [0, r]
    string s = to_string(n);
    int len = s.size();
    vector<vector<ll>> memo(len, vector<ll>(K, -1));  // EDIT 1: memo[pos][state], K = number of different states
    auto go = [&](auto &self, int pos, int sum, bool tight, bool started) -> ll {
        if (pos == len) return sum == 0;  // EDIT 2: x is finished, does it count? (1 or 0)
        bool memoize = !tight && started;  // the other calls happen only once per position
        if (memoize && memo[pos][sum] != -1) return memo[pos][sum];
        ll res = 0;
        int hi = tight ? s[pos] - '0' : 9;
        for (int d = 0; d <= hi; d++) {
            // EDIT 3: to forbid placing d here, write: if (...) continue;
            int nsum = (sum + d) % K;  // EDIT 4: the state after placing d
            res += self(self, pos + 1, nsum, tight && d == hi, started || d > 0);
        }
        if (memoize) memo[pos][sum] = res;
        return res;
    };
    return go(go, 0, 0, true, false);  // the second 0 is the state before any digit
}

// digits of n >= 0 in the given base, most significant first; 0 has no digits (an empty list), O(log n)
vector<int> digits_of(ll n, int base = 10) {
    vector<int> d;
    for (; n > 0; n /= base) d.push_back(n % base);
    return vector<int>(d.rbegin(), d.rend());
}

// the same for a decimal string, when n is too large for ll
vector<int> digits_of(const string &n) {
    vector<int> d;
    for (char c : n) if (c != '0' || !d.empty()) d.push_back(c - '0');  // skips leading zeros
    return d;
}

// digit DP: the sum of value(state) over every x in [0, n]; examples in _dp_search_docs.md
//   digit_dp(n, start, step, value)         n is an ll in base 10 (the result is 0 if n < 0)
//   digit_dp(n, start, step, value, base)   the same, reading the digits of x in another base
//   digit_dp(digits_of(s), ...)             n is a string s, for huge n
//   digit_dp<mint>(...)                     the result is a ModInt instead of an ll, for answers mod a prime
// start        the state before any digit; its type is any type with <, e.g. int, pair, vector
// step(s, d)   the state after reading digit d in state s, or nullopt to drop every x that starts like this
// value(s)     what a finished x with state s adds to the result: 1 or 0 to count, or any number
// digits come most significant first without leading zeros (x = 0 has none, so it adds value(start))
// suffixes(r, s) adds up all ways to append r free digits to state s, O(digits * states * base * log)
template <class T = ll, class S, class Step, class Value>
T digit_dp(const vector<int> &dig, S start, Step step, Value value, int base = 10) {
    int len = dig.size();
    vector<map<S, T>> memo(len + 1);
    auto suffixes = [&](auto &self, int r, const S &s) -> T {
        if (r == 0) return value(s);
        auto it = memo[r].find(s);
        if (it != memo[r].end()) return it->second;
        T res = 0;
        for (int d = 0; d < base; d++) if (optional<S> t = step(s, d)) res += self(self, r - 1, *t);
        return memo[r][s] = res;
    };
    T ans = value(start);  // x = 0
    for (int l = 1; l < len; l++) {  // x with fewer digits than n: a nonzero first digit, then anything
        for (int d = 1; d < base; d++) if (optional<S> t = step(start, d)) ans += suffixes(suffixes, l - 1, *t);
    }
    optional<S> cur = start;  // the state after the first i digits of n
    for (int i = 0; i < len && cur; i++) {  // x equal to n before position i and smaller at i
        for (int d = i == 0; d < dig[i]; d++) {
            if (optional<S> t = step(*cur, d)) ans += suffixes(suffixes, len - 1 - i, *t);
        }
        cur = step(*cur, dig[i]);
    }
    if (len && cur) ans += value(*cur);  // x = n
    return ans;
}

template <class T = ll, class S, class Step, class Value>
T digit_dp(ll n, S start, Step step, Value value, int base = 10) {
    return n < 0 ? T(0) : digit_dp<T>(digits_of(n, base), start, step, value, base);
}

// Contents
//   prefix_function       prefix function, O(n)
//   kmp                   start indices of all occurrences of f in s, O(|s| + |f|)
//   min_rotation          start of the lexicographically smallest rotation, O(n)
//   z_function            Z function, O(n): z[i] = length of the longest common prefix of s and s[i..]; z[0] = n
//   Trie                  trie over sequences of any comparable type, L = sequence length
//   PersistentXorTrie     persistent binary trie
//   XorTrie               binary trie over a multiset: insert, erase, min and max xor
// the automata (SubseqAutomaton, AhoCorasick, Eertree, SuffixAutomaton) take the alphabet as template arguments
// <ALPHA, BASE>, the characters BASE, BASE + 1, ..., BASE + ALPHA - 1: lowercase letters <26, 'a'> by default, e.g.
// <2, '0'> for bits
//   SuffixArray           suffix array and LCP array
//   SuffixLcp             longest common prefix of any two suffixes in O(1), from SuffixArray and a SparseTable
//   longest_common_substring  {i, j, len}: a longest common substring s.substr(i, len) == t.substr(j, len), O(n log n)
//   lcs                   longest common subsequence of two sequences, as pairs of matched indices, O(nm)
//   lcs_length            length of the longest common subsequence with bitsets, O(nm / 64)
//   SubseqAutomaton       next occurrence table: subsequence tests, number of distinct subsequences and the k-th one
//   AhoCorasick           Aho-Corasick automaton: KMP for many patterns, total and per-pattern occurrence counts
//   Eertree               palindromic tree (eertree)
//   RollingHash           polynomial rolling hash mod 2^61 - 1 with a random base
//   RollingHash2D         hash of any subrectangle of a grid, uses RollingHash above
//   manacher              Manacher's algorithm, O(n); returns {d1, d2}
//   SuffixAutomaton       suffix automaton
//   lyndon_factorization  Lyndon factorization (Duval): boundaries of the factors,
//                         which are nonincreasing Lyndon words, O(n)
//   runs                  all runs {p, l, r}: maximal s[l, r) with smallest period p and r - l >= 2p, O(n log n)

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pll = pair<ll, ll>;
using ull = unsigned long long;
using u128 = unsigned __int128;
const ll INF = 2e18;

// prefix function, O(n): pi[i] = length of the longest proper prefix of s[0..i] that is also a suffix
vector<int> prefix_function(const string &s) {
    int n = s.size();
    vector<int> pi(n);
    for (int i = 1; i < n; i++) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) j++;
        pi[i] = j;
    }
    return pi;
}

// start indices of all occurrences of f in s, O(|s| + |f|)
vector<int> kmp(const string &s, const string &f) {
    if (f.empty()) return {};
    int m = f.size();
    vector<int> pi = prefix_function(f + '\0' + s), ans;  // '\0' must not appear in f
    for (int i = 2 * m; i < (int)pi.size(); i++) {
        if (pi[i] == m) ans.push_back(i - 2 * m);
    }
    return ans;
}

// start of the lexicographically smallest rotation of s (the smallest such start if several), O(n)
// i and j are the best two candidate starts; comparing their rotations up to the first difference at offset k rules
// out the worse one and the k starts after it, since each of those loses to a start after the better one
int min_rotation(const string &s) {
    int n = s.size(), i = 0, j = 1, k = 0;
    while (i < n && j < n && k < n) {
        char a = s[(i + k) % n], b = s[(j + k) % n];
        if (a == b) {
            k++;
            continue;
        }
        (a > b ? i : j) += k + 1;
        if (i == j) j++;
        k = 0;
    }
    return min(i, j);
}

// Z function, O(n): z[i] = length of the longest common prefix of s and s[i..]; z[0] = n
vector<int> z_function(const string &s) {
    int n = s.size();
    vector<int> z(n, 0);
    if (n) z[0] = n;
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        if (i < r) z[i] = min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) l = i, r = i + z[i];
    }
    return z;
}

// trie over sequences of any comparable type, L = sequence length
//   insert(s)           add the sequence s, O(L log alphabet)
//   count_matches(s)    number of inserted sequences equal to s, O(L log alphabet)
//   count_prefixes(s)   number of inserted sequences with prefix s, O(L log alphabet)
// memory: one node per distinct prefix: a map<T, int> (about 48 bytes per child) and 2 ints
template <class S>
struct Trie {
    using T = typename S::value_type;
    struct Node {
        map<T, int> next;
        int prefixes = 0, words = 0;
    };
    vector<Node> t;

    Trie(): t(1) {}

    void insert(const S &s) {
        int cur = 0;
        t[cur].prefixes++;
        for (const T &c : s) {
            auto it = t[cur].next.find(c);
            int nx;
            if (it == t[cur].next.end()) {
                nx = t.size();
                t[cur].next[c] = nx;
                t.emplace_back();
            } else {
                nx = it->second;
            }
            cur = nx;
            t[cur].prefixes++;
        }
        t[cur].words++;
    }

    int find_node(const S &s) const {
        int cur = 0;
        for (const T &c : s) {
            auto it = t[cur].next.find(c);
            if (it == t[cur].next.end()) return -1;
            cur = it->second;
        }
        return cur;
    }

    int count_matches(const S &s) const {
        int v = find_node(s);
        return v == -1 ? 0 : t[v].words;
    }

    int count_prefixes(const S &s) const {
        int v = find_node(s);
        return v == -1 ? 0 : t[v].prefixes;
    }
};

// persistent binary trie: max xor against a range of an append-only array of values in [0, 2^BITS)
//   insert(x)          append x, O(BITS)
//   max_xor(l, r, x)   largest x ^ a[i] over i in [l, r); requires l < r, O(BITS)
// memory: BITS + 1 nodes of 12 bytes per insert, and 4 bytes per version
template <int BITS = 30>
struct PersistentXorTrie {
    struct Node { int ch[2], cnt; };
    vector<Node> t;  // t[0] is the empty node
    vector<int> roots;

    PersistentXorTrie(): t(1, Node{{0, 0}, 0}), roots(1, 0) {}

    void insert(int x) {
        int prev = roots.back();
        t.push_back(t[prev]);
        int cur = t.size() - 1;
        roots.push_back(cur);
        t[cur].cnt++;
        for (int i = BITS - 1; i >= 0; i--) {
            int b = x >> i & 1;
            prev = t[prev].ch[b];
            t.push_back(t[prev]);
            int nx = t.size() - 1;
            t[cur].ch[b] = nx;
            t[nx].cnt++;
            cur = nx;
        }
    }

    int max_xor(int l, int r, int x) const {
        int a = roots[l], b = roots[r], res = 0;
        for (int i = BITS - 1; i >= 0; i--) {
            int want = (x >> i & 1) ^ 1;
            if (t[t[b].ch[want]].cnt - t[t[a].ch[want]].cnt > 0) res |= 1 << i;
            else want ^= 1;
            a = t[a].ch[want];
            b = t[b].ch[want];
        }
        return res;
    }
};

// binary trie over a multiset of values in [0, 2^BITS), BITS <= 62
//   insert(x)    add one copy of x, O(BITS)
//   erase(x)     remove one copy of x; x must be present, O(BITS)
//   count(x)     number of copies of x, O(BITS)
//   min_xor(x)   smallest x ^ a over the values a; requires a nonempty multiset, O(BITS)
//   max_xor(x)   largest x ^ a over the values a; requires a nonempty multiset, O(BITS)
// memory: at most BITS new 12-byte nodes per insert (none if the path exists); erase frees nothing
template <int BITS = 30>
struct XorTrie {
    vector<array<int, 3>> t{{0, 0, 0}};  // {child 0, child 1, count}; node 0 is the root

    void add(ll x, int d) {
        assert(d > 0 || count(x) > 0);  // erase needs x present
        int v = 0;
        t[0][2] += d;
        for (int i = BITS - 1; i >= 0; i--) {
            int b = x >> i & 1;
            if (!t[v][b]) {
                t[v][b] = t.size();
                t.push_back({0, 0, 0});
            }
            v = t[v][b];
            t[v][2] += d;
        }
    }

    void insert(ll x) { add(x, 1); }

    void erase(ll x) { add(x, -1); }

    int count(ll x) const {
        int v = 0;
        for (int i = BITS - 1; i >= 0 && v != -1; i--) v = t[v][x >> i & 1] ? t[v][x >> i & 1] : -1;
        return v == -1 ? 0 : t[v][2];
    }

    ll walk(ll x, int flip) const {  // greedy from the top bit: flip = 0 keeps x's bits (min), 1 flips them (max)
        int v = 0;
        ll res = 0;
        for (int i = BITS - 1; i >= 0; i--) {
            int b = (x >> i & 1) ^ flip;
            if (!t[v][b] || !t[t[v][b]][2]) b ^= 1;
            res |= (ll)(b ^ (x >> i & 1)) << i;
            v = t[v][b];
        }
        return res;
    }

    ll min_xor(ll x) const { return walk(x, 0); }

    ll max_xor(ll x) const { return walk(x, 1); }
};

// suffix array and LCP array
//   SuffixArray(s)   sa[i] = start of the i-th smallest suffix, rank = inverse of sa,
//                    lcp[i] = longest common prefix of suffixes sa[i] and sa[i + 1], O(n log n)
//   count(p)         number of occurrences of p in s, O(|p| log n)
// memory: the string and 3 int arrays (sa, rank, lcp): about 13n bytes; building uses about 20n more
struct SuffixArray {
    string s;
    int n;
    vector<int> sa, rank, lcp;

    SuffixArray(const string &str): s(str), n(str.size()) {
        string t = s + char(0);  // the sentinel sorts before every other character
        int m = n + 1, classes = 1;
        vector<int> p(m), c(m), np(m), nc(m), cnt(max(m, 256) + 1, 0);
        for (int i = 0; i < m; i++) cnt[(unsigned char)t[i]]++;
        for (int i = 1; i < 256; i++) cnt[i] += cnt[i - 1];
        for (int i = m - 1; i >= 0; i--) p[--cnt[(unsigned char)t[i]]] = i;
        c[p[0]] = 0;
        for (int i = 1; i < m; i++) {
            if (t[p[i]] != t[p[i - 1]]) classes++;
            c[p[i]] = classes - 1;
        }
        for (int h = 0; (1 << h) < m; h++) {
            for (int i = 0; i < m; i++) np[i] = (p[i] - (1 << h) + m) % m;
            fill(cnt.begin(), cnt.begin() + classes, 0);
            for (int i = 0; i < m; i++) cnt[c[np[i]]]++;
            for (int i = 1; i < classes; i++) cnt[i] += cnt[i - 1];
            for (int i = m - 1; i >= 0; i--) p[--cnt[c[np[i]]]] = np[i];
            nc[p[0]] = 0;
            classes = 1;
            for (int i = 1; i < m; i++) {
                pair<int, int> cur = {c[p[i]], c[(p[i] + (1 << h)) % m]};
                pair<int, int> prev = {c[p[i - 1]], c[(p[i - 1] + (1 << h)) % m]};
                if (cur != prev) classes++;
                nc[p[i]] = classes - 1;
            }
            c.swap(nc);
        }
        sa.assign(p.begin() + 1, p.end());  // drop the sentinel
        rank.assign(n, 0);
        for (int i = 0; i < n; i++) rank[sa[i]] = i;
        lcp.assign(max(n - 1, 0), 0);
        for (int i = 0, k = 0; i < n; i++) {
            if (rank[i] == n - 1) {
                k = 0;
                continue;
            }
            int j = sa[rank[i] + 1];
            while (i + k < n && j + k < n && s[i + k] == s[j + k]) k++;
            lcp[rank[i]] = k;
            if (k) k--;
        }
    }

    int count(const string &q) const {
        int m = q.size();
        int lo = partition_point(sa.begin(), sa.end(), [&](int i) { return s.compare(i, m, q) < 0; }) - sa.begin();
        int hi = partition_point(sa.begin(), sa.end(), [&](int i) { return s.compare(i, m, q) <= 0; }) - sa.begin();
        return hi - lo;
    }
};

// longest common prefix of the suffixes starting at i and j, in O(1) per query after O(n log n)
//   SuffixLcp L(sa)   range-min table over sa.lcp, O(n log n)
//   L.lcp(i, j)       length of the longest common prefix of s[i..] and s[j..], O(1)
// memory: about (n - 1)(floor(log2 n) + 1) ints (a sparse table over lcp)
// NEEDS: SparseTable (data_structures/sparse_table.cpp)
template <class S> struct SparseTable;
struct LcpMin {
    using T = int;
    static T op(T a, T b) { return min(a, b); }
};
template <class M = LcpMin>  // a template only so that this compiles without SparseTable pasted yet
struct SuffixLcp {
    const SuffixArray &sa;
    SparseTable<M> st;

    SuffixLcp(const SuffixArray &sa): sa(sa), st(sa.lcp) {}

    int lcp(int i, int j) const {
        if (i == j) return sa.n - i;
        int a = sa.rank[i], b = sa.rank[j];
        if (a > b) swap(a, b);
        return st.query(a, b);  // lcp[k] is for the neighbours sa[k], sa[k + 1]
    }
};

// longest common substring of s and t, using SuffixArray above: {i, j, len} with s.substr(i, len) == t.substr(j, len)
// (len = 0 if there is none); the best pair is adjacent in the suffix array of s + char(1) + t, so s and t must not
// contain char(0) or char(1), O((|s| + |t|) log(|s| + |t|))
array<int, 3> longest_common_substring(const string &s, const string &t) {
    int n = s.size();
    SuffixArray sa(s + char(1) + t);
    array<int, 3> best{0, 0, 0};
    for (int k = 0; k + 1 < (int)sa.sa.size(); k++) {
        int x = sa.sa[k], y = sa.sa[k + 1];
        if ((x < n) != (y < n) && sa.lcp[k] > best[2]) best = {min(x, y), max(x, y) - n - 1, sa.lcp[k]};
    }
    return best;
}

// longest common subsequence of two sequences (strings, vectors, ...): the matched index pairs {i, j} with
// s[i] == t[j], increasing in both, O(nm) time and memory
template <class S>
vector<pair<int, int>> lcs(const S &s, const S &t) {
    int n = s.size(), m = t.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1));  // dp[i][j] = answer for the suffixes s[i..] and t[j..]
    for (int i = n - 1; i >= 0; i--) {
        for (int j = m - 1; j >= 0; j--) {
            dp[i][j] = s[i] == t[j] ? dp[i + 1][j + 1] + 1 : max(dp[i + 1][j], dp[i][j + 1]);
        }
    }
    vector<pair<int, int>> ans;
    for (int i = 0, j = 0; i < n && j < m;) {
        if (s[i] == t[j]) ans.push_back({i++, j++});
        else if (dp[i + 1][j] >= dp[i][j + 1]) i++;
        else j++;
    }
    return ans;
}

// length of the longest common subsequence of two sequences with bitsets, O(nm / 64 + (n + m) log alphabet) time and
// O(n * alphabet / 64) memory, so for a large alphabet (over ~1e4 values) prefer lis over the lists of positions
// bit i of v is 0 where the dp row (over prefixes of s) goes up from i to i + 1, so the zeros count the answer
template <class S>
int lcs_length(const S &s, const S &t) {
    int n = s.size(), W = (n + 63) / 64, ans = 0;
    map<typename S::value_type, vector<ull>> pos;  // pos[c] = bitset of the positions of c in s
    for (int i = 0; i < n; i++) {
        auto &p = pos[s[i]];
        p.resize(W);
        p[i >> 6] |= 1ULL << (i & 63);
    }
    vector<ull> v(W, ~0ULL);
    for (auto &c : t) {
        auto it = pos.find(c);
        if (it == pos.end()) continue;
        ull carry = 0;
        for (int w = 0; w < W; w++) {  // v = (v + (v & p)) | (v & ~p)
            ull x = v[w] & it->second[w];
            u128 sum = (u128)v[w] + x + carry;
            carry = sum >> 64;
            v[w] = (ull)sum | (v[w] ^ x);
        }
    }
    for (int i = 0; i < n; i++) ans += !(v[i >> 6] >> (i & 63) & 1);
    return ans;
}

// next occurrence table (subsequence automaton) of s; state i means that s[0..i) is used up, and matching greedily
// from state 0 reaches a different state path for each distinct subsequence; the alphabet is as in AhoCorasick
//   SubseqAutomaton(s)   build from s, O(n * ALPHA)
//   next(i, c)           state after matching c from state i: 1 + the first j >= i with s[j] == c, -1 if none, O(1)
//   match(t, i)          state after matching all of t from state i (default 0), -1 if t is not a subsequence of
//                        s[i..], O(|t|)
//   count()              number of distinct subsequences including the empty one, capped at INF, O(1)
//   kth(k)               k-th distinct subsequence in lexicographic order (0-indexed, the empty one is first), needs
//                        k < count() and k < INF, O(ALPHA * its length)
// memory: 4 ALPHA + 8 bytes per character
template <int ALPHA = 26, char BASE = 'a'>
struct SubseqAutomaton {
    vector<array<int, ALPHA>> nxt;
    vector<ll> cnt;  // cnt[i] = number of distinct subsequences of s[i..]

    SubseqAutomaton(const string &s): nxt(s.size() + 1), cnt(s.size() + 1, 1) {
        int n = s.size();
        nxt[n].fill(-1);
        for (int i = n - 1; i >= 0; i--) {
            nxt[i] = nxt[i + 1];
            nxt[i][s[i] - BASE] = i + 1;
            for (int j : nxt[i]) if (j != -1) cnt[i] = min(INF, cnt[i] + cnt[j]);
        }
    }

    int next(int i, char c) const { return nxt[i][c - BASE]; }

    int match(const string &t, int i = 0) const {
        for (char c : t) {
            i = next(i, c);
            if (i == -1) return -1;
        }
        return i;
    }

    ll count() const { return cnt[0]; }

    string kth(ll k) const {
        string res;
        for (int i = 0; k > 0;) {
            k--;  // skip the subsequence that stops here
            for (int c = 0; c < ALPHA; c++) {
                int j = nxt[i][c];
                if (j == -1) continue;
                if (k < cnt[j]) {
                    res += (char)(BASE + c);
                    i = j;
                    break;
                }
                k -= cnt[j];
            }
        }
        return res;
    }
};

// Aho-Corasick automaton: KMP for many patterns over the alphabet [BASE, BASE + ALPHA)
//   add(s)           add pattern s, returns its node (equal patterns share a node), O(|s|)
//   build()          compute the fail links; call exactly once, after all adds, O(nodes * ALPHA)
//   count(text)      total occurrences of all patterns in text, counted with multiplicity, O(|text|)
//   matches(text)    cnt[node] = occurrences in text of the string spelled by node, so pattern i (whose node add
//                    returned) occurs cnt[node_i] times, O(|text| + nodes)
// memory: 4 ALPHA + 20 bytes per node (next, fail, words, order), at most total pattern length + 1 nodes
template <int ALPHA = 26, char BASE = 'a'>
struct AhoCorasick {
    vector<array<int, ALPHA>> next;
    vector<int> fail, order;  // order = nodes in BFS order, so fail links point backwards
    vector<ll> words;

    AhoCorasick() { new_node(); }

    int new_node() {
        array<int, ALPHA> a;
        a.fill(-1);
        next.push_back(a);
        fail.push_back(0);
        words.push_back(0);
        return next.size() - 1;
    }

    int add(const string &s) {
        int v = 0;
        for (char ch : s) {
            int c = ch - BASE;
            if (next[v][c] == -1) {
                int u = new_node();
                next[v][c] = u;
            }
            v = next[v][c];
        }
        words[v]++;
        return v;
    }

    void build() {
        queue<int> q;
        order = {0};
        for (int c = 0; c < ALPHA; c++) {
            int &u = next[0][c];
            if (u == -1) u = 0;
            else q.push(u);
        }
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            order.push_back(v);
            words[v] += words[fail[v]];
            for (int c = 0; c < ALPHA; c++) {
                int &u = next[v][c];
                if (u == -1) {
                    u = next[fail[v]][c];
                } else {
                    fail[u] = next[fail[v]][c];
                    q.push(u);
                }
            }
        }
    }

    ll count(const string &text) const {
        ll res = 0;
        int v = 0;
        for (char ch : text) {
            v = next[v][ch - BASE];
            res += words[v];
        }
        return res;
    }

    vector<ll> matches(const string &text) const {
        vector<ll> cnt(next.size());
        int v = 0;
        for (char ch : text) cnt[v = next[v][ch - BASE]]++;  // text prefixes ending at v
        for (int i = (int)order.size() - 1; i > 0; i--) cnt[fail[order[i]]] += cnt[order[i]];
        return cnt;
    }
};

// palindromic tree (eertree) over the alphabet [BASE, BASE + ALPHA); each node is a distinct palindromic substring
//   add(c)            append c to the string, O(1) amortized
//   unique()          number of distinct palindromic substrings, O(1)
//   occurrences()     occurrences of each node's palindrome (index = node id), O(nodes)
//   total()           number of palindromic substrings, counted with multiplicity, O(nodes)
//   longest()         {start, length} of a longest palindromic substring, O(1)
// memory: 4 ALPHA + 16 bytes per node, at most n + 2 nodes, plus the string
template <int ALPHA = 26, char BASE = 'a'>
struct Eertree {
    struct Node {
        int len, link;
        ll end_count;  // number of positions where this is the longest palindromic suffix
        array<int, ALPHA> next;
    };
    vector<Node> t;  // node 0 has length -1, node 1 has length 0
    string s;
    int last = 1, best_end = -1, best_len = 0;

    Eertree() {
        Node a;
        a.len = -1;
        a.link = 0;
        a.end_count = 0;
        a.next.fill(0);
        t.push_back(a);
        a.len = 0;
        t.push_back(a);
    }

    int get_link(int v, int i) const {
        while (i - t[v].len - 1 < 0 || s[i - t[v].len - 1] != s[i]) v = t[v].link;
        return v;
    }

    void add(char ch) {
        s.push_back(ch);
        int i = s.size() - 1, c = ch - BASE;
        int cur = get_link(last, i);
        if (!t[cur].next[c]) {
            Node a;
            a.len = t[cur].len + 2;
            a.link = a.len == 1 ? 1 : t[get_link(t[cur].link, i)].next[c];
            a.end_count = 0;
            a.next.fill(0);
            t.push_back(a);
            t[cur].next[c] = t.size() - 1;
        }
        last = t[cur].next[c];
        t[last].end_count++;
        if (t[last].len > best_len) {
            best_len = t[last].len;
            best_end = i;
        }
    }

    int unique() const { return t.size() - 2; }

    vector<ll> occurrences() const {
        vector<ll> cnt(t.size());
        for (int i = 0; i < (int)t.size(); i++) cnt[i] = t[i].end_count;
        for (int i = (int)t.size() - 1; i >= 2; i--) cnt[t[i].link] += cnt[i];  // a link always has a smaller index
        return cnt;
    }

    ll total() const {
        vector<ll> cnt = occurrences();
        return accumulate(cnt.begin() + 2, cnt.end(), 0LL);
    }

    pair<int, int> longest() const { return {best_end - best_len + 1, best_len}; }
};

// polynomial rolling hash mod 2^61 - 1 with a random base, shared by all objects so hashes are comparable
//   RollingHash(s)   prefix hashes of s, O(n)
//   get(l, r)        hash of s[l..r), O(1)
// memory: 2 (n + 1) ull (16 (n + 1) bytes)
struct RollingHash {
    static constexpr ull MOD = (1ULL << 61) - 1;
    static inline ull base =
        mt19937_64(chrono::steady_clock::now().time_since_epoch().count())() % (MOD - 1000) + 500;
    vector<ull> h, pw;

    static ull mul(ull a, ull b) {
        u128 t = (u128)a * b;
        ull x = (t & MOD) + (ull)(t >> 61);
        return x >= MOD ? x - MOD : x;
    }

    RollingHash(const string &s): h(s.size() + 1, 0), pw(s.size() + 1, 1) {
        for (int i = 0; i < (int)s.size(); i++) {
            h[i + 1] = mul(h[i], base) + (unsigned char)s[i] + 1;
            if (h[i + 1] >= MOD) h[i + 1] -= MOD;
            pw[i + 1] = mul(pw[i], base);
        }
    }

    ull get(int l, int r) const {
        ull x = h[r] + MOD - mul(h[l], pw[r - l]);
        return x >= MOD ? x - MOD : x;
    }
};

// polynomial hash of any subrectangle of a grid of characters, uses RollingHash above; hashes are comparable between
// objects for rectangles of the same height and width, and a one-row rectangle hashes like the string in RollingHash
//   RollingHash2D(g)       prefix hashes of the grid g (rows of equal length), O(nm)
//   get(r1, c1, r2, c2)    hash of the rows [r1, r2) and columns [c1, c2), O(1)
// memory: (n + 1)(m + 1) + n + m + 2 ull (about 8nm bytes)
struct RollingHash2D {
    static constexpr ull MOD = RollingHash::MOD;
    static inline ull base =  // for the rows; the columns use RollingHash::base
        mt19937_64(chrono::steady_clock::now().time_since_epoch().count() ^ 0x9e3779b97f4a7c15)() % (MOD - 1000) + 500;
    vector<vector<ull>> h;
    vector<ull> pr, pc;

    static ull mul(ull a, ull b) { return RollingHash::mul(a, b); }
    static ull add(ull a, ull b) { return a + b >= MOD ? a + b - MOD : a + b; }

    RollingHash2D(const vector<string> &g) {
        int n = g.size(), m = n ? g[0].size() : 0;
        h.assign(n + 1, vector<ull>(m + 1));
        pr.assign(n + 1, 1), pc.assign(m + 1, 1);
        for (int i = 0; i < n; i++) pr[i + 1] = mul(pr[i], base);
        for (int j = 0; j < m; j++) pc[j + 1] = mul(pc[j], RollingHash::base);
        for (int i = 0; i < n; i++) {
            ull row = 0;  // hash of g[i][0..j]
            for (int j = 0; j < m; j++) {
                row = add(mul(row, RollingHash::base), (unsigned char)g[i][j] + 1);
                h[i + 1][j + 1] = add(mul(h[i][j + 1], base), row);
            }
        }
    }

    ull get(int r1, int c1, int r2, int c2) const {
        ull a = add(h[r2][c2], MOD - mul(h[r1][c2], pr[r2 - r1]));  // rows [r1, r2) of the columns [0, c2)
        ull b = add(h[r2][c1], MOD - mul(h[r1][c1], pr[r2 - r1]));  // and of the columns [0, c1)
        return add(a, MOD - mul(b, pc[c2 - c1]));
    }
};

// Manacher's algorithm, O(n); returns {d1, d2}
// d1[i] = number of odd palindromes centered at i, so the longest is s[i - d1[i] + 1 .. i + d1[i] - 1]
// d2[i] = number of even palindromes whose right center is i, so the longest is s[i - d2[i] .. i + d2[i] - 1]
pair<vector<int>, vector<int>> manacher(const string &s) {
    int n = s.size();
    vector<int> d1(n), d2(n);
    for (int i = 0, l = 0, r = -1; i < n; i++) {
        int k = i > r ? 1 : min(d1[l + r - i], r - i + 1);
        while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) k++;
        d1[i] = k;
        if (i + k - 1 > r) l = i - k + 1, r = i + k - 1;
    }
    for (int i = 0, l = 0, r = -1; i < n; i++) {
        int k = i > r ? 0 : min(d2[l + r - i + 1], r - i + 1);
        while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) k++;
        d2[i] = k;
        if (i + k - 1 > r) l = i - k, r = i + k - 1;
    }
    return {d1, d2};
}

// suffix automaton over the alphabet [BASE, BASE + ALPHA); each state is a set of substrings with the same end
// positions
// SuffixAutomaton(s) is ready to use; after calling extend yourself, call compute_counts before occurrences
//   SuffixAutomaton(s)    build from s, O(n * ALPHA)
//   extend(c)             append c to the string, O(ALPHA) amortized
//   compute_counts()      fill cnt[state] = number of end positions of that state, O(states)
//   contains(p)           true if p is a substring, O(|p|)
//   occurrences(p)        number of occurrences of p in the string, O(|p|)
//   first_occurrence(p)   0-indexed start of the first occurrence of p, -1 if absent, O(|p|)
//   distinct()            number of distinct non-empty substrings, O(states)
//   lcs(t)                length of the longest common substring with t, O(|t|)
// memory: at most 2n states of 4 ALPHA + 16 bytes (120 for ALPHA = 26), plus 8 bytes each for cnt
template <int ALPHA = 26, char BASE = 'a'>
struct SuffixAutomaton {
    struct State {
        int len, link, first;  // first = smallest end position (0-indexed)
        bool clone;
        array<int, ALPHA> next;
    };
    vector<State> st;
    vector<ll> cnt;
    int last = 0;

    SuffixAutomaton(const string &s = "") {
        State root;
        root.len = 0;
        root.first = -1;
        root.link = -1;
        root.clone = false;
        root.next.fill(-1);
        st.push_back(root);
        for (char c : s) extend(c);
        compute_counts();
    }

    void extend(char ch) {
        int c = ch - BASE, cur = st.size();
        State node;
        node.len = st[last].len + 1;
        node.first = node.len - 1;
        node.link = 0;
        node.clone = false;
        node.next.fill(-1);
        st.push_back(node);
        int p = last;
        while (p != -1 && st[p].next[c] == -1) {
            st[p].next[c] = cur;
            p = st[p].link;
        }
        if (p != -1) {
            int q = st[p].next[c];
            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            } else {
                int cl = st.size();
                State copy = st[q];
                copy.len = st[p].len + 1;
                copy.clone = true;
                st.push_back(copy);
                while (p != -1 && st[p].next[c] == q) {
                    st[p].next[c] = cl;
                    p = st[p].link;
                }
                st[q].link = st[cur].link = cl;
            }
        }
        last = cur;
    }

    void compute_counts() {
        int m = st.size();
        cnt.assign(m, 0);
        vector<int> order(m), bucket(st[last].len + 2, 0);
        for (int i = 0; i < m; i++) bucket[st[i].len]++;
        for (int i = 1; i < (int)bucket.size(); i++) bucket[i] += bucket[i - 1];
        for (int i = m - 1; i >= 0; i--) order[--bucket[st[i].len]] = i;
        for (int i = 1; i < m; i++) if (!st[i].clone) cnt[i] = 1;
        for (int i = m - 1; i > 0; i--) cnt[st[order[i]].link] += cnt[order[i]];
    }

    int find_state(const string &p) const {
        int v = 0;
        for (char ch : p) {
            v = st[v].next[ch - BASE];
            if (v == -1) return -1;
        }
        return v;
    }

    bool contains(const string &p) const { return find_state(p) != -1; }

    ll occurrences(const string &p) const {
        int v = find_state(p);
        return v == -1 ? 0 : cnt[v];
    }

    int first_occurrence(const string &p) const {
        int v = find_state(p);
        return v == -1 ? -1 : st[v].first - (int)p.size() + 1;
    }

    ll distinct() const {
        ll res = 0;
        for (int i = 1; i < (int)st.size(); i++) res += st[i].len - st[st[i].link].len;
        return res;
    }

    int lcs(const string &t) const {
        int v = 0, len = 0, best = 0;
        for (char ch : t) {
            int c = ch - BASE;
            while (v != 0 && st[v].next[c] == -1) {
                v = st[v].link;
                len = st[v].len;
            }
            if (st[v].next[c] != -1) {
                v = st[v].next[c];
                len++;
            }
            best = max(best, len);
        }
        return best;
    }
};

// Lyndon factorization (Duval): returns 0 = a[0] < a[1] < ... < a[k] = n so that the s[a[i], a[i + 1]) are Lyndon
// words (strictly smaller than all their proper rotations) in nonincreasing order, O(n)
template <class S>
vector<int> lyndon_factorization(const S &s) {
    int n = s.size();
    vector<int> res{0};
    for (int i = 0; i < n;) {
        int j = i + 1, k = i;  // s[i, j) is a prefix of repeated copies of a Lyndon word of length j - k
        while (j < n && s[k] <= s[j]) {
            k = s[k] < s[j] ? i : k + 1;
            j++;
        }
        for (; i <= k; i += j - k) res.push_back(i + j - k);
    }
    return res;
}

// all runs of s: {p, l, r} for every maximal s[l, r) with smallest period p and r - l >= 2p, sorted, O(n log n)
// (Runs theorem: each run has a Lyndon root s[i, i + p) that, under < or reversed <, is the longest Lyndon word at i;
// that root is s[i, j) for the first j > i whose suffix is smaller, then extend by the common suffix and prefix)
// s must not contain char(0); there are fewer than n runs
// NEEDS: SuffixArray, SuffixLcp above, SparseTable (data_structures/sparse_table.cpp)
template <class M = LcpMin>  // a template only so that this compiles without SparseTable pasted yet
vector<array<int, 3>> runs(const string &s) {
    int n = s.size();
    SuffixArray fa(s), ba(string(s.rbegin(), s.rend()));
    SuffixLcp<M> F(fa), B(ba);
    auto lcp = [&](int i, int j) { return j == n ? 0 : F.lcp(i, j); };      // of s[i..] and s[j..]
    auto lcs = [&](int i, int j) { return i == 0 ? 0 : B.lcp(n - i, n - j); };  // of s[..i) and s[..j)
    vector<array<int, 3>> res;
    vector<int> nxt(n);
    for (int inv = 0; inv < 2; inv++) {
        auto smaller = [&](int i, int j) {  // s[i..] < s[j..] under this order, the end of s being smallest
            int l = lcp(i, j);
            return j + l < n && ((s[i + l] < s[j + l]) ^ inv);
        };
        for (int i = n - 1; i >= 0; i--) {
            int j = i + 1;
            while (j < n && smaller(i, j)) j = nxt[j];
            nxt[i] = j;
        }
        for (int i = 0; i < n; i++) {
            int j = nxt[i], p = j - i, l = i - lcs(i, j), r = j + lcp(i, j);
            if (r - l >= 2 * p) res.push_back({p, l, r});
        }
    }
    sort(res.begin(), res.end());
    res.erase(unique(res.begin(), res.end()), res.end());
    return res;
}

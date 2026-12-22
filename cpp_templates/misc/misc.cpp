// Contents
//   find_cycle           Floyd's cycle finding on x0, f(x0), f(f(x0)), ...
//   lis                  indices of a longest strictly increasing subsequence of a, O(n log n)
//   date_to_int          day number (Julian day) of a Gregorian date, O(1)
//   int_to_date          Gregorian date {y, m, d} of a day number, O(1)
//   int_to_day           day of the week of a day number, 0 = Monday, O(1)
//   cur_time             current CPU time in seconds, O(1)
//   simulated_annealing  simulated annealing example
//   read_int             reads the next integer from stdin into x, false at end of input, O(digits)
//   next_bit_perm        next larger integer with the same number of set bits; requires x > 0, O(1)
//   is_square            true if x is a perfect square, O(1)
//   simpson              numeric integral of f over [a, b] by Simpson's rule, O(steps); steps must be even
//   mex                  mex of a list of non-negative integers, O(k)
//   grundy               Sprague-Grundy values of every position of a finite acyclic game, O(V + E)
//   grundy_line          Grundy values g[0..n] of a game on integers whose moves go down, from the options' values
//   nim_mul              product of two nimbers below 2^64 (Grundy value of a product of games), about 100 table
//                        lookups
//   Expr                 expression parser (recursive descent): + - * / % ^, unary minus and parentheses, O(|s|)
//   KahanSum             compensated (Neumaier) summation: O(eps) error however many terms, O(1) per add
//   adaptive_simpson     integral of a smooth f over [a, b] to absolute error ~eps (adaptive Simpson)
//   gauss_legendre       integral of f over [a, b] by n-point Gauss-Legendre on equal pieces, O(n^2 + n pieces)
//   f128                 __float128 (~33 digits) with sqrt_f128 and to_string_f128, no libquadmath needed

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pll = pair<ll, ll>;
using ull = unsigned long long;

// Floyd's cycle finding on x0, f(x0), f(f(x0)), ...: returns {mu, lambda} (tail length, cycle length), O(mu + lambda)
template <class T, class F>
pair<int, int> find_cycle(T x0, F f) {
    T t = f(x0), h = f(t);
    int mu = 0, lam = 1;
    while (t != h) t = f(t), h = f(f(h));
    h = x0;
    while (t != h) t = f(t), h = f(h), mu++;
    h = f(t);
    while (t != h) h = f(h), lam++;
    return {mu, lam};
}

// indices of a longest strictly increasing subsequence of a, O(n log n); for non-decreasing, change a[j] < a[i]
// below to a[j] <= a[i]
vector<int> lis(const vector<ll> &a) {
    int n = a.size();
    // seq[k] = index of the smallest tail of an increasing subsequence of length k + 1
    vector<int> seq, prev(n, -1), ans;
    for (int i = 0; i < n; i++) {
        int k = partition_point(seq.begin(), seq.end(), [&](int j) { return a[j] < a[i]; }) - seq.begin();
        if (k) prev[i] = seq[k - 1];
        if (k == (int)seq.size()) seq.push_back(i);
        else seq[k] = i;
    }
    for (int at = seq.empty() ? -1 : seq.back(); at != -1; at = prev[at]) ans.push_back(at);
    reverse(ans.begin(), ans.end());
    return ans;
}

// day number (Julian day) of a Gregorian date, O(1)
int date_to_int(int y, int m, int d) {
    return 1461 * (y + 4800 + (m - 14) / 12) / 4 + 367 * (m - 2 - (m - 14) / 12 * 12) / 12
         - 3 * ((y + 4900 + (m - 14) / 12) / 100) / 4 + d - 32075;
}

// Gregorian date {y, m, d} of a day number, O(1)
array<int, 3> int_to_date(int jd) {
    int x = jd + 68569;
    int n = 4 * x / 146097;
    x -= (146097 * n + 3) / 4;
    int i = (4000 * (x + 1)) / 1461001;
    x -= 1461 * i / 4 - 31;
    int j = 80 * x / 2447;
    int d = x - 2447 * j / 80;
    x = j / 11;
    return {100 * (n - 49) + i + x, j + 2 - 12 * x, d};
}

// day of the week of a day number, 0 = Monday, O(1)
int int_to_day(int jd) { return jd % 7; }

// current CPU time in seconds, O(1)
double cur_time() { return (double)clock() / CLOCKS_PER_SEC; }

// simulated annealing example: finds a permutation of 1..n with a large sum of |p[i] - p[i + 1]|,
// runs for the given seconds
// edit the initial solution, the mutation and the delta for other problems; returns the best score found
ll simulated_annealing(int n, double seconds) {
    if (n < 2) return 0;
    mt19937 gen(chrono::steady_clock::now().time_since_epoch().count());
    uniform_real_distribution<double> rand_float(0.0, 1.0);
    uniform_int_distribution<int> rand_int(0, n - 2);
    vector<int> sol(n);
    iota(sol.begin(), sol.end(), 1);
    shuffle(sol.begin(), sol.end(), gen);
    ll score = 0;
    for (int i = 1; i < n; i++) score += abs(sol[i] - sol[i - 1]);
    ll best = score;
    double t0 = 100.0, t1 = 0.001, temp = t0, start = cur_time();
    for (int iters = 0; ; iters++) {
        if (!(iters & 15)) {
            double progress = (cur_time() - start) / seconds;
            if (progress > 1.0) break;
            temp = t0 * pow(t1 / t0, progress);
        }
        int a = rand_int(gen), delta = 0;  // try swapping sol[a] and sol[a + 1]
        if (a > 0) delta += abs(sol[a + 1] - sol[a - 1]) - abs(sol[a] - sol[a - 1]);
        if (a + 2 < n) delta += abs(sol[a] - sol[a + 2]) - abs(sol[a + 1] - sol[a + 2]);
        if (delta >= 0 || rand_float(gen) < exp(delta / temp)) {
            swap(sol[a], sol[a + 1]);
            score += delta;
            best = max(best, score);
        }
    }
    return best;
}

// reads the next integer from stdin into x, false at end of input, O(digits); don't mix with cin unless synced
bool read_int(ll &x) {
    int c = getchar();
    while (c != EOF && c != '-' && !isdigit(c)) c = getchar();
    if (c == EOF) return false;
    bool neg = c == '-';
    x = neg ? 0 : c - '0';
    while (isdigit(c = getchar())) x = x * 10 + c - '0';
    if (neg) x = -x;
    return true;
}

// next larger integer with the same number of set bits; requires x > 0, O(1)
ll next_bit_perm(ll x) {
    ll y = x & -x, z = x + y;
    return z | ((x ^ z) >> 2) / y;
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

// numeric integral of f over [a, b] by Simpson's rule, O(steps); steps must be even
template <class F>
ld simpson(F f, ld a, ld b, int steps = 1000000) {
    assert(steps % 2 == 0);
    ld h = (b - a) / steps, s = f(a) + f(b);
    for (int i = 1; i < steps; i++) s += f(a + h * i) * ((i & 1) ? 4 : 2);
    return s * h / 3;
}

// mex of a list of non-negative integers: the smallest one that is missing, O(k)
int mex(const vector<int> &a) {
    vector<char> seen(a.size() + 1);
    for (int x : a) if (x < (int)seen.size()) seen[x] = 1;
    int m = 0;
    while (seen[m]) m++;
    return m;
}

// Sprague-Grundy values of every position of a finite acyclic game, adj[v] = the positions one move away from v;
// the player to move loses iff the value is 0, and a sum of independent games has the xor of their values;
// iterative DFS, each value is the mex of its options' values, O(V + E)
vector<int> grundy(const vector<vector<int>> &adj) {
    int n = adj.size();
    vector<int> g(n, -1), it(n), st;
    for (int s = 0; s < n; s++) {
        if (g[s] >= 0) continue;
        st.push_back(s);
        while (!st.empty()) {
            int v = st.back();
            if (it[v] < (int)adj[v].size()) {
                int u = adj[v][it[v]++];
                if (g[u] < 0) st.push_back(u);
                continue;
            }
            vector<int> opts;
            for (int u : adj[v]) opts.push_back(g[u]);
            g[v] = mex(opts);
            st.pop_back();
        }
    }
    return g;
}

// Grundy values g[0..n] of a game on a pile of size x where every move makes it smaller, O(n * cost of opts)
// you write opts(x, g), which returns the Grundy value of every position you can move to from x:
//   a move to a pile of size y gives g[y]
//   a move that splits x into two piles a and b gives g[a] ^ g[b] (e.g. Kayles: a + b = x - 1 or x - 2)
template <class F>
vector<int> grundy_line(int n, F opts) {
    vector<int> g(n + 1);
    for (int x = 0; x <= n; x++) g[x] = mex(opts(x, g));
    return g;
}

// product of two nimbers below 2^64: in a product of two games (Tartan theorem), a position (x, y) has Grundy value
// nim_mul(g1(x), g2(y)); xor is the addition, and together they form a field, so a^(2^64 - 2) is the inverse of a
// how it works: splits a and b into halves of k bits (Karatsuba) with F = 2^k: F * F = F ^ (F / 2); the products of
// 8-bit numbers are kept in a table (64 KB, filled on demand)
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

// expression parser (recursive descent): evaluates integers with + - * / % ^, unary minus and parentheses, spaces
// ignored; one function per precedence level, each calling the next tighter one for its operands
//   expr  = term (('+' | '-') term)*         left to right
//   term  = unary (('*' | '/' | '%') unary)*  left to right, / and % truncate as in C++
//   unary = '-' unary | power                so -2^2 = -4
//   power = atom ('^' unary)?                right to left: 2^3^2 = 2^9; exponents must be >= 0
//   atom  = number | '(' expr ')'
// to adapt: change ll to the value type, add operators to their level (or a level of their own), and variables or
// functions to atom; the input must be valid (add checks on s[i] where it may not be), O(|s|)
//   Expr(s).parse()   value of the whole string s
// memory: a copy of the expression without spaces; recursion depth up to |s|
struct Expr {
    string s;
    size_t i = 0;

    Expr(const string &t) { for (char c : t) if (!isspace(c)) s += c; }

    char peek() const { return i < s.size() ? s[i] : 0; }

    ll expr() {
        ll x = term();
        while (peek() == '+' || peek() == '-') x = s[i++] == '+' ? x + term() : x - term();
        return x;
    }

    ll term() {
        ll x = unary();
        while (peek() == '*' || peek() == '/' || peek() == '%') {
            char op = s[i++];
            ll y = unary();
            x = op == '*' ? x * y : op == '/' ? x / y : x % y;
        }
        return x;
    }

    ll unary() {
        if (peek() == '-') return i++, -unary();
        return power();
    }

    ll power() {
        ll x = atom();
        if (peek() != '^') return x;
        i++;
        ll e = unary(), r = 1;
        for (; e > 0; e >>= 1) {
            if (e & 1) r *= x;
            if (e > 1) x *= x;
        }
        return r;
    }

    ll atom() {
        if (peek() == '(') {
            i++;
            ll x = expr();
            i++;  // ')'
            return x;
        }
        ll x = 0;
        while (isdigit(peek())) x = x * 10 + (s[i++] - '0');
        return x;
    }

    ll parse() { return i = 0, expr(); }
};

// running sum with compensation (Kahan-Babuska / Neumaier): the error stays O(eps) instead of growing with the number
// of terms, which matters when adding millions of probabilities to 10+ digits
//   add(x)    adds x, O(1)
//   get()     the sum, O(1)
struct KahanSum {
    ld s = 0, comp = 0;

    void add(ld x) {
        ld t = s + x;
        comp += fabsl(s) >= fabsl(x) ? (s - t) + x : (x - t) + s;
        s = t;
    }

    ld get() const { return s + comp; }
};

// integral of f over [a, b] to absolute error about eps, by adaptive Simpson: an interval is split in half until
// Simpson's rule on the halves agrees with the whole to 15 eps (Richardson correction added); smooth f only
// (put the breakpoints of a piecewise f at interval ends), depth capped at 50
template <class F>
ld adaptive_simpson(F f, ld a, ld b, ld eps = 1e-12) {
    auto simp = [&](ld fa, ld fm, ld fb, ld l, ld r) { return (r - l) / 6 * (fa + 4 * fm + fb); };
    auto rec = [&](auto &self, ld l, ld r, ld fl, ld fm, ld fr, ld whole, ld e, int depth) -> ld {
        ld m = (l + r) / 2, lm = (l + m) / 2, rm = (m + r) / 2, flm = f(lm), frm = f(rm);
        ld left = simp(fl, flm, fm, l, m), right = simp(fm, frm, fr, m, r), d = left + right - whole;
        if (depth <= 0 || fabsl(d) <= 15 * e) return left + right + d / 15;
        return self(self, l, m, fl, flm, fm, left, e / 2, depth - 1) +
               self(self, m, r, fm, frm, fr, right, e / 2, depth - 1);
    };
    ld fa = f(a), fb = f(b), fm = f((a + b) / 2);
    return rec(rec, a, b, fa, fm, fb, simp(fa, fm, fb, a, b), eps, 50);
}

// integral of f over [a, b] by n-point Gauss-Legendre quadrature on each of pieces equal subintervals: exact for
// polynomials of degree < 2n, and for smooth f the error falls very fast with n; the nodes are the roots of the
// Legendre polynomial P_n by Newton's method from cos(pi (i - 1/4) / (n + 1/2)), O(n^2 + n pieces) calls and steps
template <class F>
ld gauss_legendre(F f, ld a, ld b, int n = 20, int pieces = 1) {
    const ld PI_ = acosl(-1);
    vector<ld> x(n), w(n);
    for (int i = 0; i < n; i++) {
        ld z = cosl(PI_ * (i + 0.75L) / (n + 0.5L)), dp = 0;
        for (int it = 0; it < 100; it++) {
            ld p0 = 1, p1 = z;  // P_0, P_1, then up to P_n by Bonnet's recursion
            for (int k = 2; k <= n; k++) {
                ld p2 = ((2 * k - 1) * z * p1 - (k - 1) * p0) / k;
                p0 = p1, p1 = p2;
            }
            if (n == 1) p0 = 1;
            dp = n * (z * p1 - p0) / (z * z - 1);
            ld dz = p1 / dp;
            z -= dz;
            if (fabsl(dz) < 1e-19L) break;
        }
        x[i] = z, w[i] = 2 / ((1 - z * z) * dp * dp);
    }
    ld h = (b - a) / pieces, s = 0;
    for (int k = 0; k < pieces; k++) {
        ld lo = a + k * h, mid = lo + h / 2;
        for (int i = 0; i < n; i++) s += w[i] * f(mid + h / 2 * x[i]);
    }
    return s * h / 2;
}

// __float128: about 33 significant digits (long double has about 19); + - * / and comparisons work in g++ without
// libquadmath, and these two cover the usual gaps; |x| < 2^127 for the string
//   sqrt_f128(x)                  square root by two Newton steps from the long double one
//   to_string_f128(x, digits)     x rounded to digits places after the point
using f128 = __float128;
f128 sqrt_f128(f128 x) {
    if (x <= 0) return 0;
    f128 r = sqrtl((ld)x);
    r = (r + x / r) / 2;
    return (r + x / r) / 2;
}
string to_string_f128(f128 x, int digits) {
    string s = x < 0 ? "-" : "";
    if (x < 0) x = -x;
    f128 half = 0.5;
    for (int i = 0; i < digits; i++) half /= 10;
    x += half;
    unsigned __int128 ip = (unsigned __int128)x;
    f128 frac = x - (f128)ip;
    string is;
    do is += char('0' + ip % 10), ip /= 10; while (ip);
    s += string(is.rbegin(), is.rend());
    if (digits > 0) s += '.';
    for (int i = 0; i < digits; i++) {
        frac *= 10;
        int d = min(9, (int)frac);
        s += char('0' + d), frac -= d;
    }
    return s;
}

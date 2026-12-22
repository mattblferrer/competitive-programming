// Contents
//   first_true              first x in [lo, hi) where a monotone f is true (binary search), O(log(hi - lo)) calls
//   ternary_search_int      smallest x in [lo, hi] minimizing f, O(log(hi - lo)) calls to f; f must fall, then rise
//   ternary_search_real     x in [lo, hi] minimizing a real function that falls and then rises, O(iters) calls to f
//   parallel_binary_search  for each query, the first step count after which check(i) holds, O(log steps) replays
//   brent                   a root of f in [a, b] with f(a), f(b) of opposite signs (Brent's method)
//   dinkelbach              largest ratio N(x) / D(x), given a solver for max N(x) - r D(x)

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pll = pair<ll, ll>;

// first x in [lo, hi) with f(x) true, for f monotone (false, ..., false, true, ..., true); hi if f is never true,
// O(log(hi - lo)) calls to f; the last x with f(x) false is first_true(lo, hi, f) - 1, and the largest x with g(x)
// true for g true then false is first_true(lo, hi, [&](ll x) { return !g(x); }) - 1
template <class F>
ll first_true(ll lo, ll hi, F f) {
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        if (f(mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

// smallest x in [lo, hi] minimizing f, O(log(hi - lo)) calls to f;
// f must fall, then rise, and may only be flat at its minimum
// to maximize, pass a function returning -f(x)
template <class F>
ll ternary_search_int(ll lo, ll hi, F f) {
    while (lo < hi) {
        ll m = lo + (hi - lo) / 2;
        if (f(m) <= f(m + 1)) hi = m;
        else lo = m + 1;
    }
    return lo;
}

// x in [lo, hi] minimizing a real function that falls and then rises, O(iters) calls to f
template <class F>
ld ternary_search_real(ld lo, ld hi, F f, int iters = 200) {
    for (int i = 0; i < iters; i++) {
        ld m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
        if (f(m1) <= f(m2)) hi = m2;
        else lo = m1;
    }
    return (lo + hi) / 2;
}

// parallel binary search: for each query i < q, the smallest t in [0, steps] such that check(i) holds after
// apply(0), ..., apply(t - 1), or steps + 1 if it never does; check(i) must stay true once true. Every round calls
// reset(), replays the steps in order and checks each open query at its midpoint, so O(log steps) rounds of
// O(steps + q) calls (plus sorting the midpoints)
template <class Reset, class Apply, class Check>
vector<int> parallel_binary_search(int q, int steps, Reset reset, Apply apply, Check check) {
    vector<int> lo(q, 0), hi(q, steps + 1);
    while (true) {
        vector<pair<int, int>> todo;  // {mid, query}
        for (int i = 0; i < q; i++) if (lo[i] < hi[i]) todo.push_back({(lo[i] + hi[i]) / 2, i});
        if (todo.empty()) break;
        sort(todo.begin(), todo.end());
        reset();
        int done = 0;
        for (auto [mid, i] : todo) {
            while (done < mid) apply(done++);
            if (check(i)) hi[i] = mid;
            else lo[i] = mid + 1;
        }
    }
    return lo;
}


// a root of a continuous f on [a, b] where f(a) and f(b) have opposite signs (or one is 0), to within tol; Brent's
// method: inverse quadratic interpolation or secant steps while they stay inside the bracket and shrink it fast
// enough, bisection otherwise, so it converges superlinearly on smooth f and is never much slower than bisection
// O(log((b - a) / tol)) calls to f at worst, usually far fewer
template <class F>
ld brent(F f, ld a, ld b, ld tol = 1e-15) {
    const ld eps = numeric_limits<ld>::epsilon();
    ld fa = f(a), fb = f(b), c = b, fc = fb, d = b - a, e = d;
    for (int iter = 0; iter < 500; iter++) {
        if ((fb > 0) == (fc > 0)) c = a, fc = fa, d = e = b - a;  // c is the other end of the bracket
        if (fabsl(fc) < fabsl(fb)) a = b, b = c, c = a, fa = fb, fb = fc, fc = fa;  // b is the best estimate
        ld tol1 = 2 * eps * fabsl(b) + tol / 2, xm = (c - b) / 2;
        if (fabsl(xm) <= tol1 || fb == 0) return b;
        if (fabsl(e) >= tol1 && fabsl(fa) > fabsl(fb)) {
            ld s = fb / fa, p, q;
            if (a == c) {  // secant
                p = 2 * xm * s, q = 1 - s;
            } else {  // inverse quadratic interpolation
                ld t = fa / fc, r = fb / fc;
                p = s * (2 * xm * t * (t - r) - (b - a) * (r - 1));
                q = (t - 1) * (r - 1) * (s - 1);
            }
            if (p > 0) q = -q;
            p = fabsl(p);
            if (2 * p < min(3 * xm * q - fabsl(tol1 * q), fabsl(e * q))) e = d, d = p / q;
            else d = xm, e = d;
        } else {
            d = xm, e = d;
        }
        a = b, fa = fb;
        b += fabsl(d) > tol1 ? d : (xm > 0 ? tol1 : -tol1);
        fb = f(b);
    }
    return b;
}

// largest ratio N(x) / D(x) over the choices x, with every D(x) > 0 (Dinkelbach): best(r) must return {N(x), D(x)} for
// an x maximizing N(x) - r D(x); e.g. for the k pairs (n_i, d_i) with the best sum of n / sum of d, it takes the k
// largest n_i - r d_i. Converges superlinearly, usually in under 10 calls; for the smallest ratio, negate N and the
// result
template <class F>
ld dinkelbach(F best) {
    for (ld r = -HUGE_VALL, guess = 0;; guess = r) {
        auto [n, d] = best(guess);
        ld next = (ld)n / d;
        if (next <= r) return r;
        r = next;
    }
}

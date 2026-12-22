# DP and Search: how to use

A short guide and small working examples for the templates in this folder. The names in each heading are what to give to
[`grab.py`](../contest/grab.py), and `// ->` shows the result of that line. For a list of everything here with its complexity, see
[`cpp_templates/README.md`](../README.md#dp-and-search).

- [`binary_ternary_search.cpp`](#binary_ternary_searchcpp): `first_true`, `ternary_search_int`, `ternary_search_real`, `parallel_binary_search`, `brent`, `dinkelbach`
- [`dp_optimizations.cpp`](#dp_optimizationscpp): `LineContainer`, `LiChao`, `PersistentLiChao`, `dnc_opt`, `monge_dp`, `knuth_opt`, `min_plus_convex_convex`, `min_plus_convex_arbitrary`, `min_plus_concave_arbitrary`, `SlopeTrick`, `aliens`
- [`digit_dp.cpp`](#digit_dpcpp): `digit_dp`, `digit_dp_simple`, `digits_of`
- [`knapsack.cpp`](#knapsackcpp): `subset_sums`, `k_subset_sums`, `k_pair_sums`, `bounded_knapsack`
- [`profile_dp.cpp`](#profile_dpcpp): `profile_dp_simple`, `profile_dp_pick`

## [`binary_ternary_search.cpp`](binary_ternary_search.cpp)

### `first_true`

Smallest x in [0, 100) with x * x >= 50:

```cpp
first_true(0, 100, [](ll x) { return x * x >= 50; })  // -> 8
```

LARGEST x in [0, 100) with x * x <= 50: find the first x that fails, then step back by 1:

```cpp
first_true(0, 100, [](ll x) { return !(x * x <= 50); }) - 1  // -> 7
```

"minimize the largest ..." problems: cut a into at most k pieces, with the largest piece sum minimal:

```cpp
vector<ll> a{7, 2, 5, 10, 8};
int k = 2;
auto possible = [&](ll limit) {  // can every piece have sum <= limit? (false, ..., false, true, ..., true)
    ll pieces = 1, sum = 0;
    for (ll x : a) {
        if (x > limit) return false;
        if (sum + x > limit) pieces++, sum = 0;
        sum += x;
    }
    return pieces <= k;
};
first_true(0, 100, possible)  // -> 18
```

### `ternary_search_int`

The x with the smallest f(x), for f that goes down and then up:

```cpp
ternary_search_int(-100, 100, [](ll x) { return (x - 7) * (x - 7) + 3; })  // -> 7
```

### `ternary_search_real`

The same for real x:

```cpp
ternary_search_real(0, 10, [](ld x) { return (x - 2.5L) * (x - 2.5L); })  // -> 2.5
```

### `parallel_binary_search`

a[pos] grows over time; for each query {pos, goal}, after how many steps is a[pos] >= goal?

```cpp
vector<pair<int, ll>> steps{{0, 5}, {1, 3}, {0, 4}};    // step {pos, x} does a[pos] += x
vector<pair<int, ll>> queries{{0, 6}, {1, 1}, {1, 9}};  // query {pos, goal}
vector<ll> a(2);
auto reset = [&] { a.assign(2, 0); };                                     // back to before the first step
auto apply = [&](int t) { a[steps[t].first] += steps[t].second; };        // do step number t
auto check = [&](int i) { return a[queries[i].first] >= queries[i].second; };  // is query i satisfied now?
parallel_binary_search(3, 3, reset, apply, check)  // -> {3, 2, 4}: 4 = steps + 1 means never
```

### `brent`

Solve cos(x) = x, i.e. find a root of cos(x) - x between 0 and 1:

```cpp
brent([](ld x) { return cosl(x) - x; }, 0, 1)  // -> 0.7390851332
```

### `dinkelbach`

Pick 2 of the pairs {n, d} so that (sum of n) / (sum of d) is as large as possible:

```cpp
vector<pll> p{{5, 2}, {3, 1}, {4, 4}};
auto best = [&](ld r) {  // the 2 pairs with the largest n - r d, returned as {sum of n, sum of d}
    sort(p.begin(), p.end(), [&](pll a, pll b) { return a.first - r * a.second > b.first - r * b.second; });
    return pll{p[0].first + p[1].first, p[0].second + p[1].second};
};
dinkelbach(best)  // -> 8.0 / 3
```

## [`dp_optimizations.cpp`](dp_optimizations.cpp)

Look at the shape of your DP:

| DP | Use |
| --- | --- |
| `dp[i] = min over j of m_j * x_i + b_j` (a number from j times a number from i) | `LineContainer` or `LiChao` |
| `next[j] = min over k of prev[k] + cost(k, j)`, layer by layer (exactly K pieces) | `dnc_opt` |
| `dp[j] = min over i < j of dp[i] + cost(i, j)`, one layer (any number of pieces) | `monge_dp` |
| `dp[i][j] = min over k of dp[i][k] + dp[k + 1][j] + cost(i, j)` (merging intervals) | `knuth_opt` |
| exactly K pieces, but "any number of pieces, each costs an extra lambda" is easy | `aliens` |
| change numbers at cost \|change\| until they are sorted or close to each other | `SlopeTrick` |

`dnc_opt`, `monge_dp` and `knuth_opt` only work for some costs. Good ones: (sum of the piece)^2 for nonnegative numbers,
(length of the piece)^2, and other convex functions of these. If unsure, compare with the slow DP on random input.

### `LineContainer`

Keep lines y = m x + b, ask for the smallest y at some x:

```cpp
LineContainer<> h;   // LineContainer<true> for the largest y
h.add(2, 3);         // y = 2x + 3
h.add(-1, 10);       // y = -x + 10
h.query(1)  // -> 5: min(5, 9)
h.query(5)  // -> 5: min(13, 5)
```

dp[i] = min over j < i of dp[j] + (h[i] - h[j])^2 + C:

```cpp
vector<ll> h{1, 2, 3, 4, 5}, dp(5);
ll C = 6;
// multiply it out: dp[i] = h[i]^2 + C + min over j of ( -2 h[j] * h[i] + dp[j] + h[j]^2 )
//                                                        slope m    x    intercept b
LineContainer<> lines;
for (int i = 0; i < 5; i++) {
    if (i > 0) dp[i] = h[i] * h[i] + C + lines.query(h[i]);
    lines.add(-2 * h[i], dp[i] + h[i] * h[i]);
}
dp[4]  // -> 20
```

### `LiChao`

The same as `LineContainer`, but you give the range of x first, and a line can cover only part of it:

```cpp
LiChao<> t(0, 100);          // x in [0, 100]; LiChao<true> for the largest y
t.add(2, 3);                 // y = 2x + 3 for every x
t.add_segment(5, 10, 0, 1);  // y = 1, only for x in [5, 10]
t.query(4)  // -> 11
t.query(5)  // -> 1
```

### `PersistentLiChao`

Every add makes a new version and keeps the old ones, e.g. one version per tree vertex:

```cpp
PersistentLiChao t(0, 100);
int v1 = t.add(0, 2, 3);     // version 0 (no lines) plus y = 2x + 3
int v2 = t.add(v1, 0, 5);    // version v1 plus y = 5
t.query(v1, 10)  // -> 23
t.query(v2, 10)  // -> 5
```

### `dnc_opt`

Cut a into EXACTLY 2 pieces, a piece costs (its sum)^2, smallest total cost:

```cpp
vector<ll> a{1, 2, 3, 4}, p(5);  // p = prefix sums
for (int i = 0; i < 4; i++) p[i + 1] = p[i] + a[i];
auto cost = [&](int k, int j) { return (p[j] - p[k]) * (p[j] - p[k]); };  // the piece a[k..j)
vector<ll> dp(5, INF), nd(5);    // dp[j] = best cost of cutting a[0..j) into the pieces made so far
dp[0] = 0;
for (int piece = 0; piece < 2; piece++) dnc_opt(dp, nd, cost), swap(dp, nd);
dp[4]  // -> 52: {1, 2, 3}, {4}
```

### `monge_dp`

Cut a into ANY number of pieces, a piece costs (its sum)^2 + 10:

```cpp
vector<ll> a{1, 2, 3, 4}, p(5);
for (int i = 0; i < 4; i++) p[i + 1] = p[i] + a[i];
auto [dp, par] = monge_dp(4, [&](int i, int j) { return (p[j] - p[i]) * (p[j] - p[i]) + 10; });
dp[4]  // -> 64: {1, 2}, {3}, {4}
par[4]  // -> 3: the last piece is a[3..4), the one before it ends at 3 and starts at par[3]
```

### `knuth_opt`

Merge neighboring piles into one, a merge costs the new pile's size, smallest total cost:

```cpp
vector<ll> a{10, 20, 30, 40}, p(5);
for (int i = 0; i < 4; i++) p[i + 1] = p[i] + a[i];
auto dp = knuth_opt(4, [&](int i, int j) { return p[j + 1] - p[i]; }, [](int i) { return 0; });
dp[0][3]  // -> 190: the whole range [0, 3]; the last function is the cost of a single pile
```

### `min_plus_convex_convex`

c[k] = the cheapest way to split k as i + j, paying a[i] + b[j]; both a and b convex:

```cpp
min_plus_convex_convex({0, 1, 4}, {0, 2, 5})  // -> {0, 1, 3, 6, 9}
```

### `min_plus_convex_arbitrary`

The same when only a is convex (its differences never go down):

```cpp
min_plus_convex_arbitrary({0, 1, 4}, {5, 0, 7})  // -> {5, 0, 1, 4, 11}
```

### `min_plus_concave_arbitrary`

The same when a is concave (its differences never go up):

```cpp
min_plus_concave_arbitrary({0, 3, 4}, {5, 0, 7})  // -> {5, 0, 3, 4, 11}
```

### `SlopeTrick`

Change numbers so that a never goes down, changing x to y costs |x - y|, smallest total cost:

```cpp
// f(x) = the smallest cost so far if the last number becomes exactly x
SlopeTrick f;
for (ll x : {3, 1, 2}) {
    f.prefix_min();  // the previous number can be anything <= the new one
    f.add_abs(x);    // changing x to y costs |x - y|
}
f.min()  // -> 2: 2, 2, 2
```

### `aliens`

Cut a into EXACTLY k = 2 pieces, a piece costs (its sum)^2, by charging lambda for each piece instead:

```cpp
vector<ll> a{1, 2, 3, 4}, p(5);
for (int i = 0; i < 4; i++) p[i + 1] = p[i] + a[i];
auto solve = [&](ll lambda) {  // any number of pieces, each costs lambda extra: {cost, fewest pieces}
    vector<pll> dp(5, {INF, 0});
    dp[0] = {0, 0};
    for (int j = 1; j <= 4; j++) for (int i = 0; i < j; i++) {
        ll c = (p[j] - p[i]) * (p[j] - p[i]) + lambda;
        dp[j] = min(dp[j], {dp[i].first + c, dp[i].second + 1});  // a pair breaks ties by fewer pieces
    }
    return dp[4];
};
aliens(2, -1000, 1000, solve)  // -> 52
```

## [`digit_dp.cpp`](digit_dp.cpp)

**When to use it:** "how many x in [l, r] have some property of their **digits**?", with r too large to loop over (1e18, or
a number with 1000 digits). It works if you can check one number by reading its digits from left to right while
remembering only something small, called the **state**.

**Which one:** start with `digit_dp`, where you only write the rule. `digit_dp_simple` is the same idea written out in
full for one problem, with the lines to change marked `EDIT`.

### How to fill in `digit_dp(n, start, step, value)`

Imagine reading the digits of **one** number x from left to right.

| Argument | Meaning |
| --- | --- |
| `start` | what you remember before reading any digit |
| `step(s, d)` | you remember `s` and the next digit is `d`: return what you remember now, or `nullopt` to throw x away |
| `value(s)` | x is finished and you remember `s`: return 1 if x counts and 0 if not (or any number to add up) |

The result is the sum of `value` over all x in [0, n]. You never deal with n itself, "tight" or leading zeros.

What to remember (the state) for common rules:

| Rule | State |
| --- | --- |
| digit sum divisible by K | the digit sum so far, mod K |
| x divisible by K | x so far, mod K: the next one is `(s * 10 + d) % K` |
| no two equal digits in a row | the last digit (-1 before the first one) |
| digits never decrease | the last digit (0 before the first one) |
| how often digit 7 appears | the number of 7s so far |
| all digits different | a bitmask of the digits used so far |
| two rules at once | a pair of both states |

### `digit_dp`

How many x in [0, 100] have a digit sum divisible by 3?

```cpp
auto step = [](int s, int d) { return (s + d) % 3; };
auto value = [](int s) { return s == 0; };
digit_dp(100, 0, step, value)  // -> 34
```

How many x in [l, r]? Subtract: [0, r] minus [0, l - 1]:

```cpp
auto count = [](ll n) {
    return digit_dp(n, 0, [](int s, int d) { return (s + d) % 3; }, [](int s) { return s == 0; });
};
count(20) - count(10 - 1)  // -> 3: 12, 15 and 18
```

How many x in [0, 99] have no digit 4? Return nullopt to throw a number away:

```cpp
auto step = [](int s, int d) -> optional<int> {  // "-> optional<int>" is needed when you return nullopt
    if (d == 4) return nullopt;
    return s;  // nothing to remember, so the state never changes
};
digit_dp(99, 0, step, [](int) { return 1; })  // -> 81
```

How many x in [0, 100] have no two equal digits in a row? Remember the last digit:

```cpp
auto step = [](int last, int d) -> optional<int> {
    if (d == last) return nullopt;
    return d;
};
digit_dp(100, -1, step, [](int) { return 1; })  // -> 91
```

How many 7s are written in 0, 1, ..., 99 in total? value can return any number, not just 0 or 1:

```cpp
auto step = [](int cnt, int d) { return cnt + (d == 7); };
digit_dp(99, 0, step, [](int cnt) { return cnt; })  // -> 20
```

How many x in [0, 100] are divisible by 7 and contain a 7? Two rules, so the state is a pair:

```cpp
using S = pair<int, bool>;  // {x mod 7, was there a 7}
auto step = [](S s, int d) { return S{(s.first * 10 + d) % 7, s.second || d == 7}; };
digit_dp(100, S{0, false}, step, [](S s) { return s.first == 0 && s.second; })  // -> 3: 7, 70, 77
```

n as a string (any length); `<ull>` makes the result an unsigned long long (or use `<mint>`):

```cpp
string n = "100000000000000000000";  // 10^20
auto step = [](int cnt, int d) { return cnt + (d == 1); };
digit_dp<ull>(digits_of(n), 0, step, [](int cnt) { return cnt == 0; })  // -> 12157665459056928801ULL: 9^20
```

### `digit_dp_simple`

The written-out version, for digit sums divisible by K = 3:

```cpp
digit_dp_simple(100, 3)  // -> 34
```

**To adapt it**, change the four `EDIT` lines. The inner function `go(pos, sum, tight, started)` returns in how many good
ways we can fill in the digits from position `pos` to the end:

| Argument | Meaning |
| --- | --- |
| `pos` | the position being filled (0 = the first digit of n) |
| `sum` | the state: what we remember about the digits so far, here their sum mod K |
| `tight` | true while all digits so far equal those of n. Then the next digit can be at most `s[pos]`, or x would pass n. Once a smaller digit was placed, x < n for sure and every later digit is free (0..9). For n = 325: after "3" we are tight (next digit 0..2), after "1" we are not (next digit 0..9) |
| `started` | true once a nonzero digit was placed. Before that we are only placing leading zeros (7 is "007"), which are not digits of x. This example doesn't care, but "count the zeros" or "last digit" rules do |

For example, for "no two equal digits in a row" (`last` = 10 means "none yet"):

| Line | Change |
| --- | --- |
| `EDIT 1` | the state is `last`, with 11 values: `memo(len, vector<ll>(11, -1))`, and the first call is `go(go, 0, 10, true, false)` |
| `EDIT 2` | `return 1;` |
| `EDIT 3` | `if (started && d == last) continue;` |
| `EDIT 4` | `int nlast = started \|\| d > 0 ? d : 10;` |

### `digits_of`

The digits, first one first:

```cpp
digits_of(305)  // -> {3, 0, 5}
digits_of(6, 2)  // -> {1, 1, 0}: base 2
```

## [`knapsack.cpp`](knapsack.cpp)

### `subset_sums`

Which sums can be made from some of these numbers? `<20>` = you only care about sums 0..19:

```cpp
auto can = subset_sums<20>({3, 5, 5});
can[13]  // -> true: 3 + 5 + 5
can[7]  // -> false
```

### `k_subset_sums`

The 4 smallest subset sums of {1, 2, 5} (the empty subset has sum 0):

```cpp
k_subset_sums({1, 2, 5}, 4)  // -> {0, 1, 2, 3}
```

### `k_pair_sums`

The 3 smallest sums of one number from each list:

```cpp
k_pair_sums({1, 4}, {10, 20}, 3)  // -> {11, 14, 21}
```

### `bounded_knapsack`

A bag that holds weight 8; 1 item of weight 2 and value 10, 2 items of weight 3 and value 16:

```cpp
vector<int> w{2, 3};
vector<ll> v{10, 16}, c{1, 2};  // values, and how many of each item there are
auto dp = bounded_knapsack(w, v, c, 8);
dp[8]  // -> 42: everything fits
dp[5]  // -> 26: the best for a bag that holds 5
```

## [`profile_dp.cpp`](profile_dp.cpp)

**When to use it:** count (or optimize) something on a grid where one side is small (at most about 15) and each cell only
affects its neighbors.

| Your problem | Use |
| --- | --- |
| cover the grid with pieces (dominoes, tiles) | `profile_dp_simple` |
| choose cells, with a rule about neighbors (no two touch, colors) | `profile_dp_pick` |

**The idea:** decide the cells one at a time, row by row, left to right. Most decided cells no longer matter. The only ones
that do lie along the border between decided and undecided cells, and that border always has m cells, one per column. So
all we remember is one bit per column, together called the **mask**, and `dp[mask]` = the number of ways to decide the
cells so far that lead to this mask. Each new cell turns every old mask into one or more new masks. Bit k of the mask is
`(mask >> k & 1)` and belongs to column k.

### `profile_dp_simple`

Ways to cover a grid with dominoes ('.' = free, '#' = blocked):

```cpp
profile_dp_simple({"...", "..."})  // -> 3
profile_dp_simple({"..#", "#.."})  // -> 1
```

An n x m grid with no blocked cells; put the SMALLER side as the string length:

```cpp
int n = 7, m = 4;
vector<string> g(max(n, m), string(min(n, m), '.'));
profile_dp_simple(g)  // -> 781
```

**What the mask means.** We visit the cells in reading order. When we stand at cell `@` = (i, j), every cell before it is
finished. The mask has one bit for each of these m cells (here m = 5, j = 2, the number is the bit of that cell, and `@`
itself has bit 2):

```text
row i        .  .  @  3  4
row i + 1    0  1
```

Bit = 1 means "already covered by a domino that was placed earlier", bit = 0 means "still empty". After cell (i, j) is
finished, bit j stops describing (i, j) and describes the cell below it, (i + 1, j).

**To adapt it**, change the lines marked `EDIT`. `add(new_mask)` says "this choice leads to `new_mask`", and `rest` is the
mask with bit j set to 0 (the cell below is still empty).

- **Other pieces:** set the bits of the cells that the new piece covers. A 1 x 1 piece is one more choice for an empty
  cell: `add(rest)`.
- **A minimum cost:** `dp` starts at `INF` except `dp[0] = 0`, and `add` becomes
  `nd[to] = min(nd[to], dp[mask] + cost)`. Also fill `nd` with `INF` instead of 0, and skip a mask if `dp[mask]` is `INF`.

### `profile_dp_pick`

Ways to pick free cells so that no two picked cells share a side (picking none counts too):

```cpp
profile_dp_pick({"..", ".."})  // -> 7
profile_dp_pick({"...", "#.#"})  // -> 9
```

**What the mask means.** We visit the cells in reading order. When we stand at cell `@` = (i, j), the mask has one bit for
each of the last m cells that we decided (here m = 5, j = 2, and the number is the bit of that cell):

```text
row i - 1          2  3  4
row i        0  1  @
```

Bit = 1 means "this cell was picked". So bit j is the cell above `@`, and bit j - 1 is the cell to the left of `@`. After
(i, j) is decided, bit j stops describing the cell above and describes (i, j) itself.

**To adapt it**, change the lines marked `EDIT`: at each cell we either skip it or pick it.

- **The largest sum of picked cells:** `dp` starts at `-INF` except `dp[0] = 0`, `add` becomes
  `nd[to] = max(nd[to], dp[mask] + gain)`, where `gain` is `a[i][j]` for pick and 0 for skip, and the answer is the largest
  `dp[mask]`. Also fill `nd` with `-INF` instead of 0, and skip a mask if `dp[mask]` is `-INF`.
- **Another rule about neighbors:** change the condition for picking, using `up` and `left`. Diagonal neighbors need the
  cell above and to the left too, which this mask has already forgotten: keep m + 1 bits for that.

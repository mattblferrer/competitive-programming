# Contest: how to use

A short guide and small working examples for the templates in this folder. The names in each heading are what to give to
[`grab.py`](grab.py), and `// ->` shows the result of that line. Lines starting with `$` are commands, run from the main
folder of the repository.

- [`grab.py`](#grabpy): copy a template with everything it needs
- [`stress.py`](#stresspy): find a test where your solution is wrong
- [`interact.py`](#interactpy-interactorcpp): test a solution to an interactive problem
- [`dbg.h`](#dbgh): print variables while debugging
- [`safe_hash.cpp`](#safe_hashcpp): `SafeMap<>`, `FastMap<>`, `Zobrist`

## [`grab.py`](grab.py)

Copies templates out of this library, with everything they need. For example: read a graph with n vertices and m edges, and
print the number of connected components.

1. Copy the template (`| clip` puts it on the clipboard on Windows; without it, the code is printed):

   ```
   python cpp_templates/contest/grab.py DSU | clip
   ```

2. Copy `new_file.cpp`, paste the template above `solve`, and use it:

   ```cpp
   // ... struct DSU is pasted here ...

   void solve() {
       int n, m;
       cin >> n >> m;
       DSU dsu(n);
       while (m--) {
           int u, v;
           cin >> u >> v;
           dsu.unite(u - 1, v - 1);
       }
       cout << dsu.comps << '\n';
   }
   ```

You can ask for several names at once. It also says what it copied, so here you can see that `edge_coloring` needs
`HopcroftKarp`:

```
$ python cpp_templates/contest/grab.py dijkstra get_path | clip
graphs/shortest_paths.cpp: dijkstra
graphs/shortest_paths.cpp: get_path

$ python cpp_templates/contest/grab.py edge_coloring | clip
graphs/matching.cpp: HopcroftKarp
graphs/matching.cpp: edge_coloring
```

## [`stress.py`](stress.py)

**When to use it:** you get Wrong Answer and can't find the test. It needs three programs. For example: given n numbers,
find the largest sum of a nonempty subarray.

`sol.cpp`, your solution (this one is wrong, it never starts a new subarray):

```cpp
void solve() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (ll &x : a) cin >> x;

    ll best = -INF, cur = 0;
    for (ll x : a) {
        cur += x;  // should be cur = max(cur + x, x)
        best = max(best, cur);
    }
    cout << best << '\n';
}
```

`brute.py`, slow but surely right:

```python
n = int(input())
a = list(map(int, input().split()))
print(max(sum(a[i:j]) for i in range(n) for j in range(i + 1, n + 1)))
```

`gen.cpp`, a copy of [`stress_gen.cpp`](stress_gen.cpp) with `main` changed to print a random test. Keep the numbers small:

```cpp
int n = rnd(1, 10);
vector<ll> a = rnd_array(n, -10, 10);
cout << n << '\n';
for (int i = 0; i < n; i++) cout << a[i] << " \n"[i == n - 1];
```

Now run it. The `.cpp` files are compiled for you:

```
$ python cpp_templates/contest/stress.py sol.cpp brute.py gen.cpp
seed 1 wrong answer
--- input ---
9
-1 8 2 -1 -10 10 8 -8 -3
--- solution ---
16
--- brute force ---
18
```

That test is still long. `--smallest` tries all 1000 seeds and shows the smallest failing test instead:

```
$ python cpp_templates/contest/stress.py sol.cpp brute.py gen.cpp --smallest
seed 39 wrong answer (smallest failing input found)
--- input ---
2
-1 2
--- solution ---
1
--- brute force ---
2
```

More options:

```
python cpp_templates/contest/stress.py sol.cpp brute.py gen.cpp 39          only seed 39, to check a fix
python cpp_templates/contest/stress.py sol.cpp brute.py gen.cpp 1 5000      seeds 1 to 5000
python cpp_templates/contest/stress.py sol.cpp brute.py gen.cpp --eps 1e-6  for decimal answers
```

If it prints `OK`, no seed failed: try a different kind of test in `gen.cpp`. If the failing test is a graph, paste it into
[`graph_visualizer.html`](../../tools/graph_visualizer.html).

## [`interact.py`](interact.py), [`interactor.cpp`](interactor.cpp)

**When to use it:** interactive problems. The interactor plays the judge. For example: guess a hidden number from 1 to n; you
print `? y`, and the answer is `<`, `>` or `=` (the hidden number is below, above or equal to y).

`sol.cpp`, your solution:

```cpp
void solve() {
    ll n;
    cin >> n;
    ll lo = 1, hi = n;
    while (lo < hi) {
        ll mid = (lo + hi) / 2;
        cout << "? " << mid << endl;  // endl, because every query must be flushed
        char c;
        cin >> c;
        if (c == '>') lo = mid + 1;
        else hi = mid;
    }
    cout << "! " << lo << endl;
}
```

[`interactor.cpp`](interactor.cpp) already plays this game. For another problem, copy it and change `main`. Here n was changed
to at most 10, which keeps the output short.

Compile both, then run seeds 1 to 100:

```
$ g++ -std=gnu++20 -O2 sol.cpp -o sol
$ g++ -std=gnu++20 -O2 interactor.cpp -o interactor
$ python cpp_templates/contest/interact.py ./sol ./interactor 1 100
seed 1: OK (ok: 3 queries)
...
seed 100: OK (ok: 3 queries)
```

If a seed fails, it stops there and prints the conversation. `>` is what your solution printed, `<` is what it got. This is
with a wrong solution that stops while two numbers are still possible:

```
seed 1: rejected by the interactor (exit code 1) (wrong answer: answered 6, hidden number was 7)
< 9
> ? 5
< >
> ? 7
< =
> ? 6
< >
> ! 6
```

`time limit exceeded` usually means a missing flush. Add `-v` to see the conversation of the seeds that pass too. For a
Python solution, use `"python sol.py"` in place of `./sol`.

## [`dbg.h`](dbg.h)

`new_file.cpp` includes it, so `dbg(...)` prints variables with their line number, but only on your computer:

```cpp
int n = 3;
vector<int> a{3, 1, 2};
map<string, pair<int, int>> pos{{"x", {1, 2}}};
vector<vector<int>> dp{{0, 1, 3}, {2, 2, 5}};
dbg(n, a);
dbg(pos, a[0] + a[1]);
dbg(dp);
```

```
[28] n = 3, a = {3, 1, 2}
[29] pos = {("x", (1, 2))}, a[0] + a[1] = 4
[30] dp = {
  0: {0, 1, 3}
  1: {2, 2, 5}
}
```

It's on when you compile with `-DLOCAL` and tell g++ where the file is:

```
g++ -std=gnu++20 -DLOCAL -Icpp_templates/contest sol.cpp -o sol
```

Without `-DLOCAL`, like on a judge, `dbg` does nothing, so you can submit without removing it.

## [`safe_hash.cpp`](safe_hash.cpp)

`FastMap` is the fastest. `SafeMap` and `SafeSet` work exactly like `unordered_map` and `unordered_set`. A plain
`unordered_map` can be hacked with special inputs that make it very slow; these can't.

### `SafeMap<>`, `SafeSet<>`

Keys can be integers or pairs of integers:

```cpp
SafeMap<ll, int> count;
for (ll x : {5, 7, 5}) count[x]++;
count[5]  // -> 2
SafeSet<pll> seen;
seen.insert({1, 2});
seen.count({1, 2})  // -> 1
```

### `FastMap<>`

No count(), so use find:

```cpp
FastMap<ll, int> count;
for (ll x : {5, 7, 5}) count[x]++;
count[5]  // -> 2
(count.find(8) != count.end())  // -> false: is 8 in the map?
```

### `Zobrist`

Do two ranges hold the same numbers, in any order?

```cpp
Zobrist z;
vector<ull> h = z.sum_prefix({1, 2, 3, 2, 1});
h[3] - h[0] == h[5] - h[2]  // -> true: {1, 2, 3} and {3, 2, 1}
h[2] - h[0] == h[3] - h[1]  // -> false: {1, 2} and {2, 3}
```

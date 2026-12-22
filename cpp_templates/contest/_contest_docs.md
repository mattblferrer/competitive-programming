# Contest: how to use

A short guide and small working examples for the templates in this folder. The names in each heading are what to give to
[`grab.py`](grab.py), and `// ->` shows the result of that line. The other tools here (`grab.py`,
`stress.py`, `interact.py`, ...) are explained in
[`cpp_templates/README.md`](../README.md#contest).

- [`safe_hash.cpp`](#safe_hashcpp): `SafeMap<>`, `FastMap<>`, `Zobrist`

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

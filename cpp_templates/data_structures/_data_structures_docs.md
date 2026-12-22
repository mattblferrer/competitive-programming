# Data Structures: how to use

A short guide and small working examples for the templates in this folder. The names in each heading are what to give to
[`grab.py`](../contest/grab.py), and `// ->` shows the result of that line. For a list of everything here with its complexity, see
[`cpp_templates/README.md`](../README.md#data-structures).

- [`dsu.cpp`](#dsucpp): `DSU`, `PotentialDSU`, `PersistentArray`, `PersistentDSU`, `RollbackDSU`, `OfflineDynamic`, `QueueUndo`
- [`fenwick.cpp`](#fenwickcpp): `Fenwick`, `RangeAddFenwick`, `RangeSumFenwick`, `Fenwick2D`, `rect_add_rect_sum`
- [`sparse_table.cpp`](#sparse_tablecpp): `SparseTable`, `SparseTable2D`, `DisjointSparseTable`
- [`segment_tree.cpp`](#segment_treecpp): `SegTree`, `LazySegTree`, `rect_union_area`, `SegTree2D`, `DynamicSegTree`, `SegTreeBeats`, `SortableSegTree`, `MergeSegTree`
- [`wavelet.cpp`](#waveletcpp): `WaveletMatrix`, `MergeSortTree`
- [`treap.cpp`](#treapcpp): `ImplicitTreap`, `IndexedSet`
- [`offline.cpp`](#offlinecpp): `mo`, `mo_updates`, `mo_rollback`, `mo_tree`, `range_inversions`, `range_mex`, `binomial_prefix_sums`, `cdq_dominance`
- [`misc.cpp`](#misccpp): `Compressor`, `MinStack`, `MinQueue`, `FoldDeque`, `nearest_smaller`, `max_rectangle`, `PersistentQueue`, `BitMultiset`, `FastSet`, `RangeMode`, `IntervalMap`, `IntervalSet`, `PrefixSum2D`, `Difference2D`
- [`monoids.cpp`](#monoidscpp): `SegTree`, `LazySegTree`
- [`persistent_segment_tree.cpp`](#persistent_segment_treecpp): `PersistentSegTree`, `PersistentLazySegTree`, `LeqCounter`, `UniqueCounter`, `PathKth`

## [`dsu.cpp`](dsu.cpp)

| You need to ... | Use |
| --- | --- |
| only merge groups | `DSU` |
| store facts like "u is x more than v" | `PotentialDSU` |
| undo the newest merge | `RollbackDSU` |
| handle edges that appear and disappear, all known in advance | `OfflineDynamic` |
| go back to any old version | `PersistentDSU` |

### `DSU`

Merge groups and ask whether two things are in the same group:

```cpp
DSU d(5);          // 0, 1, 2, 3, 4, each in its own group
d.unite(0, 1);  // -> true: they were in different groups
d.unite(1, 2);
d.unite(0, 2);  // -> false: already together
d.same(0, 2)  // -> true
d.size(1)  // -> 3
d.comps  // -> 3: groups {0, 1, 2}, {3}, {4}
```

### `PotentialDSU`

Facts like "0 is 5 more than 1"; ask for differences, and find facts that contradict earlier ones:

```cpp
PotentialDSU<ll> d(3);
d.unite(0, 1, 5);        // value(0) - value(1) = 5
d.unite(1, 2, -2);       // value(1) - value(2) = -2
d.diff(0, 2)  // -> 3: only ask this when d.same(0, 2)
d.unite(0, 2, 7)  // -> false: contradicts the facts above (and is ignored)
```

### `PersistentArray`

Every change makes a new version, and all versions can still be read:

```cpp
PersistentArray<int> a({10, 20, 30});
int v0 = a.root, v1 = a.set(v0, 1, 99);
a.get(v0, 1)  // -> 20
a.get(v1, 1)  // -> 99
```

### `PersistentDSU`

The same idea for a DSU:

```cpp
PersistentDSU d(3);
int v1 = d.unite(0, 0, 1);  // version 0 plus the edge 0 - 1
int v2 = d.unite(0, 1, 2);  // version 0 plus the edge 1 - 2
d.same(v1, 0, 1)  // -> true
d.same(v2, 0, 1)  // -> false
```

### `RollbackDSU`

Undo the newest merges:

```cpp
RollbackDSU d(3);
int s = d.snapshot();  // remember this moment
d.unite(0, 1);
d.rollback(s);         // back to that moment
d.same(0, 1)  // -> false
```

### `OfflineDynamic`, `RollbackDSU`

Edges that exist only for some time; how many components are there at each time?

```cpp
RollbackDSU d(3);
OfflineDynamic od(4, d);  // times 0, 1, 2, 3
od.add(0, 2, {0, 1});     // edge 0 - 1 exists at times 0 and 1 (2 is not included)
od.add(1, 4, {1, 2});     // edge 1 - 2 exists at times 1, 2, 3
vector<int> comps(4);
od.solve([&](int t) { comps[t] = d.comps; });  // called once per time, with exactly the right edges in d
comps  // -> {2, 1, 2, 2}
```

### `OfflineDynamic`, `SumDSU`

The same with a value on each vertex, asking for the sum of a component:

```cpp
SumDSU d({1, 10, 100});
OfflineDynamic od(2, d);
od.add(0, 2, {0, 0, 1});  // edge 0 - 1 at times 0 and 1
od.add(1, 2, {1, 2, 5});  // vertex 2 is worth 5 more at time 1
vector<ll> ans(2);
od.solve([&](int t) { ans[t] = t == 0 ? d.component_sum(0) : d.component_sum(2); });
ans  // -> {11, 105}
```

### `QueueUndo`, `RollbackDSU`

A sliding window of edges, removing the OLDEST edge each time:

```cpp
RollbackDSU d(3);
QueueUndo q(d);
q.push({0, 1});
q.push({1, 2});
q.pop();  // removes the edge 0 - 1
d.same(0, 1)  // -> false
d.same(1, 2)  // -> true
```

## [`fenwick.cpp`](fenwick.cpp)

| You need to ... | Use |
| --- | --- |
| change one element, sum a range | `Fenwick` |
| add to a range, read one element | `RangeAddFenwick` |
| add to a range, sum a range | `RangeSumFenwick` |

All ranges are `[l, r)`: `l` is included, `r` is not.

### `Fenwick`

Change single elements, sum a range:

```cpp
Fenwick<> f(vector<ll>{5, 1, 4, 2});  // or Fenwick<> f(4) for four zeros
f.sum(1, 3)  // -> 5: a[1] + a[2]
f.add(2, 10);  // a[2] += 10
f.sum(3)  // -> 20: a[0] + a[1] + a[2]
f.set(0, 7);  // a[0] = 7
f.get(0)  // -> 7
```

As a multiset of small numbers: f counts how often each value is present:

```cpp
Fenwick<> f(100);                // values 0..99
for (ll x : {5, 7, 7}) f.add(x, 1);
f.sum(7)  // -> 1: how many are < 7
f.lower_bound(2)  // -> 7: the 2nd smallest (1 = the smallest)
```

### `RangeAddFenwick`

Add to a range, read one element:

```cpp
RangeAddFenwick<> f(5);
f.add(1, 4, 10);  // a[1], a[2], a[3] += 10
f.get(3)  // -> 10
f.get(4)  // -> 0
```

### `RangeSumFenwick`

Add to a range, sum a range:

```cpp
RangeSumFenwick<> f(5);
f.add(1, 4, 10);
f.sum(0, 3)  // -> 20
```

### `Fenwick2D`

Add weight to points, sum a rectangle; all points must be given at the start, coordinates can be huge:

```cpp
Fenwick2D f({{1, 1}, {5, 1000000000}});
f.add(1, 1, 3);
f.add(5, 1000000000, 4);
f.sum(0, 0, 5, 2000000000)  // -> 3: 0 <= x < 5 and 0 <= y < 2e9
```

### `rect_add_rect_sum`

All rectangle adds first, then all rectangle sums; {x from, y from, x to, y to}, ends not included:

```cpp
rect_add_rect_sum({{0, 0, 2, 2, 5}}, {{0, 0, 10, 10}, {1, 1, 10, 10}}, 1000000007)  // -> {20, 5}
```

## [`sparse_table.cpp`](sparse_table.cpp)

Both are for arrays that never change. If yours does, use `SegTree` from [`segment_tree.cpp`](#segment_treecpp).

| You want the ... | Use |
| --- | --- |
| min, max or gcd of ranges | `SparseTable` |
| sum, product or anything else of ranges | `DisjointSparseTable` |

The part in `< >` says what to compute: `MinM`, `MaxM`, `GcdM`, `SumM`, ... are in [`monoids.cpp`](#monoidscpp).

### `SparseTable`, `MinM`

Smallest element of a range [l, r):

```cpp
SparseTable<MinM> t(vector<ll>{5, 1, 4, 2});
t.query(0, 2)  // -> 1
t.query(2, 4)  // -> 2
```

### `SparseTable2D`, `MaxM`

Largest element of a rectangle: rows [r1, r2), columns [c1, c2):

```cpp
SparseTable2D<MaxM> t(vector<vector<ll>>{{1, 2, 3}, {4, 5, 6}});
t.query(0, 0, 2, 2)  // -> 5: arguments are r1, c1, r2, c2
```

### `DisjointSparseTable`, `SumM`

Any associative operation:

```cpp
DisjointSparseTable<SumM> t(vector<ll>{5, 1, 4, 2});
t.query(1, 4)  // -> 7
```

## [`segment_tree.cpp`](segment_tree.cpp)

| You need to ... | Use |
| --- | --- |
| change one element, ask about a range | `SegTree` |
| change a whole range | `LazySegTree` |
| use positions up to 1e18 | `DynamicSegTree` |
| do `a[i] = min(a[i], x)` on a range, with sums | `SegTreeBeats` |
| keep one tree per vertex and merge them | `MergeSegTree` |

All ranges are `[l, r)`: `l` is included, `r` is not. Indices start at 0.

### What to put in `SegTree< >`: a monoid

`SegTree` needs to know what to compute. That is a small struct called a monoid with three things:

| Part | Meaning |
| --- | --- |
| `T` | what a segment stores |
| `id()` | the value of an empty segment: 0 for sums, +infinity for min, -infinity for max |
| `op(a, b)` | combines a left segment `a` with the segment `b` right after it |

`Monoid` in this file is the sum. [`monoids.cpp`](#monoidscpp) has many ready ones: `MinM`, `MaxM`, `GcdM`, `XorM`,
`MaxSub` (best subarray), ...

### What to put in `LazySegTree< >`: a spec

`LazySegTree` needs a monoid plus how a range update works. That struct is called a spec, with four more things:

| Part | Meaning |
| --- | --- |
| `F` | what an update is, e.g. the number to add |
| `fid()` | the update that does nothing: 0 for "add 0" |
| `apply(f, x)` | the new value of a segment `x` after update `f` hits all its elements |
| `compose(f, g)` | one update that does the same as `g` first and then `f` |

`apply` only sees the segment's value, so `T` must hold all it needs. To add `f` to a sum you need the length of the
segment (the sum grows by `f * length`), which is why `Spec` stores `{sum, length}` and a single element is `{x, 1}`,
**not** `{x, 0}`. [`monoids.cpp`](#monoidscpp) has ready specs: `AddMin`, `AddMax`, `SetAdd` (assign and add; sum, min,
max), `AffineSum` (x -> ax + b), ...

### `SegTree`, `Monoid`

Point changes and range sums:

```cpp
SegTree<Monoid> s(vector<ll>{5, 1, 4, 2});  // or SegTree<Monoid> s(4) for four zeros
s.query(1, 3)  // -> 5: a[1] + a[2]
s.set(2, 10);  // a[2] = 10 (to add, use s.set(2, s.get(2) + x))
s.all()  // -> 18
s.max_right(0, [](ll sum) { return sum <= 6; })  // -> 2: a[0..2) is the longest prefix with sum <= 6
```

### `SegTree`

With your own monoid. A segment stores {largest, second largest}:

```cpp
struct Top2 {
    using T = pll;
    static T id() { return {-INF, -INF}; }
    static T op(const T &a, const T &b) {
        array<ll, 4> v{a.first, a.second, b.first, b.second};
        sort(v.rbegin(), v.rend());
        return {v[0], v[1]};
    }
};
vector<ll> a{5, 1, 4, 2};
vector<pll> leaves;
for (ll x : a) leaves.push_back({x, -INF});  // each element as a segment of length 1
SegTree<Top2> s(leaves);
s.query(1, 4)  // -> {4, 2}
```

### `LazySegTree`, `Spec`

Add to a range, sum a range:

```cpp
LazySegTree<Spec> s(vector<pll>{{5, 1}, {1, 1}, {4, 1}, {2, 1}});  // {value, length 1}
LazySegTree<Spec> zeros(4, {0, 1});  // four zeros; LazySegTree<Spec> zeros(4) would be wrong (length 0)
s.update(1, 4, 10);  // a[1], a[2], a[3] += 10
s.query(0, 2).first  // -> 16: 5 + 11
s.set(0, {7, 1});    // a[0] = 7
s.all().first  // -> 44
```

### `LazySegTree`, `AddMin`

Add to a range, minimum of a range (from `monoids.cpp`; min needs no length):

```cpp
LazySegTree<AddMin> s(vector<ll>{5, 1, 4, 2});
s.update(0, 2, 3);
s.query(0, 4)  // -> 2
```

### `LazySegTree`, `SetAdd`

Set a range to a value, or add to a range; sum, min and max (from `monoids.cpp`):

```cpp
LazySegTree<SetAdd> s(4, SetAdd::leaf(0));  // four zeros; leaf(x) makes a single element
s.update(0, 3, {0, 5});  // {0, v} sets the range to v
s.update(2, 4, {1, 1});  // {1, v} adds v to the range
s.query(0, 4).sum  // -> 17: 5, 5, 6, 1
```

### `rect_union_area`

Total area covered by rectangles {x from, y from, x to, y to}:

```cpp
rect_union_area({{0, 0, 2, 2}, {1, 1, 3, 3}})  // -> 7
```

### `SegTree2D`, `Monoid`

Change one cell, sum a rectangle: rows [r1, r2), columns [c1, c2):

```cpp
SegTree2D<Monoid> s(3, 3);  // zeros, or give it a grid
s.set(1, 1, 5);
s.query(0, 0, 2, 2)  // -> 5: arguments are r1, c1, r2, c2
```

### `DynamicSegTree`, `Monoid`

Like `SegTree`, for a huge range of positions (only the used ones take memory):

```cpp
DynamicSegTree<Monoid> s(0, 1000000000000);  // positions 0 <= p < 10^12
s.set(999999999999, 5);
s.update(3, 2);  // a[3] = op(a[3], 2), so += 2 for sums
s.query(0, 1000000000000)  // -> 7
```

### `SegTreeBeats`

a[i] = min(a[i], x), a[i] = max(a[i], x) and a[i] += x on a range; sum, min and max of a range:

```cpp
SegTreeBeats s({5, 1, 4, 2});
s.chmin(0, 4, 3);  // 3 1 3 2
s.sum(0, 4)  // -> 9
s.add(0, 2, 1);  // 4 2 3 2
s.max_val(1, 4)  // -> 3
```

### `SortableSegTree`, `SumM`

Sort any range by key, fold any range; keys are different integers in [0, K):

```cpp
vector<int> key{3, 1, 2};
vector<ll> val{30, 10, 20};
SortableSegTree<SumM> s(5, key, val);  // K = 5
s.sort(0, 3);  // now the keys are 1, 2, 3; s.sort(0, 3, true) sorts downward
s.query(0, 2)  // -> 30: 10 + 20
```

### `MergeSegTree`, `SumM`

Many small trees in one pool; a tree is just an int (its root), and 0 is an empty tree:

```cpp
MergeSegTree<SumM> pool(10);  // positions 0..9
int x = pool.add(0, 3, 1);    // a new tree with a[3] = 1
int y = pool.add(0, 3, 1);    // another one
y = pool.add(y, 7, 1);        // add to y: always store the result
x = pool.merge(x, y);         // x now holds both, and y must not be used anymore
pool.query(x, 0, 5)  // -> 2: a[3] = 2
```

## [`wavelet.cpp`](wavelet.cpp)

The array never changes and queries are about `a[l..r)`: `l` is included, `r` is not. Use `WaveletMatrix` unless you want
to edit the structure to do something else.

### `WaveletMatrix`

k-th smallest, and counting values in a range:

```cpp
WaveletMatrix w({5, 1, 4, 1, 3});
w.kth(0, 5, 0)  // -> 1: the smallest (k = 0)
w.kth(1, 5, 2)  // -> 3: 1 1 3 4, so k = 2 is 3
w.count_less(0, 3, 5)  // -> 2: 1 and 4
w.count_eq(0, 5, 1)  // -> 2
w.count_range(0, 5, 3, 5)  // -> 2: values 3 <= x < 5
```

### `MergeSortTree`

Only counting, but easy to change:

```cpp
MergeSortTree t({5, 1, 4, 1, 3});
t.count_less(0, 3, 5)  // -> 2
t.count_range(0, 5, 3, 5)  // -> 2
```

## [`treap.cpp`](treap.cpp)

### `ImplicitTreap`

An array where you can insert, erase, move and reverse anywhere, in O(log n). `ImplicitTreap<S>` needs to know what a range
query computes and what a range update does: `S` is a spec like `LazySegTree`'s (see
[`segment_tree.cpp`](#segment_treecpp) and [`monoids.cpp`](#monoidscpp)). If you need no range update, wrap a monoid:
`NoUpdate<SumM>`.

### `ImplicitTreap`, `NoUpdate`, `SumM`

Insert, erase, reverse and range sums:

```cpp
ImplicitTreap<NoUpdate<SumM>> t;
for (int i = 0; i < 5; i++) t.insert(i, i * 10);  // 0 10 20 30 40; insert(position, value)
t.erase(0);          // 10 20 30 40
t.reverse(0, 3);     // 30 20 10 40
t.query(0, 2)  // -> 50: 30 + 20
t.move(0, 2, 2);     // 10 40 30 20: cut out positions 0 and 1, paste them at the end
t.get(0)  // -> 10
```

### `ImplicitTreap`, `SetAdd`

With range updates (assign or add):

```cpp
ImplicitTreap<SetAdd> t;
for (int i = 0; i < 4; i++) t.insert(i, SetAdd::leaf(1));  // leaf(x) makes a single element
t.update(1, 3, {1, 5});  // add 5 to positions 1 and 2
t.query(0, 4).sum  // -> 14
```

### `IndexedSet`

A std::set that also knows positions:

```cpp
IndexedSet<int> s;
for (int x : {10, 30, 20}) s.insert(x);
*s.find_by_order(0)  // -> 10: the smallest
s.order_of_key(25)  // -> 2: how many are < 25
```

With repeated values, store {value, a different id for each copy}:

```cpp
IndexedSet<pair<int, int>> s;
s.insert({7, 0}), s.insert({7, 1}), s.insert({9, 2});
s.order_of_key({9, -1})  // -> 2: how many values are < 9
s.erase(s.lower_bound({7, -1}));  // removes one copy of 7
s.size()  // -> 2
```

## [`offline.cpp`](offline.cpp)

Offline means: read all queries first, answer them in a clever order, print at the end.

**Mo's algorithm** answers "something about `a[l..r)`" for many ranges. It keeps a window and moves its ends one step at a
time, and you write what happens at each step:

| Function | What it does |
| --- | --- |
| `add(i)` | `a[i]` enters the window |
| `remove(i)` | `a[i]` leaves the window |
| `get()` | returns the answer for the current window |

Everything they need (counters, the array) is an ordinary variable outside. Good for n, q up to about 2e5.

| Your problem | Use |
| --- | --- |
| `add` is easy to undo | `mo` |
| elements also change between queries | `mo_updates` |
| easy to add but hard to remove (max, DSU) | `mo_rollback` |
| paths in a tree instead of ranges | `mo_tree` |

### `mo`

Number of different values in each range:

```cpp
vector<int> a{1, 2, 1, 3}, cnt(10);  // cnt[x] = how many x are in the window
int distinct = 0;
auto add = [&](int i) { distinct += cnt[a[i]]++ == 0; };
auto remove = [&](int i) { distinct -= --cnt[a[i]] == 0; };
auto get = [&] { return distinct; };
mo(4, {{0, 3}, {1, 4}}, add, remove, get)  // -> {2, 3}: ranges [0, 3) and [1, 4)
```

### `mo_updates`

The same, with changes a[p] = x between queries; a query {l, r, t} means "after the first t changes":

```cpp
vector<int> a{1, 2, 1, 3}, cnt(10);
vector<pair<int, int>> ch{{0, 3}};  // change 0: a[0] = 3
int distinct = 0;
auto add = [&](int i) { distinct += cnt[a[i]]++ == 0; };
auto remove = [&](int i) { distinct -= --cnt[a[i]] == 0; };
auto toggle = [&](int j, int l, int r) {  // do change j, or undo it if it was done (swapping does both)
    auto &[p, x] = ch[j];
    bool inside = l <= p && p < r;  // the window is [l, r)
    if (inside) remove(p);
    swap(a[p], x);
    if (inside) add(p);
};
mo_updates(4, {{0, 3, 0}, {0, 4, 1}}, add, remove, toggle, [&] { return distinct; })  // -> {2, 3}
```

### `mo_rollback`, `RollbackDSU`

Number of components if only the edges l..r-1 are used:

```cpp
vector<pair<int, int>> e{{0, 1}, {1, 2}, {0, 2}};
RollbackDSU d(3);
auto add = [&](int i) { d.unite(e[i].first, e[i].second); };
auto snapshot = [&] { return d.snapshot(); };
auto rollback = [&](int s) { d.rollback(s); };
mo_rollback(3, {{0, 1}, {0, 3}}, add, snapshot, rollback, [&] { return d.comps; })  // -> {2, 1}
```

### `mo_tree`

Number of different values on tree paths; add(v) and remove(v) get a vertex:

```cpp
vector<vector<int>> adj{{1, 2}, {0}, {0}};  // edges 0 - 1 and 0 - 2
vector<int> a{7, 8, 8}, cnt(10);
int distinct = 0;
auto add = [&](int v) { distinct += cnt[a[v]]++ == 0; };
auto remove = [&](int v) { distinct -= --cnt[a[v]] == 0; };
mo_tree(adj, {{1, 2}, {1, 1}}, add, remove, [&] { return distinct; })  // -> {2, 1}
```

### `range_inversions`

Pairs i < j in the range with a[i] > a[j]:

```cpp
range_inversions({3, 1, 2}, {{0, 3}, {1, 3}})  // -> {2, 0}
```

### `range_mex`

Smallest integer >= 0 that is missing from the range:

```cpp
range_mex({0, 1, 3}, {{0, 3}, {1, 3}})  // -> {2, 0}
```

### `binomial_prefix_sums`

C(n, 0) + C(n, 1) + ... + C(n, k) for each query {n, k}:

```cpp
binomial_prefix_sums({{5, 2}, {4, 4}}, 1000000007)  // -> {16, 16}
```

### `cdq_dominance`

In time order, add points with weights, and ask for the sum over x' < x and y' < y:

```cpp
vector<CDQOp> ops{{1, 1, 10, false},   // add weight 10 at (1, 1)
                  {5, 5, 0, true},     // ask: sum of weights with x' < 5 and y' < 5
                  {4, 2, 7, false},    // add weight 7 at (4, 2)
                  {5, 5, 0, true}};    // ask again
cdq_dominance(ops)  // -> {0, 10, 0, 17}: one number per op, 0 for the adds
```

## [`misc.cpp`](misc.cpp)

### `Compressor`

Replace huge values by their rank 0, 1, 2, ... (coordinate compression):

```cpp
Compressor<ll> c({100, 5, 100, 7});  // keeps 5, 7, 100
c.id(100)  // -> 2
c.val(0)  // -> 5
c.size()  // -> 3
```

### `MinStack`

A stack that knows its minimum:

```cpp
MinStack s;
s.push(3), s.push(1), s.push(2);
s.min()  // -> 1
```

### `MinQueue`

A queue that knows its minimum, e.g. the minimum of every window of length 2:

```cpp
MinQueue q;
vector<ll> a{4, 2, 5}, res;
for (int i = 0; i < 3; i++) {
    q.push(a[i]);
    if (i >= 2) q.pop();             // a[i - 2] leaves the window
    if (i >= 1) res.push_back(q.min());
}
res  // -> {2, 2}
```

### `FoldDeque`, `GcdM`

The same for any monoid (`monoids.cpp`), with pushes and pops at both ends:

```cpp
FoldDeque<GcdM> d;
d.push_back(12), d.push_back(18), d.push_front(8);
d.fold()  // -> 2: gcd(8, 12, 18)
d.pop_front();
d.fold()  // -> 6
```

### `nearest_smaller`

For each i, the closest smaller element on the left (<=) and on the right (<), as indices:

```cpp
auto [l, r] = nearest_smaller(vector<ll>{2, 1, 3});
l  // -> {-1, -1, 1}: -1 = none
r  // -> {1, 3, 3}: 3 = n = none
```

### `max_rectangle`

Largest rectangle inside a histogram:

```cpp
max_rectangle({2, 1, 5, 6, 2, 3})  // -> 10
```

### `PersistentQueue`

Every push and pop makes a new version, and old versions still work:

```cpp
PersistentQueue<int> q;
int v1 = q.push(0, 5);   // version 0 is the empty queue
int v2 = q.push(v1, 6);  // 5 6
int v3 = q.pop(v2);      // 6
q.front(v3)  // -> 6
q.front(v2)  // -> 5
```

### `BitMultiset`

A multiset of integers in [0, 2^BITS) that knows positions:

```cpp
BitMultiset<10> s;  // values 0..1023
s.insert(5), s.insert(5), s.insert(9);
s.nth(1)  // -> 5: sorted, position 1
s.rank(9)  // -> 2: how many are < 9
```

### `FastSet`

A set of integers in [0, n) with "next one" and "previous one":

```cpp
FastSet s(100);
s.insert(10), s.insert(50);
s.next(11)  // -> 50: smallest element >= 11
s.prev(9)  // -> -1: largest element <= 9, there is none
```

### `RangeMode`

Most frequent value of a range [l, r), and how often it occurs:

```cpp
RangeMode m({1, 2, 2, 3});
m.query(0, 4)  // -> {2, 2}
```

### `IntervalMap`

Set whole ranges to a value, then walk over the runs of equal values:

```cpp
IntervalMap<int> m(0, 10, 7);  // positions 0..9 are all 7
m.assign(2, 5, 1);             // positions 2, 3, 4 become 1
m.get(4)  // -> 1
ll sum = 0;
m.for_each(0, 6, [&](ll a, ll b, int &x) { sum += (b - a) * x; });  // runs [0, 2), [2, 5), [5, 6)
sum  // -> 24: 2 * 7 + 3 * 1 + 1 * 7
```

### `IntervalSet`

A set of integers given as ranges:

```cpp
IntervalSet s;
s.add(1, 5), s.add(5, 8);  // 1..7
s.remove(3, 4);
s.len  // -> 6
s.next_free(1)  // -> 3: smallest integer >= 1 that is not in the set
```

### `PrefixSum2D`

Sums of rectangles in a grid that never changes: rows [r1, r2), columns [c1, c2):

```cpp
PrefixSum2D<> p(vector<vector<ll>>{{1, 2, 3}, {4, 5, 6}});
p.sum(0, 1, 2, 3)  // -> 16: arguments are r1, c1, r2, c2
```

### `Difference2D`

Add to many rectangles, then read the final grid once:

```cpp
Difference2D<> d(2, 3);
d.add(0, 1, 2, 3, 5);  // add 5 to rows 0..1, columns 1..2
d.grid()  // -> {{0, 5, 5}, {0, 5, 5}}
```

## [`monoids.cpp`](monoids.cpp)

These structs say **what** a segment tree computes. Put one between the `< >`, e.g. `SegTree<MinM>` or
`LazySegTree<AddMin>`. `SegTree`, `LazySegTree`, `SparseTable`, `ImplicitTreap`, ... all take them. What `T`, `id`, `op`,
`F`, `apply` and `compose` mean is explained in [`segment_tree.cpp`](#segment_treecpp).

- **Point changes** (`SegTree`): `SumM`, `MinM`, `MaxM`, `GcdM`, `XorM`, `MinIdx`, `MinCount`, `MaxSub`, `Brackets`,
  `Hash`, `AffineComp`, `MatProd`
- **Range changes** (`LazySegTree`): `AddMin`, `AddMax`, `AddMinCount`, `SetAdd`, `AffineSum`, `AddSumSq`, `PolyAddSum`,
  `XorSum`, `BitRuns`, `SetMaxSub`

**How to build the leaves:** if the struct has `leaf()`, every element must be made with it: `a[i]` becomes
`M::leaf(a[i])`. Otherwise use `a[i]` itself, or what the comment above the struct says.

### `SegTree`, `MinM`

Minimum of a range:

```cpp
SegTree<MinM> s(vector<ll>{5, 1, 4});
s.query(1, 3)  // -> 1
```

### `SegTree`, `MinIdx`

Minimum and where it is; leaves are {a[i], i}:

```cpp
SegTree<MinIdx> s(vector<pll>{{5, 0}, {1, 1}, {1, 2}});
s.query(0, 3)  // -> {1, 1}: value 1 at index 1
```

### `SegTree`, `MinCount`

Minimum and how often it occurs; leaves are {a[i], 1}:

```cpp
SegTree<MinCount> s(vector<pll>{{5, 1}, {1, 1}, {1, 1}});
s.query(0, 3)  // -> {1, 2}
```

### `SegTree`, `MaxSub`

Largest sum of consecutive elements (at least one) inside a range:

```cpp
vector<MaxSub::T> leaves;
for (ll x : {2, -5, 3, 4}) leaves.push_back(MaxSub::leaf(x));
SegTree<MaxSub> s(leaves);
s.query(0, 4).best  // -> 7
```

### `SegTree`, `Brackets`

Is a range of a bracket string balanced?

```cpp
vector<pll> leaves;
for (char c : string("(())(")) leaves.push_back(Brackets::leaf(c));
SegTree<Brackets> s(leaves);
s.query(0, 4)  // -> {0, 0}: balanced
s.query(0, 5)  // -> {0, 1}: one '(' is left open
```

### `SegTree`, `Hash`, `ModInt`

Is a range a palindrome, while letters change?

```cpp
using H = Hash<ModInt<(1LL << 61) - 1>>;
vector<H::T> leaves;
for (char c : string("abab")) leaves.push_back(H::leaf(c));
SegTree<H> s(leaves);
auto x = s.query(0, 3), y = s.query(0, 4);
x.h == x.r  // -> true: "aba"
y.h == y.r  // -> false: "abab"
```

### `SegTree`, `AffineComp`

Apply the functions x -> a x + b at positions l, l + 1, ..., r - 1 one after another:

```cpp
using A = AffineComp<ll>;  // use a ModInt instead of ll if the numbers get large
SegTree<A> s(vector<pll>{{2, 1}, {3, 0}});  // 2x + 1, then 3x
A::eval(s.query(0, 2), 5)  // -> 33: 5 -> 11 -> 33
```

### `SegTree`, `MatProd`

Product of 2 x 2 matrices over a range, e.g. a small DP whose steps change:

```cpp
using M = MatProd<ll, 2>;
M::T fib{{{1, 1}, {1, 0}}};
SegTree<M> s(vector<M::T>(5, fib));
s.query(0, 5)[0][1]  // -> 5: the 5th Fibonacci number
```

### `SegTree`, `Rev`, `AffineComp`

The same as above but from right to left:

```cpp
using A = Rev<AffineComp<ll>>;
SegTree<A> s(vector<pll>{{2, 1}, {3, 0}});
A::eval(s.query(0, 2), 5)  // -> 31: 5 -> 15 -> 31
```

### `LazySegTree`, `AddMin`

Add to a range, minimum of a range (`AddMax` for the maximum):

```cpp
LazySegTree<AddMin> s(vector<ll>{5, 1, 4});
s.update(1, 3, 10);
s.query(0, 3)  // -> 5
```

### `LazySegTree`, `AddMinCount`

Number of zeros in a range, when values are never negative; leaves are {a[i], 1}:

```cpp
LazySegTree<AddMinCount> s(vector<pll>(4, {0, 1}));
s.update(0, 3, 1);
auto [mn, cnt] = s.query(0, 4);
(mn == 0 ? cnt : 0)  // -> 1
```

### `LazySegTree`, `SetAdd`

Set or add to a range; sum, min and max of a range:

```cpp
LazySegTree<SetAdd> s(3, SetAdd::leaf(0));  // three zeros
s.update(0, 2, {0, 5});  // {0, v} means "set to v"
s.update(1, 3, {1, 2});  // {1, v} means "add v"
s.query(0, 3).mx  // -> 7
```

### `LazySegTree`, `AffineSum`

a[i] = a * a[i] + b on a range; sum of a range:

```cpp
using A = AffineSum<ll>;  // or a ModInt
LazySegTree<A> s(3, A::leaf(1));  // 1 1 1
s.update(0, 2, {3, 4});  // x -> 3x + 4
s.query(0, 3).first  // -> 15: 7 + 7 + 1
```

### `LazySegTree`, `AddSumSq`

Add to a range; sum and sum of squares of a range:

```cpp
using A = AddSumSq<ll>;
LazySegTree<A> s(3, A::leaf(1));
s.update(0, 2, 2);
s.query(0, 3).s2  // -> 19: 9 + 9 + 1
```

### `LazySegTree`, `PolyAddSum`

Add x, x + d, x + 2d, ... to a[l], a[l + 1], ...; sum of a range:

```cpp
using P = PolyAddSum<ll, 1>;  // 1 = the degree in i
vector<P::T> leaves;
for (int i = 0; i < 5; i++) leaves.push_back(P::leaf(0, i));  // zeros; leaf needs the index too
LazySegTree<P> s(leaves);
ll x = 10, d = 3, l = 2;
s.update(l, 5, P::shift({x, d}, l));  // a[2] += 10, a[3] += 13, a[4] += 16
s.query(0, 4).sum  // -> 23
```

### `LazySegTree`, `XorSum`

a[i] ^= x on a range; sum of a range:

```cpp
using X = XorSum<20>;  // values below 2^20
LazySegTree<X> s(3, X::leaf(5));
s.update(0, 2, 1);
X::sum(s.query(0, 3))  // -> 13: 4 + 4 + 5
```

### `LazySegTree`, `BitRuns`

Set or flip a range of a 0-1 array; longest run of ones in a range:

```cpp
LazySegTree<BitRuns> s(5, BitRuns::leaf(0));
s.update(1, 4, {1, false});  // set to 1; {0, false} sets to 0
s.update(0, 2, {-1, true});  // flip: 1 0 1 1 0
s.query(0, 5).best[1]  // -> 2
s.query(0, 5).cnt[1]  // -> 3
```

### `LazySegTree`, `SetMaxSub`

Set a range to a value; largest sum of consecutive elements:

```cpp
LazySegTree<SetMaxSub> s(4, SetMaxSub::leaf(-1));
s.update(1, 3, 5);
s.query(0, 4).best  // -> 10
```

### `LazySegTree`, `NoUpdate`, `SumM`

A plain monoid where a lazy spec is required:

```cpp
LazySegTree<NoUpdate<SumM>> s(vector<ll>{1, 2, 3});
s.query(0, 3)  // -> 6
```

## [`persistent_segment_tree.cpp`](persistent_segment_tree.cpp)

Persistent means: a change makes a new version, numbered 1, 2, 3, ..., and all old versions can still be read and changed.
Version 0 is the start. All ranges are `[l, r)`: `l` is included, `r` is not.

### `PersistentSegTree`, `SumM`

Sums, in any version:

```cpp
PersistentSegTree<SumM> s(vector<ll>{5, 1, 4});
int v1 = s.set(0, 1, 10);     // version 0 with a[1] = 10
int v2 = s.update(v1, 0, 1);  // version v1 with a[0] = op(a[0], 1), so += 1 for sums
s.query(0, 0, 3)  // -> 10
s.query(v2, 0, 3)  // -> 20
```

### `PersistentLazySegTree`, `SetAdd`

Range updates, and copying a range from another version:

```cpp
PersistentLazySegTree<SetAdd> s(4, SetAdd::leaf(0));  // four zeros
int v1 = s.update(0, 0, 3, {1, 5});    // version 0 with 5 added to [0, 3)
int v2 = s.copy_range(0, v1, 2, 4);    // version 0, but with [2, 4) as in v1
s.query(v2, 0, 4).sum  // -> 5
```

### `LeqCounter`

How many a[i] <= x in a range, and their sum:

```cpp
LeqCounter c({5, 1, 4, 2});
c.count(0, 3, 4)  // -> 2: 1 and 4
c.sum(0, 4, 4)  // -> 7
```

### `UniqueCounter`

Number of different values in a range:

```cpp
UniqueCounter c({1, 2, 1, 3});
c.count(0, 3)  // -> 2
```

### `PathKth`

k-th smallest value on a tree path (k = 0 is the smallest):

```cpp
vector<vector<int>> adj{{1, 2}, {0}, {0}};  // edges 0 - 1 and 0 - 2
PathKth p(adj, vector<ll>{30, 10, 20});
p.kth(1, 2, 1)  // -> 20: the path 1 - 0 - 2 has 10, 30, 20
p.count(1, 2, 20)  // -> 2: values <= 20
```

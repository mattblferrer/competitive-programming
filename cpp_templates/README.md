# C++ Templates

Every top-level struct and function in this folder, taken from the `// Contents` block at the top of each file.
Each folder is one chapter of the notebook; the contest template `new_file.cpp` sits at the top level for quick access.

**Every folder has a `_<folder>_docs.md` file with working examples and an explanation of each file:**
[Data Structures](data_structures/_data_structures_docs.md), [Graphs](graphs/_graphs_docs.md), [Strings](strings/_strings_docs.md),
[Math](math/_math_docs.md), [DP and Search](dp_search/_dp_search_docs.md), [Geometry](geometry/_geometry_docs.md),
[Miscellaneous](misc/_misc_docs.md), [Contest](contest/_contest_docs.md).

## How to use a template

1. Find it: in the [table below](#which-template-do-i-need) if you know the problem but not the name, or with Ctrl+F.
2. Look it up in the `_<folder>_docs.md` file of its folder. Every template there has a small working example, like this one:

   > ### `dijkstra`, `get_path`
   >
   > Distances from one start, and the path itself:
   >
   > ```cpp
   > auto [dist, par] = dijkstra(adj, 0);
   > dist  // -> {0, 3, 1, INF}
   > ```

   The names in the heading are the templates it uses, and `// ->` shows the result of that line.
3. Copy those names, with everything they need, below the header of `new_file.cpp`:

   ```
   python cpp_templates/contest/grab.py dijkstra get_path | clip
   ```

   (`| clip` puts it on the clipboard on Windows; leave it out to print it.)
4. Copy the example into `solve` and change it. The comment right above the template in its `.cpp`
   file lists every function it has.

Unless a comment says otherwise, everything is **0-indexed** (subtract 1 from vertices in the input) and ranges are
**[l, r)**: `l` is included and `r` is not, so the 1-indexed range `l..r` of a problem is `[l - 1, r)`.

## Which template do I need?

| The problem says ... | Try |
| --- | --- |
| change one element, sum of a range | [`Fenwick`](data_structures/_data_structures_docs.md#fenwick) |
| change one element, min / max / anything of a range | [`SegTree`](data_structures/_data_structures_docs.md#segtree-monoid) with a monoid from [`monoids.cpp`](data_structures/_data_structures_docs.md#monoidscpp) |
| change a whole range, sum / min / max of a range | [`LazySegTree`](data_structures/_data_structures_docs.md#lazysegtree-spec) with a spec from [`monoids.cpp`](data_structures/_data_structures_docs.md#monoidscpp) |
| no changes, min / max of a range | [`SparseTable`](data_structures/_data_structures_docs.md#sparsetable-minm) |
| are two vertices connected, while edges are added | [`DSU`](data_structures/_data_structures_docs.md#dsu) |
| k-th smallest in a range, how many values below x in a range | [`wavelet.cpp`](data_structures/_data_structures_docs.md#waveletcpp) |
| all queries known in advance, hard to answer directly | [`mo`](data_structures/_data_structures_docs.md#mo) |
| insert, erase or move elements in the middle of a list | [`treap.cpp`](data_structures/_data_structures_docs.md#treapcpp) |
| shortest path | [`dijkstra`](graphs/_graphs_docs.md#dijkstra-get_path), [`zero_one_bfs`](graphs/_graphs_docs.md#zero_one_bfs), [`bellman_ford`](graphs/_graphs_docs.md#bellman_ford), [`floyd_warshall`](graphs/_graphs_docs.md#floyd_warshall) |
| cheapest way to connect everything | [`kruskal`](graphs/_graphs_docs.md#kruskal) |
| order tasks that depend on each other | [`topo_sort`](graphs/_graphs_docs.md#topo_sort) |
| can reach each other in a directed graph | [`SCC`](graphs/_graphs_docs.md#scc) |
| each rule is "this or that must hold" | [`TwoSat`](graphs/_graphs_docs.md#twosat) |
| edge or vertex whose removal disconnects the graph | [`Biconnected`](graphs/_graphs_docs.md#biconnected) |
| pair up two groups | [`HopcroftKarp`](graphs/_graphs_docs.md#hopcroftkarp); with costs [`hungarian`](graphs/_graphs_docs.md#hungarian) |
| largest flow, fewest edges to cut | [`Flow`](graphs/_graphs_docs.md#flow); with costs [`MinCostFlow`](graphs/_graphs_docs.md#mincostflow) |
| lowest common ancestor, distance in a tree | [`LCA`](graphs/_graphs_docs.md#lca) |
| change and query paths or subtrees of a tree | [`HLD`](graphs/_graphs_docs.md#hld-segtree-monoid) |
| something for every subtree | [`dsu_on_tree`](graphs/_graphs_docs.md#dsu_on_tree) |
| something for every possible root | [`rerooting`](graphs/_graphs_docs.md#sumdist-rerooting) |
| find a word in a text | [`kmp`](strings/_strings_docs.md#kmp); many words [`AhoCorasick`](strings/_strings_docs.md#ahocorasick) |
| are two substrings equal | [`RollingHash`](strings/_strings_docs.md#rollinghash) |
| palindromes | [`manacher`](strings/_strings_docs.md#manacher) |
| answer mod 1e9 + 7 | [`mint`](math/_math_docs.md#modintcpp) in [`modint.cpp`](math/_math_docs.md#modintcpp) |
| number of ways to choose, C(n, k) | [`Comb`](math/_math_docs.md#comb) |
| primes, prime factors | [`sieve`](math/_math_docs.md#sieve), [`factorize`](math/_math_docs.md#factorize), [`spf_sieve`](math/_math_docs.md#spf_sieve-factorize_spf) |
| n-th term of a recurrence with huge n | [`Matrix`](math/_math_docs.md#matrix-mint), [`kth_term`](math/_math_docs.md#kth_term) |
| pairs with a given sum, multiplying polynomials | [`multiply`](math/_math_docs.md#multiply), [`NTT`](math/_math_docs.md#ntt) |
| can XOR some of the numbers to get x | [`XorBasis`](math/_math_docs.md#xorbasis) |
| "the smallest x such that ...", "minimize the maximum ..." | [`first_true`](dp_search/_dp_search_docs.md#first_true) |
| how many numbers up to 1e18 have some property of their digits | [`digit_dp`](dp_search/_dp_search_docs.md#digit_dp) |
| fill or color a grid with one side at most about 15 | [`profile_dp_simple`](dp_search/_dp_search_docs.md#profile_dp_simple), [`profile_dp_pick`](dp_search/_dp_search_docs.md#profile_dp_pick) |
| choose items with a weight limit | [`subset_sums`](dp_search/_dp_search_docs.md#subset_sums), [`bounded_knapsack`](dp_search/_dp_search_docs.md#bounded_knapsack) |
| DP where dp[j] = min of (slope * x + constant) | [`LineContainer`](dp_search/_dp_search_docs.md#linecontainer), [`LiChao`](dp_search/_dp_search_docs.md#lichao) |
| who wins the game | [`grundy`](misc/_misc_docs.md#grundy), [`grundy_line`](misc/_misc_docs.md#grundy_line) |

## All files

- [Contest](#contest): [`new_file.cpp`](new_file.cpp), [`stress_gen.cpp`](contest/stress_gen.cpp), [`safe_hash.cpp`](contest/safe_hash.cpp), [`interactor.cpp`](contest/interactor.cpp), [`interact.py`](contest/interact.py), [`stress.py`](contest/stress.py), [`grab.py`](contest/grab.py), [`dbg.h`](contest/dbg.h)
- [Data Structures](#data-structures): [`dsu.cpp`](data_structures/dsu.cpp), [`fenwick.cpp`](data_structures/fenwick.cpp), [`sparse_table.cpp`](data_structures/sparse_table.cpp), [`segment_tree.cpp`](data_structures/segment_tree.cpp), [`wavelet.cpp`](data_structures/wavelet.cpp), [`treap.cpp`](data_structures/treap.cpp), [`offline.cpp`](data_structures/offline.cpp), [`misc.cpp`](data_structures/misc.cpp), [`monoids.cpp`](data_structures/monoids.cpp), [`persistent_segment_tree.cpp`](data_structures/persistent_segment_tree.cpp)
- [Graphs](#graphs): [`shortest_paths.cpp`](graphs/shortest_paths.cpp), [`scc.cpp`](graphs/scc.cpp), [`biconnected.cpp`](graphs/biconnected.cpp), [`euler.cpp`](graphs/euler.cpp), [`spanning_trees.cpp`](graphs/spanning_trees.cpp), [`dominator_tree.cpp`](graphs/dominator_tree.cpp), [`np_hard.cpp`](graphs/np_hard.cpp), [`k_shortest_paths.cpp`](graphs/k_shortest_paths.cpp), [`flows.cpp`](graphs/flows.cpp), [`min_cost_flow.cpp`](graphs/min_cost_flow.cpp), [`matching.cpp`](graphs/matching.cpp), [`trees.cpp`](graphs/trees.cpp), [`rerooting.cpp`](graphs/rerooting.cpp), [`link_cut_tree.cpp`](graphs/link_cut_tree.cpp), [`euler_tour_tree.cpp`](graphs/euler_tour_tree.cpp), [`cycles.cpp`](graphs/cycles.cpp), [`triangles.cpp`](graphs/triangles.cpp)
- [Strings](#strings): [`strings.cpp`](strings/strings.cpp)
- [Math](#math): [`modint.cpp`](math/modint.cpp), [`number_theory.cpp`](math/number_theory.cpp), [`number_theory_advanced.cpp`](math/number_theory_advanced.cpp), [`combinatorics.cpp`](math/combinatorics.cpp), [`combinatorics_advanced.cpp`](math/combinatorics_advanced.cpp), [`matrix.cpp`](math/matrix.cpp), [`linear_algebra.cpp`](math/linear_algebra.cpp), [`fft.cpp`](math/fft.cpp), [`polynomial.cpp`](math/polynomial.cpp), [`bitmask.cpp`](math/bitmask.cpp), [`big_integer.cpp`](math/big_integer.cpp), [`int128.cpp`](math/int128.cpp), [`simplex.cpp`](math/simplex.cpp)
- [Geometry](#geometry): [`geometry.cpp`](geometry/geometry.cpp)
- [DP and Search](#dp-and-search): [`binary_ternary_search.cpp`](dp_search/binary_ternary_search.cpp), [`dp_optimizations.cpp`](dp_search/dp_optimizations.cpp), [`digit_dp.cpp`](dp_search/digit_dp.cpp), [`knapsack.cpp`](dp_search/knapsack.cpp), [`profile_dp.cpp`](dp_search/profile_dp.cpp)
- [Miscellaneous](#miscellaneous): [`sat.cpp`](misc/sat.cpp), [`dlx.cpp`](misc/dlx.cpp), [`misc.cpp`](misc/misc.cpp)

## Contest

Examples: [`contest/_contest_docs.md`](contest/_contest_docs.md)

### [`new_file.cpp`](new_file.cpp)

Contest starting template: includes, type aliases, constants, `dbg` (see [`dbg.h`](contest/dbg.h)) and a multi-test `main`.

### [`contest/stress_gen.cpp`](contest/stress_gen.cpp)

| Name | Description |
| --- | --- |
| `rnd` | random integer in [lo, hi], O(1) |
| `rnd_array` | n random integers in [lo, hi], O(n) |
| `rnd_perm` | random permutation of 1..n, O(n) |
| `rnd_string` | random string of length n using the first k lowercase letters, O(n) |
| `rnd_tree` | random tree on vertices 1..n as n - 1 edges; shape 0 = uniform parents, 1 = path, 2 = star, 3 = long and thin, O(n) |
| `rnd_graph` | random simple graph on vertices 1..n with m edges (no loops or repeats), connected if asked |

### [`contest/safe_hash.cpp`](contest/safe_hash.cpp)

| Name | Description |
| --- | --- |
| `SafeHash` | hash for unordered_map / unordered_set that resists anti-hash tests |
| `SafeMap` | unordered_map using SafeHash |
| `SafeSet` | unordered_set using SafeHash |
| `FastMap` | open-addressing hash map using SafeHash, several times faster than SafeMap |
| `Zobrist` | random 64-bit label per key: XOR / sum of labels hash sets / multisets, with prefix hashes |

### [`contest/interactor.cpp`](contest/interactor.cpp)

| Name | Description |
| --- | --- |
| `rnd` | random integer in [lo, hi], O(1) |
| `wrong` | reject the solution: print the reason to stderr and exit with code 1 |
| `main` | example interactor (guess a hidden number with "? y" queries), for interact.py |

### [`contest/interact.py`](contest/interact.py)

Local runner for interactive problems: `python interact.py SOLUTION INTERACTOR [FIRST_SEED [LAST_SEED]]` joins the
solution to the interactor through pipes, runs the seeds in order and stops at the first one that is rejected,
crashes or times out, printing the transcript of the exchange
([example](contest/_contest_docs.md#interactpy-interactorcpp)).

### [`contest/stress.py`](contest/stress.py)

Stress tester: `python stress.py SOLUTION BRUTE GENERATOR [FIRST_SEED [LAST_SEED]]` runs the solution and the brute
force on the generator's tests (see `stress_gen.cpp`) and stops at the first one where the outputs differ or the
solution crashes or times out, printing the input and both outputs. `.cpp` files are compiled first. With `--smallest`, it
goes through all the seeds and shows the smallest failing input ([example](contest/_contest_docs.md#stresspy)).

### [`contest/grab.py`](contest/grab.py)

Copies templates with everything they depend on: `python grab.py edge_coloring` prints `HopcroftKarp` and
`edge_coloring`, ready to paste below the header of `new_file.cpp` (add `| clip` to copy it on Windows)
([example](contest/_contest_docs.md#grabpy)).

### [`contest/dbg.h`](contest/dbg.h)

`dbg(a, b, ...)` prints variables of almost any type to stderr, including nested containers, when compiling with `-DLOCAL`,
and does nothing on a judge ([example](contest/_contest_docs.md#dbgh)).

## Data Structures

Examples: [`data_structures/_data_structures_docs.md`](data_structures/_data_structures_docs.md)

### [`data_structures/dsu.cpp`](data_structures/dsu.cpp)

| Name | Description |
| --- | --- |
| `DSU` | disjoint set union with path compression and union by size |
| `PotentialDSU` | DSU with potentials: value(u) - value(v) under constraints, for any additive group |
| `PersistentArray` | persistent array (path-copied segment tree), O(log n) get and set |
| `PersistentDSU` | persistent DSU: every unite makes a new version, O(log^2 n) per operation |
| `RollbackDSU` | DSU with undo (no path compression); also the example structure for OfflineDynamic below |
| `SumDSU` | RollbackDSU with component sums and point adds, for OfflineDynamic |
| `OfflineDynamic` | segment tree over time: apply each operation only while it is active, answer offline |
| `QueueUndo` | undo the oldest operation instead of the newest, online, for a structure with rollback |

### [`data_structures/fenwick.cpp`](data_structures/fenwick.cpp)

| Name | Description |
| --- | --- |
| `Fenwick` | Fenwick tree (0-indexed): point add, prefix / range sum |
| `RangeAddFenwick` | Fenwick tree with range add, point query (0-indexed) |
| `RangeSumFenwick` | Fenwick tree with range add, range sum (0-indexed) |
| `Fenwick2D` | 2D Fenwick tree over points known in advance: point add, rectangle sum |
| `rect_add_rect_sum` | offline rectangle adds, then rectangle sums, mod a modulus (sweep with Fenwick trees), O((n + q) log n) |

### [`data_structures/sparse_table.cpp`](data_structures/sparse_table.cpp)

| Name | Description |
| --- | --- |
| `SparseTable` | static range query for idempotent ops (min, max, gcd), O(1) |
| `SparseTable2D` | static rectangle query for idempotent ops |
| `DisjointSparseTable` | static range query for any monoid (sums, products, matrices, ...), O(1) |

### [`data_structures/segment_tree.cpp`](data_structures/segment_tree.cpp)

| Name | Description |
| --- | --- |
| `Monoid` | example monoid (sum) for SegTree |
| `SegTree` | iterative segment tree, point update, query on [l, r), binary search on prefix folds |
| `Spec` | example lazy spec (range add, range sum) for LazySegTree |
| `LazySegTree` | lazy segment tree (iterative), range update and query on [l, r), binary search on prefix folds |
| `rect_union_area` | area of the union of axis-parallel rectangles, O(n log n) |
| `SegTree2D` | 2D segment tree (iterative), point update, query on [r1, r2) x [c1, c2) |
| `DynamicSegTree` | implicit segment tree on any integer range [lo, hi) |
| `SegTreeBeats` | segment tree beats on [l, r): range chmin, chmax and add with sum, max and min queries |
| `SortableSegTree` | sequence of (key, value) pairs: point set, sort a range by key, fold a range |
| `MergeSegTree` | sparse segment trees sharing a node pool: point add, merge, split at a position, query on [l, r) |

### [`data_structures/wavelet.cpp`](data_structures/wavelet.cpp)

| Name | Description |
| --- | --- |
| `WaveletMatrix` | wavelet matrix: static order statistics on subarrays, online; values can be any integers |
| `MergeSortTree` | merge sort tree: static counting of values in a range, online (an easy-to-edit base) |

### [`data_structures/treap.cpp`](data_structures/treap.cpp)

| Name | Description |
| --- | --- |
| `ImplicitTreap` | implicit treap over a lazy spec: insert/erase/move anywhere, range update, reverse and fold |
| `IndexedSet` | set with order statistics: s.find_by_order(k) (0-indexed iterator) |

### [`data_structures/offline.cpp`](data_structures/offline.cpp)

| Name | Description |
| --- | --- |
| `hilbert_order` | position of (x, y) along a Hilbert curve of order pow; requires x, y < 2^pow, O(pow) |
| `mo` | Mo's algorithm with Hilbert ordering; queries are {l, r} over [l, r); add / remove can be told which end of the window moved |
| `range_inversions` | number of inversions in each a[l, r), using mo above and a Fenwick tree |
| `binomial_prefix_sums` | sum of C(n, i) over i <= k for each query {n, k}, Mo's algorithm on the points (n, k) |
| `CDQOp` | an update or query for cdq_dominance |
| `cdq_dominance` | offline 2D dominance sums with point updates (CDQ divide and conquer), O(n log^2 n) |
| `mo_updates` | Mo's algorithm with point updates; queries are {l, r, t} over [l, r) after t updates, O(n^(5/3)) |
| `mo_rollback` | Mo's algorithm without remove: only add and undo, for DSU, max, ...; queries are {l, r} over [l, r) |
| `mo_tree` | Mo's algorithm on tree paths; queries are {u, v}, over the vertices of the path u - v |
| `range_mex` | smallest non-negative integer missing from each a[l, r) (sweep over r), O((n + q) log n) |

### [`data_structures/misc.cpp`](data_structures/misc.cpp)

| Name | Description |
| --- | --- |
| `Compressor` | coordinate compression |
| `MinStack` | stack with minimum query |
| `MinQueue` | queue with minimum query |
| `FoldDeque` | deque with the fold of a monoid over all its elements in order (two stacks) |
| `nearest_smaller` | nearest smaller element on each side of every index (monotone stack), O(n) |
| `max_rectangle` | area of the largest rectangle in a histogram, using nearest_smaller above, O(n) |
| `PersistentQueue` | persistent queue: every push and pop makes a new version, O(1) memory per push |
| `BitMultiset` | multiset of integers in [0, 2^BITS) |
| `FastSet` | set of integers in [0, n) with successor and predecessor (64-ary bitset tree) |
| `RangeMode` | static range mode, online: a mode of a[l, r) and its count (sqrt decomposition), O(sqrt n) per query |
| `IntervalMap` | interval map (Chtholly tree): assign a value on [l, r) and iterate over the runs, O(log runs) amortized |
| `IntervalSet` | set of integers kept as disjoint intervals: add or remove [l, r), next uncovered integer |
| `PrefixSum2D` | static rectangle sums of a grid, O(1) |
| `Difference2D` | offline rectangle adds on a grid, O(1) each, then the resulting grid |

### [`data_structures/monoids.cpp`](data_structures/monoids.cpp)

| Name | Description |
| --- | --- |
| `SumM` | basic monoids: SumM, MinM, MaxM, GcdM, XorM |
| `MinIdx` | min with its leftmost index |
| `MinCount` | min with the number of times it occurs |
| `MaxSub` | maximum subarray sum |
| `Brackets` | unmatched brackets; a range is balanced iff it reduces to {0, 0} |
| `Hash` | polynomial hash and reverse hash (substring equality, palindromes) |
| `AffineComp` | composition of maps x -> ax + b, applied left to right |
| `MatProd` | K x K matrix product, for DP transitions over a segment |
| `Rev` | any monoid with op reversed: folds a range right to left |
| `NoUpdate` | any monoid as a lazy spec with no updates (for LazySegTree, ImplicitTreap) |
| `AddMin` | range add, range min (AddMax: range max) |
| `AddMinCount` | range add, range min with count (area of a union of rectangles) |
| `SetAdd` | range assign and range add, range sum / min / max |
| `AffineSum` | range x -> ax + b, range sum |
| `AddSumSq` | range add, range sum and sum of squares |
| `PolyAddSum` | range add of a degree-K polynomial in the index, range sum |
| `XorSum` | range xor, range sum |
| `BitRuns` | range assign / flip on a 0-1 array, count of ones and longest run |
| `SetMaxSub` | range assign, maximum subarray sum |

### [`data_structures/persistent_segment_tree.cpp`](data_structures/persistent_segment_tree.cpp)

| Name | Description |
| --- | --- |
| `PersistentSegTree` | persistent segment tree, point update, query on [l, r) |
| `PersistentLazySegTree` | persistent lazy segment tree, range update and query on [l, r) |
| `LeqCounter` | counts and sums the values <= x in any subarray, online; values can be any integers |
| `UniqueCounter` | counts distinct values in any subarray, online; uses LeqCounter above |
| `PathKth` | k-th smallest value on a tree path, and how many are <= x, online |

## Graphs

Examples: [`graphs/_graphs_docs.md`](graphs/_graphs_docs.md)

### [`graphs/shortest_paths.cpp`](graphs/shortest_paths.cpp)

| Name | Description |
| --- | --- |
| `topo_sort` | Kahn's algorithm, O(V + E); returns vertices in topological order |
| `dijkstra` | single-source shortest paths and parents, non-negative weights only, O((V + E) log E) |
| `get_path` | vertices of the path from the source to t, from the parents of dijkstra / bellman_ford |
| `bellman_ford` | single-source shortest paths with negative weights; -INF where a negative cycle leads, O(VE) |
| `floyd_warshall` | all-pairs shortest paths from {u, v, w} edges; -INF through a negative cycle, O(n^3) |
| `zero_one_bfs` | shortest paths from s when every edge weight is 0 or 1 (0-1 BFS), INF if unreachable |
| `RangeEdgeGraph` | graph with edges from / to whole ranges of vertices, O(log n) edges each; run dijkstra on its adj |
| `min_mean_cycle` | smallest average edge weight over all directed cycles (Karp) |

### [`graphs/scc.cpp`](graphs/scc.cpp)

| Name | Description |
| --- | --- |
| `SCC` | strongly connected components (Tarjan, iterative so deep graphs can't overflow the stack), 0-indexed |
| `TwoSat` | 2-SAT, uses SCC above |
| `incremental_scc` | when the ends of each edge first share a component as edges are added in order (offline), O((V + E) log E) |
| `complement_components` | connected components of the complement of a simple graph, O(n + m) |

### [`graphs/biconnected.cpp`](graphs/biconnected.cpp)

| Name | Description |
| --- | --- |
| `Biconnected` | bridges, articulation points and biconnected components of an undirected graph |

### [`graphs/euler.cpp`](graphs/euler.cpp)

| Name | Description |
| --- | --- |
| `euler_directed` | Euler path/cycle in a directed graph, as {vertices, edge ids} |
| `euler_undirected` | Euler path/cycle in an undirected graph, as {vertices, edge ids} |

### [`graphs/spanning_trees.cpp`](graphs/spanning_trees.cpp)

| Name | Description |
| --- | --- |
| `kruskal` | minimum spanning forest (Kruskal), edges are {u, v, w} |
| `KruskalTree` | Kruskal reconstruction tree: minimax paths, and components under a weight limit as ranges |
| `Arborescence` | minimum spanning arborescence (Chu-Liu/Edmonds) |
| `manhattan_mst_edges` | at most 4n candidate edges {i, j, w} containing a Manhattan MST; pass them to kruskal |

### [`graphs/dominator_tree.cpp`](graphs/dominator_tree.cpp)

| Name | Description |
| --- | --- |
| `dominator_tree` | dominator tree of a directed graph from root (Lengauer-Tarjan), O(E log V) |

### [`graphs/np_hard.cpp`](graphs/np_hard.cpp)

| Name | Description |
| --- | --- |
| `MaxClique` | cliques in a graph on at most N vertices, exponential in the worst case |
| `chromatic_number` | fewest colors for a proper vertex coloring (inclusion-exclusion over independent sets) |
| `steiner_tree` | cheapest connected subgraph containing all terminals (Steiner tree), as {weight, edge ids} |

### [`graphs/k_shortest_paths.cpp`](graphs/k_shortest_paths.cpp)

| Name | Description |
| --- | --- |
| `KShortestWalks` | k shortest walks from s to t (Eppstein with a persistent leftist heap) |
| `SimplePaths` | k shortest simple paths from s to t (Yen's algorithm): no vertex repeats |

### [`graphs/flows.cpp`](graphs/flows.cpp)

| Name | Description |
| --- | --- |
| `Flow` | Dinic's algorithm, O(V^2 E) |
| `BoundedFlow` | flow where each edge has a lower and an upper bound: circulation, max flow, min flow; uses Flow above |
| `GomoryHu` | all-pairs max flow on an undirected graph (Gomory-Hu tree), uses Flow above |
| `max_weight_closure` | best set of vertices where choosing u forces choosing v (project selection), uses Flow above |

### [`graphs/min_cost_flow.cpp`](graphs/min_cost_flow.cpp)

| Name | Description |
| --- | --- |
| `MinCostFlow` | min cost max flow (successive shortest paths with potentials); negative costs are fine |

### [`graphs/matching.cpp`](graphs/matching.cpp)

| Name | Description |
| --- | --- |
| `HopcroftKarp` | maximum bipartite matching (Hopcroft-Karp); left vertices 0..n-1, right vertices 0..m-1 |
| `min_path_cover` | fewest vertex-disjoint paths covering all vertices of a DAG, using HopcroftKarp above |
| `dag_closure` | adjacency lists of everything reachable from each vertex, O(V (V + E)) |
| `max_antichain` | largest set of DAG vertices with no path between any two (Dilworth), using dag_closure above |
| `edge_coloring` | proper edge coloring of a bipartite multigraph with max degree colors, O(E sqrt V log D) |
| `hungarian` | minimum cost assignment (Hungarian) of every row to a distinct column |
| `Blossom` | maximum matching in a general graph (Edmonds' blossom) |
| `WeightedBlossom` | maximum weight matching in a general graph (Edmonds' blossom with dual variables), O(n^3) |
| `stable_marriage` | stable marriage (Gale-Shapley), O(n^2): men[i] and women[i] are preference lists |
| `matroid_intersection` | largest common independent set of two matroids given by oracles, O(r n^2) oracle calls |
| `GraphicMatroid` | forests of a graph, as a matroid for matroid_intersection |
| `ColorMatroid` | at most cap[c] elements of each color c (partition matroid), for matroid_intersection |

### [`graphs/trees.cpp`](graphs/trees.cpp)

| Name | Description |
| --- | --- |
| `BinaryLift` | binary lifting on a rooted tree, 0-indexed |
| `LCA` | lowest common ancestor, (weighted) distance and on-path test in O(1) (sparse table over DFS order) |
| `HLD` | heavy-light decomposition, 0-indexed |
| `CentroidDecomp` | centroid decomposition, 0-indexed: centroid tree parents and centroid ancestors |
| `NearestPainted` | CentroidDecomp example: distance to the nearest painted vertex, online |
| `TreeCanon` | tree isomorphism by canonical ids (AHU); compare ids from the same TreeCanon object |
| `tree_diameter` | diameter of a weighted tree; returns {length, path} |
| `dsu_on_tree` | small-to-large on a tree (DSU on tree / sack) |
| `virtual_tree` | virtual tree of the vertices vs, using LCA above; returns {nodes, par} |
| `cartesian_tree` | parent of each index in the Cartesian tree of a (minimum at the root), -1 for the root |
| `tree_distance_counts` | cnt[d] = number of unordered pairs of vertices at distance d, O(n log^2 n); uses multiply (FFT) |
| `ContourQuery` | sums over the vertices at distance [l, r) from u with vertex updates, or the reverse |
| `IndependentSet` | DynamicTreeDP example: heaviest set of vertices with no two adjacent |
| `DynamicTreeDP` | tree DP under vertex updates, using HLD above, O(log^2 n) per update |

### [`graphs/rerooting.cpp`](graphs/rerooting.cpp)

| Name | Description |
| --- | --- |
| `SumDist` | rerooting DP example: sum of distances from each vertex to all others |
| `rerooting` | answer of a tree DP for every choice of root; returns ans[v] for each v |
| `MaxDist` | rerooting example: distance to the farthest vertex, weighted edges (merge with no inverse) |
| `PathComposite` | rerooting example: sum over all paths of edge maps b x + c applied to vertex values |

### [`graphs/link_cut_tree.cpp`](graphs/link_cut_tree.cpp)

| Name | Description |
| --- | --- |
| `LinkCutTree` | link-cut tree: a forest under link and cut with path and subtree sum queries, 0-indexed |
| `LinkCutPath` | link-cut tree with path folds of any monoid (op need not commute), 0-indexed |
| `IncrementalMSF` | incremental minimum spanning forest: add edges one at a time, O(log(n + m)) amortized each |

### [`graphs/euler_tour_tree.cpp`](graphs/euler_tour_tree.cpp)

| Name | Description |
| --- | --- |
| `EulerTourTree` | a forest under link and cut, with component sums and subtree add / subtree sum, 0-indexed |

### [`graphs/cycles.cpp`](graphs/cycles.cpp)

| Name | Description |
| --- | --- |
| `directed_cycle` | edge ids of some directed cycle in order, empty if the graph is acyclic |
| `undirected_cycle` | some cycle of an undirected multigraph as {vertices, edge ids}, both empty if it is a forest |
| `FunctionalGraph` | cycles, tails and depths of v -> f[v]; f^k(v) and the distance from u to v, O(log n) |
| `bipartition` | 2-coloring of an undirected graph, or an odd cycle if there is none, O(V + E) |

### [`graphs/triangles.cpp`](graphs/triangles.cpp)

| Name | Description |
| --- | --- |
| `enumerate_triangles` | calls f(a, b, c) once for every triangle of a simple undirected graph, O(E sqrt E) |

## Strings

Examples: [`strings/_strings_docs.md`](strings/_strings_docs.md)

### [`strings/strings.cpp`](strings/strings.cpp)

| Name | Description |
| --- | --- |
| `prefix_function` | prefix function, O(n) |
| `kmp` | start indices of all occurrences of f in s, O(\|s\| + \|f\|) |
| `min_rotation` | start of the lexicographically smallest rotation, O(n) |
| `z_function` | Z function, O(n): z[i] = length of the longest common prefix of s and s[i..]; z[0] = n |
| `Trie` | trie over sequences of any comparable type, L = sequence length |
| `PersistentXorTrie` | persistent binary trie |
| `XorTrie` | binary trie over a multiset: insert, erase, min and max xor |
| `SuffixArray` | suffix array and LCP array |
| `SuffixLcp` | longest common prefix of any two suffixes in O(1), from SuffixArray and a SparseTable |
| `longest_common_substring` | {i, j, len}: a longest common substring s.substr(i, len) == t.substr(j, len), O(n log n) |
| `lcs` | longest common subsequence of two sequences, as pairs of matched indices, O(nm) |
| `lcs_length` | length of the longest common subsequence with bitsets, O(nm / 64) |
| `SubseqAutomaton` | next occurrence table: subsequence tests, number of distinct subsequences and the k-th one |
| `AhoCorasick` | Aho-Corasick automaton: KMP for many patterns, total and per-pattern occurrence counts |
| `Eertree` | palindromic tree (eertree) |
| `RollingHash` | polynomial rolling hash mod 2^61 - 1 with a random base |
| `RollingHash2D` | hash of any subrectangle of a grid, uses RollingHash above |
| `manacher` | Manacher's algorithm, O(n); returns {d1, d2} |
| `SuffixAutomaton` | suffix automaton |
| `lyndon_factorization` | Lyndon factorization (Duval): boundaries of the factors, which are nonincreasing Lyndon words, O(n) |
| `runs` | all runs {p, l, r}: maximal s[l, r) with smallest period p and r - l >= 2p, O(n log n) |

## Math

Examples: [`math/_math_docs.md`](math/_math_docs.md)

### [`math/modint.cpp`](math/modint.cpp)

| Name | Description |
| --- | --- |
| `ModInt` | modular integer with a compile-time modulus |

### [`math/number_theory.cpp`](math/number_theory.cpp)

| Name | Description |
| --- | --- |
| `binexp` | a^b mod mod for mod below ~3e9 (a * a must fit in ll), O(log b) |
| `mul_mod` | a * b mod m for any m fitting in ll (via __int128), O(1) |
| `pow_mod` | a^b mod m for any m fitting in ll (via __int128), O(log b) |
| `isqrt` | floor(sqrt(n)) for n >= 0, O(1) |
| `modinv_p` | inverse of a mod prime p (Fermat), O(log p) |
| `extended_euclidean` | returns g = gcd(a, b) and sets x, y so that ax + by = g, O(log min(a, b)) |
| `modinv` | inverse of a mod any modulus, -1 if gcd(a, mod) != 1, O(log mod) |
| `discrete_log` | smallest x >= 0 with a^x = b (mod m), -1 if none; baby-step giant-step, O(sqrt(m)) |
| `is_prime` | trial-division primality test, O(sqrt(n)) |
| `sieve` | Sieve of Eratosthenes: is_prime[i] for 0 <= i <= n, O(n log log n) |
| `sum_of_divisors` | sum of the divisors of n, mod mod, O(sqrt(n)) |
| `miller_rabin` | deterministic Miller-Rabin for any n fitting in ll, O(log n) multiplications |
| `mobius_sieve` | Mobius function mu[0..n], O(n log log n) |
| `gcd_subset_count` | cnt[g] = number of non-empty subsets of a with gcd exactly g, mod mod |
| `divisor_transform` | sum over multiples or divisors of each index (and its inverse), one prime at a time |
| `gcd_convolution` | c[k] = sum of a[i] * b[j] over all gcd(i, j) == k (or lcm(i, j) == k), 1-indexed |
| `totient` | Euler's totient phi(n), O(sqrt n) |
| `mod_solver` | solves a * x = b (mod m), m > 0: returns {x, M} meaning all solutions are x mod M |
| `diophantine` | integers x, y with a * x + b * y = c, nullopt if none; prefers y > 0 |
| `crt` | solves x = b1 (mod m1), x = b2 (mod m2), m1, m2 > 0: returns {x, lcm}, nullopt if none; also crt(b, m) for a whole list of congruences |
| `super_crt` | solves a[i] * x = b[i] (mod m[i]) for every i |
| `josephus` | survivor (0-indexed) among n people when every k-th is removed |
| `spf_sieve` | smallest prime factor of every number up to n (linear sieve); spf[0] = spf[1] = 0, O(n) |
| `factorize_spf` | prime factorization of x >= 1 (up to the sieve size) as {prime, exponent} pairs |
| `pollard_rho` | a nontrivial factor of a composite n (Pollard's rho, Brent's variant) |
| `factorize` | prime factorization of any n >= 1 fitting in ll as {prime, exponent} pairs (Pollard's rho) |
| `primitive_root` | smallest primitive root mod prime m, any m fitting in ll; uses factorize above |
| `floor_sum` | sum of floor((a * i + b) / m) for i in [0, n); m > 0, a and b can be negative, O(log m) |
| `floor_sum_moments` | sums of f(i), i * f(i) and f(i)^2 for f(i) = floor((a * i + b) / m), mod an odd modulus, O(log m) |
| `min_mod_linear` | minimum of (a * i + b) mod m for i in [0, n) and the first i reaching it, O(log m) |
| `first_mod_range` | smallest i >= 0 with l <= (a * i + b) mod m <= r, -1 if none, O(log m) |
| `mod_sqrt` | a square root of a mod the prime p (Tonelli-Shanks), the smaller of the two |
| `kth_root_floor` | floor(a^(1/k)) for any a < 2^64 and k >= 1, O(k) |
| `kth_root_mod` | some x with x^k = a (mod p) for a prime p, -1 if none (Adleman-Manders-Miller) |
| `bernoulli` | Bernoulli numbers B[0..n] mod a prime p > n + 1, with B[1] = -1/2, O(n^2) |
| `tetration` | a^^b = a^(a^(...^a)) (b copies of a) mod m, with a^^0 = 1 and 0^0 = 1 |
| `count_squarefree` | number of squarefree integers in [1, n], n up to 1e18, O(n^(2/5)) |
| `carmichael` | Carmichael function lambda(n), the largest multiplicative order mod n; uses factorize |
| `mult_order` | multiplicative order of a mod n, -1 if gcd(a, n) != 1; uses carmichael, factorize |
| `segmented_sieve` | calls f(p) for every prime p in [L, R], R up to ~1e12, O((R - L) log log R + sqrt(R)) |
| `smooth_numbers` | all B-smooth numbers in [1, n], sorted |
| `multiplicative_sieve` | f(0..n) of any multiplicative f from f(p^k) (linear sieve), O(n) |
| `segmented_factorize` | calls f(x, factorization) for every x in [L, R], R up to ~1e12, O((R - L) log log R) |
| `jacobi` | Jacobi symbol (a / n) for odd n (Legendre symbol for prime n), O(log) |
| `factorial_valuation` | exponent of the prime p in n! (Legendre's formula), O(log n) |

### [`math/number_theory_advanced.cpp`](math/number_theory_advanced.cpp)

| Name | Description |
| --- | --- |
| `floor_blocks` | calls f(q, l, r) for each block [l, r] of i with floor(n / i) = q, O(sqrt(n)) |
| `count_primes` | number of primes <= n (Lucy_Hedgehog), n up to ~1e13 (1e12 in ~1 s), O(n^(3/4)) |
| `PrimeSums` | sum of p^d over the primes p <= v for d <= 3 and every v = n / i (Lucy), O(n^(3/4)) |
| `PrimeResidueSums` | count or sum of the primes p <= v with p = a (mod m), every a and every v = n / i, O(m n^(3/4)) |
| `totient_sum` | sum of phi(i) for i in [1, n] mod mod, n up to about 1e11, O(n^(2/3)) |
| `DuSieve` | Du's sieve: prefix sums of f at every n / i from easy prefix sums of g and f * g, O(n^(2/3)) |
| `mertens` | Mertens function M(x) at every x = n / i, n up to ~1e11, as a DuSieve, O(n^(2/3)) |
| `multiplicative_sum` | sum of a multiplicative f over [1, n] mod any mod below ~3e9 (Min_25 sieve), f(p) a polynomial, n up to ~1e12 |
| `powerful_sum` | sum of a multiplicative f over [1, n] by the powerful number trick, O(sqrt(n)) calls of G |
| `divisor_summatory` | sum of floor(n / i) for i in [1, n] (= sum of d(k), k <= n), n up to ~1e18, O(n^(1/3) log n) |
| `gaussian_gcd` | a gcd of two Gaussian integers {re, im} (unique up to units), O(log) |
| `two_square_sum` | all pairs (a, b) of integers >= 0 with a^2 + b^2 = n, n up to ~1e18; uses factorize, gaussian_gcd |
| `r2` | number of ways to write n as x^2 + y^2 over the integers; uses factorize |
| `lattice_circle` | number of integer points with x^2 + y^2 <= n, O(sqrt(n)) |
| `hensel_roots` | all roots of a polynomial mod p^k (Hensel lifting, singular roots included) |
| `cornacchia` | all (x, y) >= 0 with x^2 + d y^2 = m (Cornacchia over every root of -d); uses factorize |
| `r_eisenstein` | number of (x, y) in Z^2 with x^2 + xy + y^2 = n; uses factorize |
| `pythagorean_triples` | calls f(a, b, c) for every (or every primitive) Pythagorean triple with c <= n (Euclid) |
| `sqrt_cf` | continued fraction of sqrt(D): {a0, period}, O(period) |
| `pell` | fundamental solution of x^2 - D y^2 = 1 (or -1) from the continued fraction of sqrt(D), O(period) |
| `pell_general` | all solutions of x^2 - D y^2 = N with 0 <= x <= limit (Lagrange-Matthews-Mollin); uses pell |
| `sb_path` | Stern-Brocot path from 1/1 to a/b as runs {'L' or 'R', length}, O(log) |
| `sb_bounds` | bounds {p, q, r, s} of the Stern-Brocot node reached by a path: its descendants lie strictly between p/q and r/s |
| `sb_lca` | lowest common ancestor of a/b and c/d in the Stern-Brocot tree, O(log) |
| `sb_ancestor` | ancestor of a/b at depth k in the Stern-Brocot tree (1/1 has depth 0), {-1, -1} if none, O(log) |
| `rational_approx` | closest fractions <= x/y and >= x/y with numerator and denominator in [1, n], O(log) |
| `fib` | {F(n), F(n + 1)} mod m by fast doubling, O(log n) |
| `lucas_uv` | Lucas sequences {U(n), V(n)} mod m for X(k) = P X(k - 1) - Q X(k - 2), O(log n) |
| `pisano` | Pisano period: the period of the Fibonacci numbers mod m; uses factorize, fib |
| `zeckendorf` | Zeckendorf representation: nonconsecutive Fibonacci numbers summing to n, O(log n) |

### [`math/combinatorics.cpp`](math/combinatorics.cpp)

| Name | Description |
| --- | --- |
| `C_exact` | exact nCk without a modulus, O(min(k, n - k)); C(n, k) * k must fit in ll |
| `Comb` | factorial tables mod a prime: C(n, k), P(n, k), n!, 1 / n!, 1 / n in O(1) after O(n) |
| `C_small_k` | nCk mod a prime p > k without tables, O(k), for huge n and small k |
| `factorial` | exact n! without a modulus (overflows for n > 20), O(n) |
| `lucas` | nCk mod a prime p (Lucas), O(p) once per p, then O(log_p n) per call |
| `CombAny` | nCk mod any m (Granville + CRT), O(m) tables, then O(log n) per query per prime power |
| `OrderTree` | helper for permutations: which of 0..n-1 are still available |
| `perm_to_factoradic` | factoradic digits of a permutation of 0..n-1 |
| `factoradic_to_perm` | inverse of perm_to_factoradic, O(n log n) |
| `kth_permutation` | k-th permutation of 0..n-1 in lexicographic order (0-indexed); k is taken mod n! |
| `derangements` | derangements (Montmort numbers) d[0..n] mod any mod, O(n) |
| `distinct_subsequences` | number of distinct non-empty subsequences of a sequence mod mod, O(n log n) |
| `multinomial` | exact multinomial coefficient (k[0] + k[1] + ...)! / (k[0]! k[1]! ...), O(sum of k) |
| `catalan` | n-th Catalan number mod a prime, using Comb above, O(1) |
| `ballot_paths` | monotone lattice paths that stay on or below a diagonal, using Comb above, O(1) |
| `strip_paths` | monotone lattice paths that stay between two diagonals, using Comb above |

### [`math/combinatorics_advanced.cpp`](math/combinatorics_advanced.cpp)

| Name | Description |
| --- | --- |
| `for_each_partition` | calls f(parts) for every partition of n (parts nonincreasing, optionally <= max_part) |
| `partition_numbers` | partition numbers p(0..n), exact or modular (Euler's pentagonal theorem), O(n sqrt(n)) |
| `cycle_type_count` | number of permutations with the given cycle lengths (for Polya's cycle index of S_n), O(n) |
| `necklaces` | strings of length n in k colors up to rotation (Burnside); uses totient |
| `bracelets` | strings of length n in k colors up to rotation and reflection (Burnside) |
| `perm_closure` | all elements of the permutation group generated by gens (BFS) |
| `cycle_lengths` | cycle type of a permutation, sorted decreasingly, O(n log n) |
| `burnside` | colorings in k colors up to a permutation group G (Burnside), O(\|G\| n log n) |
| `factorial_unit` | n! with every factor p removed, mod p^e, O(p^e + log n) |
| `last_nonzero_digits` | last k nonzero digits of n!, O(5^k + log n) |

### [`math/matrix.cpp`](math/matrix.cpp)

| Name | Description |
| --- | --- |
| `Matrix` | dense matrix over any ring T (ModInt, ll, double, a (min, +) semiring, ...): +, *, pow, matrix * vector |
| `MinPlus` | (min, +) semiring for Matrix: pow(k) gives the cheapest walks with exactly k edges |

### [`math/linear_algebra.cpp`](math/linear_algebra.cpp)

| Name | Description |
| --- | --- |
| `gauss_jordan` | reduces a to reduced row echelon form using its first cols columns, returns the rank |
| `solve_linear` | solves A x = b; free variables are set to 0; nullopt if there is no solution |
| `gauss_jordan_mod` | reduces a to reduced row echelon form mod a prime p < 2^31 using its first cols columns |
| `solve_linear_mod` | solves A x = b mod a prime p < 2^31: {x, basis of A x = 0}, nullopt if no solution |
| `inverse_mod` | inverse of a square matrix mod a prime p < 2^31; nullopt if it is singular, O(n^3) |
| `det_mod` | determinant of a square matrix mod a prime below ~3e9, O(n^3) |
| `count_spanning_trees` | number of spanning trees of a multigraph mod a prime (Kirchhoff), O(n^3) |
| `count_spanning_trees_directed` | number of spanning arborescences rooted at r of a directed multigraph mod a prime, O(n^3) |
| `charpoly_mod` | characteristic polynomial det(xI - A) mod a prime (Hessenberg form), O(n^3) |
| `BitMatrix` | n x m matrix over GF(2) with rows packed into 64-bit words; gauss gives the RREF |
| `det_mod2` | determinant of a square matrix over GF(2), O(n^3 / 64) |
| `inverse_mod2` | inverse of a square matrix over GF(2); nullopt if it is singular, O(n^3 / 64) |
| `solve_mod2` | solves A x = b over GF(2) (XOR equations): {x, basis of A x = 0}, nullopt if no solution, O(n * m * rank / 64) |
| `mul_mod2` | product of an n x m and an m x l matrix over GF(2), O(n * m * l / 64) |
| `XorBasis` | XOR linear basis over values in [0, 2^BITS), BITS <= 62 |
| `PrefixXorBasis` | XOR basis of every prefix: online max subset XOR / membership over a[l, r) |
| `markov_solve` | expected steps / costs / absorption probabilities of a Markov chain, O(n^3) |

### [`math/fft.cpp`](math/fft.cpp)

| Name | Description |
| --- | --- |
| `fft` | in-place FFT (inverse FFT if invert, including the 1/n scaling) |
| `multiply` | product of integer polynomials a and b, O((n + m) log(n + m)) |
| `NTT` | number theoretic transform, each MOD and ROOT pair is its own type (998244353, 3 by default) |
| `garner` | combine residues mod several primes into the value mod `mod` (0 means mod 2^64) |
| `convolution_any_mod` | product of polynomials a and b mod any modulus below 2^31 |
| `convolution_mod_2_64` | product of polynomials a and b mod 2^64 |
| `wildcard_match` | res[i] = 1 if s[i, i + \|t\|) matches t, where `wild` matches any character |

### [`math/polynomial.cpp`](math/polynomial.cpp)

| Name | Description |
| --- | --- |
| `Poly` | polynomial operations mod MOD, using NTT; a[i] is the coefficient of x^i |
| `OnlineConvolution` | c = a * b with a[i], b[i] given one at a time, when they depend on c[0..i), O(n log^2 n) |
| `poly_prod` | product f[0] * f[1] * ... * f[k - 1] mod MOD, divide and conquer, O(N log N log k) |
| `poly_divide_real` | long division of real polynomials: returns {quotient, remainder} of a / b |
| `berlekamp_massey` | shortest linear recurrence of s mod a prime (Berlekamp-Massey), O(n^2) |
| `kth_term` | k-th term (0-indexed) of the recurrence s[i] = c[0] * s[i - 1] + c[1] * s[i - 2] + ..., mod a modulus below 2^31 |
| `kth_term_ntt` | k-th term of a linear recurrence mod an NTT prime (Bostan-Mori), O(d log d log k) |
| `bernoulli_ntt` | Bernoulli numbers B[0..n] mod an NTT prime, with B[1] = -1/2, O(n log n) |
| `bell_ntt` | Bell numbers B[0..n] mod an NTT prime, as exp(e^x - 1), O(n log n) |
| `taylor_shift` | a(x + c) mod MOD (Taylor shift), O(n log n) |
| `stirling1_ntt` | signed Stirling numbers of the first kind s(n, k), k = 0..n, mod an NTT prime, O(n log n) |
| `stirling2_ntt` | Stirling numbers of the second kind S(n, k), k = 0..n, mod an NTT prime, O(n log n) |
| `partition_ntt` | partition numbers p(0..n) mod an NTT prime, O(n log n) |
| `subset_sum_counts` | number of sub-multisets of s with each sum t = 0..T, mod an NTT prime, O(\|s\| + T log T) |
| `shift_samples` | h(a), ..., h(a + m - 1) from h(0), ..., h(n - 1) (shift of sampling points), O((n + m) log(n + m)) |
| `FactorialMod` | n! mod an NTT prime for any n < MOD, block table of (iV)!, O(V) per query |
| `lagrange` | value at x of the unique polynomial through (xs[i], ys[i]) |
| `lagrange_consecutive` | value at x of the unique polynomial with p(i) = ys[i] for i = 0..n-1 |
| `sum_exp_poly` | sum of r^i i^d over 0 <= i < n, or over all i >= 0 (n = -1, r != 1), O(d + (d / log d) log mod) |
| `guess_integer_recurrence` | shortest integer-coefficient recurrence of exact terms (BM mod 3 primes + CRT), O(n^2) |

### [`math/bitmask.cpp`](math/bitmask.cpp)

| Name | Description |
| --- | --- |
| `sos_subset` | SOS DP: a[mask] becomes the sum of a[sub] over all submasks sub of mask (undone if invert), O(n log n) |
| `sos_superset` | SOS DP: a[mask] becomes the sum of a[sup] over all supermasks sup of mask (undone if invert), O(n log n) |
| `xor_transform` | Walsh-Hadamard transform (inverse if invert, including the 1/n scaling), O(n log n) |
| `pad_to_power` | pads a and b with zeros to a common power of 2 length (at least 1), O(n) |
| `or_convolution` | c[k] = sum of a[i] * b[j] over all i \| j == k, O(n log n) |
| `and_convolution` | c[k] = sum of a[i] * b[j] over all i & j == k, O(n log n) |
| `xor_convolution` | c[k] = sum of a[i] * b[j] over all i ^ j == k, O(n log n) |
| `ranked_zeta` | ranked zeta transform for the subset convolution family (undone if invert), O(n^2 2^n) |
| `subset_convolution` | c[k] = sum of a[i] * b[j] over i \| j == k and i & j == 0, mod a prime, O(n^2 2^n) |
| `subset_exp` | exp of a set power series: sum over partitions of s of the product of a over the blocks, O(n^2 2^n) |
| `subset_log` | log of a set power series, the inverse of subset_exp, O(n^2 2^n) |

### [`math/big_integer.cpp`](math/big_integer.cpp)

| Name | Description |
| --- | --- |
| `BigIntBase` | arbitrary-precision signed integer in any radix (limbs of DIGITS digits) |
| `BigInt` | BigIntBase<10, 9>: decimal, base 1e9 limbs |
| `HexBigInt` | BigIntBase<16, 7>: hexadecimal, base 2^28 limbs |

### [`math/int128.cpp`](math/int128.cpp)

| Name | Description |
| --- | --- |
| `to_string128` | decimal string of an __int128 (or unsigned __int128) |
| `parse128` | __int128 from a decimal string with an optional sign |
| `operator<<` | print __int128 and unsigned __int128 with cout or any ostream |
| `operator>>` | read __int128 with cin or any istream |
| `gcd128` | gcd of two __int128 (std::gcd needs gnu++ mode for __int128) |
| `Frac` | exact fraction with __int128 numerator and denominator, always reduced |
| `mul_mod_ld` | a * b mod m for m up to ~7.2e18 without __int128 (long double quotient), O(1) |
| `pow_mod_ld` | a^e mod m for m up to ~7.2e18, using mul_mod_ld, O(log e) |

### [`math/simplex.cpp`](math/simplex.cpp)

| Name | Description |
| --- | --- |
| `Simplex` | two-phase simplex: maximize c^T x subject to A x <= b, x >= 0; A is m x n |

## Geometry

Examples: [`geometry/_geometry_docs.md`](geometry/_geometry_docs.md)

### [`geometry/geometry.cpp`](geometry/geometry.cpp)

| Name | Description |
| --- | --- |
| `PointT` | 2D point / vector over any number type: Point (long double) and PointI (ll, exact) |
| `dot` | dot product, O(1) |
| `cross` | cross product, O(1) |
| `norm` | squared length, O(1) |
| `abs` | length, O(1) |
| `dist` | distance between a and b, O(1) |
| `angle` | angle abc at b in radians, in [0, pi], O(1) |
| `rotate` | rotate a counter-clockwise by d radians about pivot (default the origin), O(1) |
| `proj_line` | projection of p onto the line ab, O(1) |
| `proj_seg` | closest point to p on the segment ab, O(1) |
| `dist_pt_line` | distance from p to the line ax + by + c = 0, O(1) |
| `line_inter` | intersection of lines ab and cd (segments if seg), nullopt if there is none |
| `seg_intersect` | true if the closed segments ab and cd share a point (touching and collinear overlap count), O(1) |
| `seg_seg_dist` | distance between the segments ab and cd, 0 if they intersect, O(1) |
| `circle_line_inter` | intersection points of the circle (c, r) and the line ab: 0, 1 (tangent), or 2 points |
| `circle_circle_inter` | intersection points of circles (c1, r1) and (c2, r2): 0, 1 (tangent), or 2 points |
| `tangent_points` | points where the tangent lines from p touch the circle (c, r): 0, 1, or 2 points, O(1) |
| `circle_tangents` | common tangent lines of two circles, each as its two touching points, O(1) |
| `circle_polygon_area` | area of the intersection of a circle and a simple polygon, O(n) |
| `polygon_area` | area of a simple polygon, O(n) |
| `triangle_area` | area of a triangle from its side lengths (Heron), O(1) |
| `cyclic_quad_area` | area of a cyclic quadrilateral (opposite angles sum to 180 degrees) from its side lengths (Brahmagupta), O(1) |
| `polygon_centroid` | centroid (center of mass) of a simple polygon with nonzero area, O(n) |
| `convex_hull` | convex hull in counter-clockwise order (monotone chain), O(n log n) |
| `in_polygon` | 1 if q is strictly inside polygon p, 0 if on its boundary, -1 if outside, O(n) |
| `cut_polygon` | part of polygon p to the left of the directed line a -> b, O(n) |
| `bary` | point with barycentric weights a, b, c in triangle ABC, O(1) |
| `trilinear` | point with trilinear coordinates a : b : c in triangle ABC, O(1) |
| `centroid` | centroid of a triangle, O(1) |
| `circumcenter` | circumcenter of a non-degenerate triangle, O(1) |
| `orthocenter` | orthocenter of a non-degenerate triangle, O(1) |
| `incenter` | incenter of a triangle, O(1) |
| `inradius` | inradius of a triangle from its side lengths, O(1) |
| `excenter` | excenter opposite A; cycle the arguments for the other two, O(1) |
| `brocard` | first Brocard point of a triangle (CCW); swap B and C for the other one, O(1) |
| `symmedian` | symmedian point of a triangle, O(1) |
| `convex_polygon_inter` | intersection of two convex polygons as a convex polygon, O(nm + (n + m) log(n + m)) |
| `lattice_boundary` | number of lattice points on the boundary of a polygon of PointI, O(n log C) |
| `lattice_interior` | number of lattice points strictly inside a polygon of PointI (Pick's theorem), O(n log C) |
| `min_enclosing_circle` | smallest circle containing all points, returned as {center, radius}, O(n) expected |
| `furthest_pair` | indices of two points at the largest distance (rotating calipers), n >= 2, O(n log n) |
| `polygon_width` | smallest distance between two parallel lines containing all points between them (rotating calipers), O(n log n) |
| `closest_pair` | indices of two points at the smallest distance (line sweep), n >= 2, O(n log n) |
| `any_seg_inter` | two segments that intersect, or {-1, -1} if no two do (Shamos-Hoey sweep), O(n log n) |
| `KDTree` | 2D tree for nearest neighbor queries, answering with the indices of the points |
| `Point3T` | 3D point / vector over any number type: Point3 (long double) and Point3I (ll, exact) |
| `proj_plane` | projection of p onto the plane ax + by + cz + d = 0, O(1) |
| `dist_pt_plane` | distance from p to the plane ax + by + cz + d = 0, O(1) |
| `dist_line_3d` | distance between the 3D lines AB and CD, O(1) |
| `great_circle_dist` | great-circle distance between two points given as latitude and longitude in degrees |
| `great_circle_angle` | great-circle angle in radians between two 3D vectors, O(1) |
| `Face` | triangular face of a 3D hull, for convex_hull_3d |
| `convex_hull_3d` | 3D convex hull with integer coordinates, O(n^2) |
| `in_convex` | true if q is inside or on the convex polygon h (strict hull in CCW order, at least 3 vertices), O(log n) |
| `convex_search` | cyclic binary search over the vertices of a convex polygon, for the three below, O(log n) |
| `extreme_vertex` | index of a vertex of a convex polygon furthest in direction d, O(log n) |
| `convex_tangents` | vertices where the two tangents from an outside point touch a convex polygon, O(log n) |
| `convex_line_inter` | the two edges of a convex polygon that a line meets, O(log n) |
| `min_area_rect` | smallest-area rectangle (at any angle) containing all points, O(n log n) |
| `sort_by_angle` | sorts p by polar angle around o, counter-clockwise from direction s (default angle 0); atan2 order supported |
| `minkowski_sum` | Minkowski sum of two convex polygons given as strict hulls in CCW order |
| `half_plane_intersection` | intersection of half-planes as a CCW polygon |
| `polygon_union_area` | area of the union of simple polygons, each in CCW order |
| `circle_union_area` | area of the union of circles {center, radius}, O(n^2 log n) |
| `delaunay_edges` | Delaunay triangulation edges of PointI points (they contain a Euclidean MST), O(n log n) |
| `TriangleCounter` | number of PointI points strictly inside triangles of given points, O(n^2 m) build, O(1) per query |

## DP and Search

Examples: [`dp_search/_dp_search_docs.md`](dp_search/_dp_search_docs.md)

### [`dp_search/binary_ternary_search.cpp`](dp_search/binary_ternary_search.cpp)

| Name | Description |
| --- | --- |
| `first_true` | first x in [lo, hi) where a monotone f is true (binary search), O(log(hi - lo)) calls |
| `ternary_search_int` | smallest x in [lo, hi] minimizing f, O(log(hi - lo)) calls to f; f must fall, then rise |
| `ternary_search_real` | x in [lo, hi] minimizing a real function that falls and then rises, O(iters) calls to f |
| `parallel_binary_search` | for each query, the first step count after which check(i) holds, O(log steps) replays |
| `brent` | a root of f in [a, b] with f(a), f(b) of opposite signs (Brent's method) |
| `dinkelbach` | largest ratio N(x) / D(x), given a solver for max N(x) - r D(x) |

### [`dp_search/dp_optimizations.cpp`](dp_search/dp_optimizations.cpp)

| Name | Description |
| --- | --- |
| `LineContainer` | dynamic convex hull trick: add lines in any order, query at any x (min by default) |
| `LiChao` | Li Chao tree on integer x in [lo, hi] (min by default) |
| `PersistentLiChao` | persistent Li Chao tree for minimum queries on integer x in [lo, hi] |
| `dnc_opt` | divide and conquer DP optimization |
| `monge_dp` | dp[j] = min over i < j of dp[i] + cost(i, j) for a Monge cost, one layer that feeds itself, O(n log n) |
| `knuth_opt` | Knuth optimization, O(n^2) |
| `min_plus_convex_convex` | c[k] = min of a[i] + b[j] over i + j = k for convex a and b (merge of slopes), O(n + m) |
| `min_plus_convex_arbitrary` | c[k] = min of a[i] + b[j] over i + j = k for convex a and any b (monotone minima), O((n + m) log(n + m)) |
| `min_plus_concave_arbitrary` | c[k] = min of a[i] + b[j] over i + j = k for concave a and any b, O((n + m) log^2 (n + m)) |
| `SlopeTrick` | convex piecewise linear function: add \|x - a\| and ramps, prefix / suffix min, shift, merge |
| `aliens` | Aliens trick (WQS binary search): min cost with exactly k items for a cost convex in k |

### [`dp_search/digit_dp.cpp`](dp_search/digit_dp.cpp)

| Name | Description |
| --- | --- |
| `digit_dp_simple` | copy-and-edit digit DP: how many x in [0, n] have digit sum divisible by K, O(len * K * 10) |
| `digits_of` | digits of a number (or of a decimal string), most significant first, empty for 0 |
| `digit_dp` | count the x in [0, n] whose digits follow a rule, or add up a value over them; you pass the rule |

### [`dp_search/knapsack.cpp`](dp_search/knapsack.cpp)

| Name | Description |
| --- | --- |
| `subset_sums` | bitset of the sums [0, N) reachable by subsets of w (bitset knapsack), O(N sqrt(N) / 64) |
| `k_subset_sums` | the k smallest subset sums of a, with multiplicity, O(n log n + k log k) |
| `k_pair_sums` | the k smallest sums a[i] + b[j], with multiplicity, O(n log n + m log m + k log n) |
| `bounded_knapsack` | best value with weight at most j for every j <= W, item i used up to c[i] times, O(n W) |

### [`dp_search/profile_dp.cpp`](dp_search/profile_dp.cpp)

| Name | Description |
| --- | --- |
| `profile_dp_simple` | copy-and-edit grid DP for TILINGS: ways to cover the free cells with dominoes, mod MOD, O(n m 2^m) |
| `profile_dp_pick` | copy-and-edit grid DP for PICKING cells: ways to pick free cells, no two side by side, mod MOD, O(n m 2^m) |

## Miscellaneous

Examples: [`misc/_misc_docs.md`](misc/_misc_docs.md)

### [`misc/sat.cpp`](misc/sat.cpp)

| Name | Description |
| --- | --- |
| `SAT` | SAT solver (DPLL with watched literals); variables are 0..n-1, a literal is {var, value} |

### [`misc/dlx.cpp`](misc/dlx.cpp)

| Name | Description |
| --- | --- |
| `DLX` | exact cover with dancing links (Algorithm X) |

### [`misc/misc.cpp`](misc/misc.cpp)

| Name | Description |
| --- | --- |
| `find_cycle` | Floyd's cycle finding on x0, f(x0), f(f(x0)), ...: returns {mu, lambda} (tail length, cycle length), O(mu + lambda) |
| `lis` | indices of a longest strictly increasing subsequence of a, O(n log n) |
| `date_to_int` | day number (Julian day) of a Gregorian date, O(1) |
| `int_to_date` | Gregorian date {y, m, d} of a day number, O(1) |
| `int_to_day` | day of the week of a day number, 0 = Monday, O(1) |
| `cur_time` | current CPU time in seconds, O(1) |
| `simulated_annealing` | simulated annealing example |
| `read_int` | reads the next integer from stdin into x, false at end of input, O(digits) |
| `next_bit_perm` | next larger integer with the same number of set bits; requires x > 0, O(1) |
| `is_square` | true if x is a perfect square, O(1) |
| `simpson` | numeric integral of f over [a, b] by Simpson's rule, O(steps); steps must be even |
| `mex` | mex of a list of non-negative integers, O(k) |
| `grundy` | Sprague-Grundy values of every position of a finite acyclic game, O(V + E) |
| `grundy_line` | Grundy values g[0..n] of a game on integers whose moves go down, from the options' values |
| `nim_mul` | product of two nimbers below 2^64 (Grundy value of a product of games), about 100 table lookups |
| `Expr` | expression parser (recursive descent): + - * / % ^, unary minus and parentheses on integers, O(\|s\|) |
| `KahanSum` | compensated (Neumaier) summation: O(eps) error however many terms, O(1) per add |
| `adaptive_simpson` | integral of a smooth f over [a, b] to absolute error ~eps (adaptive Simpson) |
| `gauss_legendre` | integral of f over [a, b] by n-point Gauss-Legendre on equal pieces, O(n^2 + n pieces) |
| `f128` | __float128 (~33 digits) with sqrt_f128 and to_string_f128, no libquadmath needed |

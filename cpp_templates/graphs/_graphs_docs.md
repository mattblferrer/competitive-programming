# Graphs: how to use

A short guide and small working examples for the templates in this folder. The names in each heading are what to give to
[`grab.py`](../contest/grab.py), and `// ->` shows the result of that line. For a list of everything here with its complexity, see
[`cpp_templates/README.md`](../README.md#graphs).

- [`shortest_paths.cpp`](#shortest_pathscpp): `topo_sort`, `dijkstra`, `bellman_ford`, `floyd_warshall`, `zero_one_bfs`, `RangeEdgeGraph`, `min_mean_cycle`
- [`scc.cpp`](#scccpp): `SCC`, `TwoSat`, `incremental_scc`, `complement_components`
- [`biconnected.cpp`](#biconnectedcpp): `Biconnected`
- [`euler.cpp`](#eulercpp): `euler_directed`, `euler_undirected`
- [`spanning_trees.cpp`](#spanning_treescpp): `kruskal`, `KruskalTree`, `Arborescence`, `manhattan_mst_edges`
- [`dominator_tree.cpp`](#dominator_treecpp): `dominator_tree`
- [`np_hard.cpp`](#np_hardcpp): `MaxClique<>`, `chromatic_number`, `steiner_tree`
- [`k_shortest_paths.cpp`](#k_shortest_pathscpp): `KShortestWalks`, `SimplePaths`
- [`flows.cpp`](#flowscpp): `Flow`, `BoundedFlow`, `GomoryHu`, `max_weight_closure`
- [`min_cost_flow.cpp`](#min_cost_flowcpp): `MinCostFlow`
- [`matching.cpp`](#matchingcpp): `HopcroftKarp`, `min_path_cover`, `max_antichain`, `edge_coloring`, `hungarian`, `Blossom`, `WeightedBlossom`, `stable_marriage`, `matroid_intersection`
- [`trees.cpp`](#treescpp): `BinaryLift`, `LCA`, `LCA<>`, `HLD`, `CentroidDecomp`, `NearestPainted`, `TreeCanon`, `tree_diameter`, `dsu_on_tree`, `virtual_tree`, `cartesian_tree`, `tree_distance_counts`, `ContourQuery`, `IndependentSet`
- [`rerooting.cpp`](#rerootingcpp): `SumDist`, `MaxDist`, `rerooting`, `PathComposite`
- [`link_cut_tree.cpp`](#link_cut_treecpp): `LinkCutTree`, `LinkCutPath`, `IncrementalMSF`
- [`euler_tour_tree.cpp`](#euler_tour_treecpp): `EulerTourTree`
- [`cycles.cpp`](#cyclescpp): `directed_cycle`, `undirected_cycle`, `FunctionalGraph`, `bipartition`
- [`triangles.cpp`](#trianglescpp): `enumerate_triangles`

## [`shortest_paths.cpp`](shortest_paths.cpp)

| Edge weights | Use |
| --- | --- |
| all the same | plain BFS |
| 0 or 1 | `zero_one_bfs` |
| >= 0 | `dijkstra` (the usual choice) |
| some negative, one start | `bellman_ford` |
| anything, distances between **all** pairs, n up to about 500 | `floyd_warshall` |

- Vertices are 0-indexed (subtract 1 from the input).
- Every edge is one-way: for a two-way road, add it both ways.
- Unreachable vertices get distance `INF`, so check for `INF` before printing.

### `topo_sort`

An order where every edge goes from earlier to later:

```cpp
topo_sort({{1, 2}, {2}, {}})  // -> {0, 1, 2}: edges 0 -> 1, 0 -> 2, 1 -> 2
topo_sort({{1}, {0}}).empty()  // -> true: empty means there is a cycle
```

### `dijkstra`, `get_path`

Distances from one start, and the path itself:

```cpp
vector<vector<pair<int, ll>>> adj(4);  // adj[u] holds {v, weight}
adj[0].push_back({1, 5});
adj[0].push_back({2, 1});
adj[2].push_back({1, 2});
auto [dist, par] = dijkstra(adj, 0);
dist  // -> {0, 3, 1, INF}
get_path(par, 1)  // -> {0, 2, 1}: only if dist[1] != INF
```

### `bellman_ford`

The same from a list of edges {u, v, weight}, which can be negative:

```cpp
auto [dist, par] = bellman_ford(4, {{0, 1, 4}, {1, 2, -2}}, 0);
dist  // -> {0, 4, 2, INF}: -INF would mean "as small as you like" (a negative cycle)
```

### `floyd_warshall`

d[i][j] = distance from i to j:

```cpp
auto d = floyd_warshall(3, {{0, 1, 4}, {1, 2, -2}});
d[0][2]  // -> 2
d[2][0]  // -> INF
```

### `zero_one_bfs`

Every weight is 0 or 1:

```cpp
vector<vector<pair<int, ll>>> adj{{{1, 0}, {2, 1}}, {{2, 1}}, {}};
zero_one_bfs(adj, 0)  // -> {0, 0, 1}
```

### `RangeEdgeGraph`, `dijkstra`

"from u you can go to any vertex in [l, r) for cost w":

```cpp
RangeEdgeGraph g(5);
g.to_range(0, 1, 4, 10);       // 0 -> 1, 2, 3 at cost 10
g.from_range(2, 4, 4, 1);      // 2 -> 4 and 3 -> 4 at cost 1
dijkstra(g.adj, 0).first[4]  // -> 11: only entries 0..n-1 are real vertices
```

### `min_mean_cycle`

Smallest average weight of a cycle:

```cpp
min_mean_cycle(3, {{0, 1, 1}, {1, 0, 3}, {1, 2, 1}, {2, 1, 2}})  // -> 1.5: 1 -> 2 -> 1
```

## [`scc.cpp`](scc.cpp)

Two vertices are in the same strongly connected component (SCC) if each can reach the other.

### `SCC`

comp[v] = number of v's component:

```cpp
SCC s(4);
s.add_edge(0, 1);
s.add_edge(1, 2);
s.add_edge(2, 0);
s.add_edge(2, 3);
s.run()  // -> 2: the number of components, {0, 1, 2} and {3}
s.comp  // -> {1, 1, 1, 0}
// edges between components always go from a bigger number to a smaller one, so for a DP over the components,
// the loop c = 0, 1, 2, ... has every component that c can reach done before c
```

### `TwoSat`

Choose true / false for each variable so that rules about two variables hold:

```cpp
// a rule talks about "variable a has value fa", written as the two arguments a, fa
TwoSat t(3);
t.add_or(0, true, 1, true);      // x0 is true OR x1 is true
t.add_imply(1, true, 2, false);  // IF x1 is true THEN x2 is false
t.set_value(0, false);           // x0 is false
t.solve()  // -> true: false would mean impossible
t.val[1]  // -> true
t.val[2]  // -> false
// "a and b can't both be true" is add_or(a, false, b, false)
```

### `incremental_scc`

After how many edges are the two ends of each edge in the same SCC?

```cpp
incremental_scc(3, {{0, 1}, {1, 0}, {1, 2}})  // -> {2, 2, 4}: 4 = number of edges + 1 means never
```

### `complement_components`

Components when you may only walk between vertices that are NOT joined by an edge:

```cpp
complement_components({{1}, {0}, {}}).size()  // -> 1: 0 - 2 and 1 - 2 are not edges, so all are connected
```

## [`biconnected.cpp`](biconnected.cpp)

A **bridge** is an edge whose removal disconnects its component. An **articulation point** is a vertex with that property.
A **block** (biconnected component) is a largest part with no articulation point of its own; blocks share only articulation
points.

### `Biconnected`

Bridges, articulation points and blocks:

```cpp
Biconnected b(4);
b.add_edge(0, 1);  // edge ids are 0, 1, 2, ... in the order added
b.add_edge(1, 2);
b.add_edge(2, 0);
b.add_edge(2, 3);
b.run();
b.is_bridge[3]  // -> true: edge 3 is 2 - 3
b.artics  // -> {2}
b.blocks.size()  // -> 2: {0, 1, 2} and {2, 3}
vector<int> comp;  // filled in by bridge_tree
auto tree = b.bridge_tree(comp);  // glue together all that no bridge separates: a tree remains
tree.size()  // -> 2
comp[0] == comp[2]  // -> true
vector<int> node;  // filled in by block_cut_tree
b.block_cut_tree(node).size()  // -> 3: one node per articulation point, then one per block
// removing vertex x separates u and v exactly when x's node is on the tree path between node[u] and node[v]
// (x other than u and v)
```

## [`euler.cpp`](euler.cpp)

An Euler path uses every **edge** exactly once (visiting every **vertex** once is a Hamiltonian path, a different and much
harder problem). If it ends where it started, it is an Euler cycle.

### `euler_directed`

one-way edges {from, to}:

```cpp
auto [verts, ids] = euler_directed(3, {{0, 1}, {2, 0}, {1, 2}});
verts  // -> {0, 1, 2, 0}: the vertices in order; empty if there is no Euler path
ids  // -> {0, 2, 1}: the edges in order, as positions in the input
verts[0] == verts.back()  // -> true: it is a cycle
```

### `euler_undirected`

two-way edges:

```cpp
auto [verts, ids] = euler_undirected(3, {{0, 1}, {1, 2}});
verts.size()  // -> 3: always number of edges + 1
```

## [`spanning_trees.cpp`](spanning_trees.cpp)

A minimum spanning tree (MST) is the cheapest set of edges that connects everything.

### `kruskal`

MST from a list of edges {u, v, weight}:

```cpp
auto [total, chosen] = kruskal(3, {{0, 1, 5}, {1, 2, 1}, {0, 2, 2}});
total  // -> 3
chosen  // -> {1, 2}: positions in the edge list; fewer than n - 1 means the graph is not connected
```

### `KruskalTree`

"what can I reach using only edges of weight <= x?" and "smallest possible largest edge on a path":

```cpp
KruskalTree k(3, {{0, 1, 5}, {1, 2, 1}, {0, 2, 2}});
k.bottleneck(0, 1)  // -> 2: go 0 - 2 - 1
auto [l, r] = k.component(1, 1);  // from vertex 1, edges of weight <= 1
r - l  // -> 2: the vertices are k.order[l], ..., k.order[r - 1]
```

### `Arborescence`

Like an MST with one-way edges, where the root must reach every vertex:

```cpp
Arborescence a(3);
a.add_edge(0, 1, 5);
a.add_edge(0, 2, 1);
a.add_edge(2, 1, 1);
auto in = a.find_min(0);
in  // -> {-1, 2, 1}: the edge id entering each vertex; an empty vector means impossible
ll total = 0;
for (int id : in) if (id != -1) total += a.e[id].w;
total  // -> 2
```

### `manhattan_mst_edges`, `kruskal`

MST of points where the distance is |x1 - x2| + |y1 - y2|:

```cpp
vector<ll> x{0, 3, 1}, y{0, 0, 1};
kruskal(3, manhattan_mst_edges(x, y)).first  // -> 5
```

## [`dominator_tree.cpp`](dominator_tree.cpp)

Vertex d **dominates** v if every path from the root to v goes through d. The immediate dominator is the closest such d
(other than v itself). Following `idom` upwards from v lists every vertex you can't avoid on the way to v.

### `dominator_tree`

0 -> 1, 0 -> 2, 1 -> 3, 2 -> 3, 3 -> 4:

```cpp
dominator_tree({{1, 2}, {3}, {3}, {4}, {}}, 0)  // -> {0, 0, 0, 0, 3}: to reach 4 you must pass 3 and then 0
```

## [`np_hard.cpp`](np_hard.cpp)

These problems have no fast algorithm, so they only work for small inputs (limits are given below).

### `MaxClique<>`

Largest set of vertices that are all joined to each other:

```cpp
MaxClique<64> g(4);  // the number in <> must be at least the number of vertices; the default is 128
g.add_edge(0, 1);
g.add_edge(1, 2);
g.add_edge(0, 2);
g.add_edge(2, 3);
g.max_clique().size()  // -> 3
int count = 0;
g.enumerate([&](const bitset<64> &) { count++; });  // called for each clique that can't be extended
count  // -> 2: {0, 1, 2} and {2, 3}
// largest set with NO two joined (maximum independent set): add exactly the pairs that are not edges
```

### `chromatic_number`

Fewest colors so that the ends of every edge differ, n up to about 23:

```cpp
chromatic_number(4, {{0, 1}, {1, 2}, {0, 2}, {2, 3}})  // -> 3
```

### `steiner_tree`

Cheapest way to connect some chosen vertices (terminals); other vertices may be used too:

```cpp
vector<array<ll, 3>> edges{{0, 3, 1}, {1, 3, 1}, {2, 3, 1}, {0, 1, 5}};  // {u, v, weight}
steiner_tree(4, edges, {0, 1, 2}).first  // -> 3: .second lists the edges used
```

## [`k_shortest_paths.cpp`](k_shortest_paths.cpp)

| May a path visit a vertex twice? | Use |
| --- | --- |
| yes | `KShortestWalks` (fast, but gives only the lengths) |
| no | `SimplePaths` (slower, and gives the paths) |

Edges are one-way: for a two-way road, add it both ways.

### `KShortestWalks`

Lengths of the k shortest ways from s to t, repeats allowed:

```cpp
KShortestWalks g(3);
g.add_edge(0, 1, 1);
g.add_edge(1, 0, 1);
g.add_edge(1, 2, 1);
g.add_edge(0, 2, 5);
g.run(0, 2, 3)  // -> {2, 4, 5}: 0-1-2, 0-1-0-1-2, 0-2
```

### `SimplePaths`

The k shortest paths that never repeat a vertex:

```cpp
SimplePaths g(3);
g.add_edge(0, 1, 1);
g.add_edge(1, 0, 1);
g.add_edge(1, 2, 1);
g.add_edge(0, 2, 5);
auto paths = g.run(0, 2, 3);
paths.size()  // -> 2: there are only two
paths[0].verts  // -> {0, 1, 2}
paths[1].len  // -> 5
```

## [`flows.cpp`](flows.cpp)

Max flow: each edge is a pipe with a capacity. How much can run from the source s to the sink t?

Tricks for turning a problem into a flow:

- Many sources: add a new vertex with an edge to each of them. Many sinks: add an edge from each to a new vertex.
- At most c units through **vertex** v: split it into v_in -> v_out with capacity c.
- "Remove the cheapest edges so that s can't reach t" is a min cut, and its cost equals the max flow.
- A cost that must never be cut gets capacity `INF`.

### `Flow`

Max flow and min cut:

```cpp
Flow g(4);
int a = g.add_edge(0, 1, 3);
g.add_edge(0, 2, 2);
g.add_edge(1, 3, 2);
g.add_edge(2, 3, 2);
g.max_flow(0, 3)  // -> 4: call it once; a second call only returns what can still be added
g.e[a].f  // -> 2: units going through edge a
g.in_cut(1)  // -> true: the min cut is every edge from an in_cut vertex to one that is not
```

### `BoundedFlow`

Every edge must carry at least lo and at most hi:

```cpp
BoundedFlow g(3);
int a = g.add_edge(0, 1, 1, 4);  // between 1 and 4
g.add_edge(1, 2, 2, 3);
g.max_flow(0, 2)  // -> 3: -1 means the bounds can't be met; min_flow would give 2
g.flow(a)  // -> 3
```

### `GomoryHu`

Max flow between every pair, undirected graph:

```cpp
Flow g(3);
g.add_undirected(0, 1, 3);
g.add_undirected(1, 2, 2);
GomoryHu h(g);
h.query(0, 2)  // -> 2
```

### `max_weight_closure`

Choose projects with profits when they need tools with costs:

```cpp
vector<ll> w{5, -3, -4};  // project 0 earns 5, tool 1 costs 3, tool 2 costs 4
max_weight_closure(w, {{0, 1}})  // -> {2, {0, 1}}: {0, 1} says "0 needs 1"
```

## [`min_cost_flow.cpp`](min_cost_flow.cpp)

Like max flow, but each unit going through an edge also costs something. It finds the cheapest way to send as much as
possible, or exactly `limit` units.

### `MinCostFlow`

2 workers, 2 jobs, cheapest assignment:

```cpp
vector<vector<ll>> cost{{1, 5}, {2, 9}};  // cost[worker][job]
MinCostFlow g(6);                         // 0, 1 = workers, 2, 3 = jobs, 4 = source, 5 = sink
for (int i = 0; i < 2; i++) {
    g.add_edge(4, i, 1, 0);               // from, to, capacity, cost per unit
    g.add_edge(2 + i, 5, 1, 0);
    for (int j = 0; j < 2; j++) g.add_edge(i, 2 + j, 1, cost[i][j]);
}
auto [flow, total] = g.run(4, 5);         // g.run(4, 5, 1) would send only 1 unit
flow  // -> 2: check that this is as much as you wanted
total  // -> 7: worker 0 does job 1 and worker 1 does job 0
// for the MOST valuable flow, use minus the value as the cost, and negate the total at the end
```

## [`matching.cpp`](matching.cpp)

A matching is a set of pairs in which nobody appears twice.

| Your problem | Use |
| --- | --- |
| two sides (workers and jobs), as many pairs as possible | `HopcroftKarp` |
| two sides, cheapest total cost (n up to about 500) | `hungarian` |
| one group where anyone can pair with anyone, most pairs | `Blossom` |
| one group where anyone can pair with anyone, largest total weight | `WeightedBlossom` |
| everybody has a ranked list and pairs must be stable | `stable_marriage` |

### `HopcroftKarp`

3 workers, 2 jobs; the sides are numbered separately, each from 0:

```cpp
HopcroftKarp g(3, 2);
g.add_edge(0, 0);  // worker 0 can do job 0
g.add_edge(1, 0);
g.add_edge(1, 1);
g.max_matching()  // -> 2
g.l  // -> {0, 1, -1}: the job of each worker; g.r is the worker of each job
auto [left, right] = g.min_vertex_cover();  // fewest vertices touching every edge
left.size() + right.size()  // -> 2: always equal to the matching
// the vertices NOT in the cover are a largest set with no edge inside
```

### `min_path_cover`

Fewest paths that cover every vertex of an acyclic graph:

```cpp
min_path_cover({{1}, {}, {1}})  // -> {{0, 1}, {2}}: edges 0 -> 1 and 2 -> 1, paths don't share vertices
```

### `min_path_cover`, `dag_closure`

The same when paths may share vertices:

```cpp
min_path_cover(dag_closure({{1}, {2, 3}, {}, {}, {1}})).size()  // -> 2: 0 -> 1 -> 2 and 4 -> 1 -> 3
```

### `max_antichain`

Most vertices such that none can reach another:

```cpp
max_antichain({{1}, {2, 3}, {}, {}, {1}}).size()  // -> 2
```

### `edge_coloring`

Color the edges so that edges sharing an end differ (e.g. rounds of a timetable):

```cpp
auto [colors, color] = edge_coloring(2, 2, {{0, 0}, {0, 1}, {1, 0}});  // {left, right}
colors  // -> 2
color[0] != color[1] && color[0] != color[2]  // -> true
```

### `hungarian`

Give every row its own column, cheapest total:

```cpp
auto [total, match] = hungarian({{1, 5}, {2, 9}});  // cost[row][column], rows <= columns
total  // -> 7
match  // -> {1, 0}: row 0 takes column 1
```

### `Blossom`

Most pairs in any graph:

```cpp
Blossom g(4);
g.add_edge(0, 1);
g.add_edge(1, 2);
g.add_edge(2, 0);
g.add_edge(2, 3);
g.run()  // -> 2
g.match  // -> {1, 0, 3, 2}: the partner of each vertex, -1 if none
```

### `WeightedBlossom`

Largest total weight in any graph:

```cpp
WeightedBlossom g(3);
g.add_edge(0, 1, 3);
g.add_edge(1, 2, 5);
g.run().first  // -> 5: .second is the number of pairs
g.match  // -> {-1, 2, 1}
```

### `stable_marriage`

No man and woman would both rather have each other than their partners:

```cpp
vector<vector<int>> men{{0, 1}, {0, 1}}, women{{1, 0}, {0, 1}};  // favorites first
stable_marriage(men, women)  // -> {1, 0}: man 0 gets woman 1
```

### `matroid_intersection`, `GraphicMatroid`, `ColorMatroid`

Most edges with no cycle and at most cap[c] edges of color c:

```cpp
GraphicMatroid forest(3, {{0, 1}, {1, 2}, {0, 2}});
ColorMatroid colors({0, 0, 1}, {1, 1});  // the color of each edge, and the limit of each color
auto in = matroid_intersection(3, forest, colors);  // 3 = number of elements (edges)
count(in.begin(), in.end(), 1)  // -> 2: in[i] says whether edge i was taken
```

## [`trees.cpp`](trees.cpp)

| You need ... | Use |
| --- | --- |
| the lowest common ancestor (LCA) or distance of two vertices | `LCA` |
| the k-th ancestor, or k-th vertex on a path | `BinaryLift` |
| to change values, and ask for the sum / max on a path or in a subtree | `HLD` with a segment tree |
| to count or optimize over all paths | `CentroidDecomp` |
| something for every subtree, such as "number of different colors" | `dsu_on_tree` |
| to answer many queries, each with a small set of important vertices | `virtual_tree` |
| a DP for every possible root | [`rerooting.cpp`](#rerootingcpp) |
| edges added and removed | [`link_cut_tree.cpp`](#link_cut_treecpp) |

All of them take an adjacency list with every edge in both directions. The root is 0 unless you pass another.

The examples use this tree: the root 0 has children 1 and 2, and 1 has children 3 and 4.

### `BinaryLift`

Jump upwards:

```cpp
vector<vector<int>> adj{{1, 2}, {0, 3, 4}, {0}, {1}, {1}};
BinaryLift t(adj);
t.kth_ancestor(3, 2)  // -> 0: -1 if you go above the root
t.lca(3, 4)  // -> 1
t.jump(3, 2, 1)  // -> 1: the path is 3, 1, 0, 2, and k = 0 is the start
```

### `LCA`

Lowest common ancestor and distances:

```cpp
vector<vector<int>> adj{{1, 2}, {0, 3, 4}, {0}, {1}, {1}};
LCA t(adj);
t.lca(3, 2)  // -> 0
t.dist(3, 2)  // -> 3
t.on_path(3, 2, 1)  // -> true: 1 is on the path from 3 to 2
```

### `LCA<>`

With edge lengths, adj[u] holds {neighbour, length}:

```cpp
vector<vector<pair<int, ll>>> adj{{{1, 10}}, {{0, 10}, {2, 5}}, {{1, 5}}};
LCA t(adj);
t.wdist(0, 2)  // -> 15
```

### `HLD`, `SegTree`, `Monoid`

Path and subtree sums; vertex v lives at position h.pos[v] of the segment tree:

```cpp
vector<vector<int>> adj{{1, 2}, {0, 3, 4}, {0}, {1}, {1}};
vector<ll> value{1, 2, 3, 4, 5};
HLD h(adj);
SegTree<Monoid> s(5);
for (int v = 0; v < 5; v++) s.set(h.pos[v], value[v]);
ll sum = 0;
h.path(3, 2, [&](int l, int r) { sum += s.query(l, r); });  // a path is a few ranges [l, r)
sum  // -> 10: 4 + 2 + 1 + 3
auto [l, r] = h.subtree(1);  // a subtree is one range
s.query(l, r)  // -> 11: 2 + 4 + 5
// to CHANGE a path, use a LazySegTree and call s.update(l, r, x) inside the lambda
// values on edges: keep the edge between v and its parent at h.pos[v], and call h.path(u, v, f, true)
```

### `CentroidDecomp`

The centroid tree is at most log2(n) + 1 levels deep; anc[u] = {centroid, distance} for each level:

```cpp
CentroidDecomp cd({{1}, {0, 2}, {1}});  // the path 0 - 1 - 2
cd.cpar  // -> {1, -1, 1}: the parent in the centroid tree
cd.anc[0]  // -> {{1, 1}, {0, 0}}
// every path u - v goes through some centroid c that is in both anc[u] and anc[v], and its length is the
// distance of u plus the distance of v; so
// keep something per centroid (nearest, count, ...), and loop over anc[u] for both updates and queries
```

### `NearestPainted`

Distance to the nearest painted vertex:

```cpp
NearestPainted t({{1}, {0, 2}, {1}});
t.paint(0);
t.closest(2)  // -> 2
```

### `TreeCanon`

Do two trees have the same shape?

```cpp
TreeCanon c;  // use ONE object for all the trees you compare
c.unrooted({{1}, {0, 2}, {1}}) == c.unrooted({{1, 2}, {0}, {0}})  // -> true: both are paths of 3 vertices
```

### `tree_diameter`

The longest path; adj[u] holds {neighbour, length}:

```cpp
vector<vector<pair<int, ll>>> adj{{{1, 10}}, {{0, 10}, {2, 5}}, {{1, 5}}};
auto [length, path] = tree_diameter(adj);
length  // -> 15
path.size()  // -> 3: the vertices from one end to the other
```

### `dsu_on_tree`

Number of different colors in every subtree:

```cpp
vector<vector<int>> adj{{1, 2}, {0, 3, 4}, {0}, {1}, {1}};
vector<int> color{7, 8, 7, 8, 9}, cnt(10), ans(5);
int distinct = 0;
auto add = [&](int v) { distinct += cnt[color[v]]++ == 0; };     // v joins the current set
auto remove = [&](int v) { distinct -= --cnt[color[v]] == 0; };  // v leaves it
auto answer = [&](int v) { ans[v] = distinct; };  // now the set is exactly the subtree of v
dsu_on_tree(adj, 0, add, remove, answer);
ans  // -> {3, 2, 1, 1, 1}
```

### `virtual_tree`

A small tree with only the chosen vertices and their LCAs, to run a DP on:

```cpp
vector<vector<int>> adj{{1, 2}, {0, 3, 4}, {0}, {1}, {1}};
LCA l(adj);
auto [nodes, par] = virtual_tree({3, 4}, l);
nodes.size()  // -> 3: 1 (their LCA), 3 and 4
par[0]  // -> -1: par[i] is the parent of nodes[i], as a vertex, and parents come first
// so loop i from the last node down to 1 and push the value of nodes[i] into vertex par[i];
// the length of the edge between them is l.dist(par[i], nodes[i])
```

### `cartesian_tree`

Smallest element on top, then the same for the left and right parts:

```cpp
cartesian_tree({3, 1, 2})  // -> {1, -1, 1}
```

### `tree_distance_counts`

Number of pairs at each distance:

```cpp
tree_distance_counts({{1}, {0, 2}, {1}})  // -> {0, 2, 1}: 2 pairs at distance 1, 1 pair at distance 2
```

### `ContourQuery`

Sum over all vertices whose distance from u is in [l, r):

```cpp
ContourQuery<ll> c({{1}, {0, 2}, {1}});
c.add(2, 10);
c.sum(0, 1, 3)  // -> 10: vertices at distance 1 or 2 from 0
```

### `IndependentSet`, `DynamicTreeDP`

Heaviest set with no two neighbours, while the weights change:

```cpp
vector<ll> w{1, 5, 1};
DynamicTreeDP<IndependentSet> d({{1}, {0, 2}, {1}}, w);
IndependentSet::best(d.all())  // -> 5
d.set(0, 9);
IndependentSet::best(d.all())  // -> 10
```

## [`rerooting.cpp`](rerooting.cpp)

Use `rerooting` when you must solve "do a DP on this tree rooted at v" for **every** v. You write the DP for one fixed root
as four small functions, and `rerooting(adj)` gives the answer for all n roots in O(n).

What to write (`T` is the type of the DP value):

| Function | Meaning |
| --- | --- |
| `id()` | the value of "no children": 0 for sums, minus infinity for max |
| `merge(a, b)` | combine what two children give: `a + b`, or `max(a, b)` |
| `lift(x, from, to, e)` | move the finished value `x` of child `from` up edge `e` to its parent `to` (add its length?) |
| `finish(x, v)` | `x` is all children combined; add vertex `v` itself to get v's value |

So `value(v) = finish(merge of lift(value(child)) over all children, v)`, and `ans[v]` is `value(v)` with v as the root.

The adjacency list needs edge numbers: `adj[u]` holds `{neighbour, edge number}`, and both directions of an edge have the
same number, as in the first example.

### `SumDist`, `rerooting`

Sum of the distances from each vertex to all others:

```cpp
vector<pair<int, int>> edges{{0, 1}, {1, 2}};  // the path 0 - 1 - 2
vector<vector<pair<int, int>>> adj(3);
for (int i = 0; i < 2; i++) {
    auto [u, v] = edges[i];
    adj[u].push_back({v, i});
    adj[v].push_back({u, i});
}
auto ans = rerooting<SumDist>(adj);
ans[0].first  // -> 3: distances 1 + 2
ans[1].first  // -> 2
```

### `MaxDist`, `rerooting`

Farthest vertex, when the edges have lengths; data goes inside the struct:

```cpp
vector<vector<pair<int, int>>> adj{{{1, 0}}, {{0, 0}, {2, 1}}, {{1, 1}}};
vector<ll> length{10, 1};  // by edge number
rerooting(adj, MaxDist{length})  // -> {11, 10, 11}
```

### `rerooting`

Your own DP: size of the largest part left when v is removed:

```cpp
struct Largest {
    using T = pll;  // {number of vertices, biggest child}
    static T id() { return {0, 0}; }
    static T merge(const T &a, const T &b) { return {a.first + b.first, max(a.second, b.second)}; }
    static T lift(const T &x, int, int, int) { return {x.first, x.first}; }
    static T finish(const T &x, int) { return {x.first + 1, x.second}; }
};
vector<vector<pair<int, int>>> adj{{{1, 0}}, {{0, 0}, {2, 1}}, {{1, 1}}};
auto ans = rerooting<Largest>(adj);
ans[0].second  // -> 2
ans[1].second  // -> 1
```

### `PathComposite`, `rerooting`

Edge e turns x into b x + c; sum over all y of a[y] carried along the path to each vertex:

```cpp
vector<vector<pair<int, int>>> adj{{{1, 0}}, {{0, 0}}};
PathComposite s;
s.val = {5, 7};    // the values a[v]
s.edge = {{2, 1}};  // edge 0: x -> 2x + 1
rerooting(adj, s)[0].first  // -> 20: 5 + (2 * 7 + 1)
```

## [`link_cut_tree.cpp`](link_cut_tree.cpp)

A set of trees where you can add and remove edges at any time, and ask about paths. If edges are only added and you only
ask "are they connected?", a `DSU` is enough.

| You need ... | Use |
| --- | --- |
| sums (path or subtree), or LCA | `LinkCutTree` |
| max, min or anything else on a path | `LinkCutPath` |
| an MST that is updated as edges arrive | `IncrementalMSF` |
| to add a value to a whole subtree | [`euler_tour_tree.cpp`](#euler_tour_treecpp) |

### `LinkCutTree`

Path and subtree sums; all values start at 0:

```cpp
LinkCutTree t(4);
for (int v = 0; v < 4; v++) t.set(v, v + 1);  // values 1, 2, 3, 4
t.link(0, 1);
t.link(1, 2);
t.link(1, 3);
t.link(0, 3)  // -> false: that would close a cycle, so nothing happens
t.path_sum(0, 2)  // -> 6: 1 + 2 + 3
t.subtree_sum(1, 0)  // -> 9: the part hanging from 1 when 0 is the root
t.cut(1, 3);
t.connected(0, 3)  // -> false
t.reroot(0);  // path_sum and subtree_sum change the root, so set it again before lca
t.lca(1, 2)  // -> 1
```

### `LinkCutPath`, `MaxM`

Maximum on a path (any monoid from `monoids.cpp` works):

```cpp
LinkCutPath<MaxM> t({5, 9, 2});  // the starting values
t.link(0, 1);
t.link(1, 2);
t.fold(0, 2)  // -> 9
t.set(1, 0);
t.fold(0, 2)  // -> 5
```

### `IncrementalMSF`

Keep a minimum spanning tree while edges are added:

```cpp
IncrementalMSF m(3);
m.add_edge(0, 1, 5);
m.add_edge(1, 2, 1);
m.add_edge(0, 2, 2)  // -> 0: edge 0 is no longer needed; -1 would mean no edge was dropped
m.total  // -> 3
```

## [`euler_tour_tree.cpp`](euler_tour_tree.cpp)

A set of trees where you can add and remove edges at any time, and add to or sum whole subtrees. For questions about
**paths** use [`link_cut_tree.cpp`](#link_cut_treecpp) instead.

### `EulerTourTree`

Values start at 0:

```cpp
EulerTourTree t(4);
t.link(0, 1);  // check connected(u, v) first if they might already be connected
t.link(1, 2);
t.link(1, 3);
t.add(3, 7);
t.subtree_add(1, 0, 10);  // the part hanging from 1 when its neighbour 0 is above it: 1, 2 and 3
t.subtree_sum(1, 0)  // -> 37
t.cut(1, 3);
t.component_sum(0)  // -> 20: vertices 0, 1, 2
t.component_sum(3)  // -> 17
```

## [`cycles.cpp`](cycles.cpp)

### `directed_cycle`

Find a cycle, one-way edges:

```cpp
directed_cycle(3, {{0, 1}, {1, 2}, {2, 1}})  // -> {1, 2}: edge numbers; empty if there is no cycle
```

### `undirected_cycle`

Find a cycle, two-way edges:

```cpp
auto [verts, ids] = undirected_cycle(4, {{0, 1}, {1, 2}, {2, 3}, {3, 1}});
verts.size()  // -> 3: 1, 2, 3 in some order around the cycle; empty if there is none
```

### `FunctionalGraph`

Every vertex v has exactly one arrow out, to f[v] ("teleporters", "successor graph"):

```cpp
FunctionalGraph g({1, 2, 0, 0, 3});  // 4 -> 3 -> 0 -> 1 -> 2 -> 0
g.jump(4, 3)  // -> 1: where you are after 3 steps from 4
g.jump(4, 1000000000000)  // -> 2: the number of steps can be huge
g.dist(4, 2)  // -> 4: steps from 4 to 2, -1 if you never get there
g.depth[4]  // -> 2: steps before entering a cycle
g.cycles[g.cyc[4]].size()  // -> 3: length of that cycle
```

### `bipartition`

Split the vertices into two sides so that every edge joins different sides:

```cpp
auto [side, odd] = bipartition({{1}, {0, 2}, {1}});  // edges 0 - 1 and 1 - 2
side  // -> {0, 1, 0}: empty if impossible, and then odd is a cycle of odd length
```

## [`triangles.cpp`](triangles.cpp)

### `enumerate_triangles`

Count triangles, or do something with each one:

```cpp
int count = 0;
enumerate_triangles(4, {{0, 1}, {1, 2}, {0, 2}, {2, 3}}, [&](int a, int b, int c) { count++; });
count  // -> 1: a, b, c would be 0, 1, 2 in some order; each edge must be listed only once
```

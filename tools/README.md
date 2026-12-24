# Tools

Small tools for debugging and upsolving. The `.html` ones are single files that work offline: open one in a browser and
paste the input. The command line tools for stress testing, interactive problems and copying templates are in
[`cpp_templates/contest`](../cpp_templates/contest/_contest_docs.md).

| Tool | Use it to |
| --- | --- |
| [`graph_visualizer.html`](graph_visualizer.html) | draw a graph or tree from a test case |
| [`geometry_viewer.html`](geometry_viewer.html) | draw points, segments, lines, circles and polygons |
| [`table_checker.html`](table_checker.html) | see if `dnc_opt`, `monge_dp` or `knuth_opt` can work for a cost |
| [`find_pattern.py`](find_pattern.py) | guess the formula from the first few answers |

## [`graph_visualizer.html`](graph_visualizer.html)

Paste the test case as it is, e.g. a tree with n = 5:

```
5
1 2
1 3
3 4
3 5
```

It also reads `n m` and edges (with weights), parent arrays, adjacency matrices and inputs with several tests. The line
under the settings says how the input was read; if that's wrong, set the format by hand. Drag a vertex to move it, drag
the background to pan and scroll to zoom.

"Show" draws the right answer on top, to compare with your output:

- Bridges, cut vertices: marked in red. Equal lines in an edge list are parallel edges, so they aren't bridges.
- SCCs: vertices of the same component get the same number, and the same color if there are at least 2 of them. The numbers
  are the `comp[]` of [`scc.cpp`](../cpp_templates/graphs/scc.cpp) when the edges are added in input order. This turns on
  Directed.
- Subtree sizes: next to every vertex, for the root in "Root". For the tree above, vertex 1 has 5 and vertex 3 has 3.

## [`geometry_viewer.html`](geometry_viewer.html)

A line with 2 numbers is a point, 4 numbers a segment, 3 numbers a circle (x, y, r). A line with one number (like `n`), a
blank line or one of the words `points`, `polygon`, `path`, `lines` starts a new group:

```
polygon
0 0
0 4
4 4
4 0
2 0

lines
0 0 1 1
```

The polygon is described as `clockwise, 2 * area = 32, convex; no turn at 4`: it has the wrong direction for code that
wants counterclockwise, and vertex 4 is in the middle of a side. It also reports repeated points and polygons that cross
themselves. "Hull" draws the convex hull of all the points and segments, to compare with yours.

## [`table_checker.html`](table_checker.html)

Print the cost for a small case, with INF where there is no cell, and paste it. For cost(i, j) = (j - i)^2:

```
INF 1 4 9
INF INF 1 4
INF INF INF 1
```

It says `Monge: yes`, so `dnc_opt` and `monge_dp` should work. If it's not Monge, the four cells that break it are marked.
The best cell of every column is outlined; you can also paste prev[k] + cost(k, j) to see if the best k ever goes back.

One bad table proves that an optimization is wrong, but a good one doesn't prove that it's right, so try a few.

## [`find_pattern.py`](find_pattern.py)

Give it the answers of a brute force for n = 1, 2, 3, ...:

```
$ python tools/find_pattern.py 1 2 5 14 42 132 429 1430
s[1..8] = 1, 2, 5, 14, 42, 132, 429, 1430
  (n + 1) s[n] = (4 n - 2) s[n-1]
      4 to spare, next: 4862, 16796, 58786
```

"4 to spare" means that 4 more terms agreed than were needed to find the rule. With only 2 or 3 it can be a coincidence, so
check the next terms with the brute force.

A different formula for even and odd n:

```
$ python tools/find_pattern.py 0 1 2 4 6 9 12 16 20 25
s[1..10] = 0, 1, 2, 4, 6, 9, 12, 16, 20, 25
  n^2 / 4 if n mod 2 = 0; (n^2 - 1) / 4 if n mod 2 = 1
      2 to spare, next: 30, 36, 42
```

- The first term is for n = 1; use `--start 0` if it's for n = 0.
- If the answers are mod a prime, add `--mod 998244353`.
- From a file, or straight from the brute force: `python brute.py | python tools/find_pattern.py`

# Geometry: how to use

A short guide and small working examples for the templates in this folder. The names in each heading are what to give to
[`grab.py`](../contest/grab.py), and `// ->` shows the result of that line. For a list of everything here with its complexity, see
[`cpp_templates/README.md`](../README.md#geometry).

- [`geometry.cpp`](#geometrycpp): `Point`, `angle`, `sort_by_angle`, `proj_line`, `line_inter`, `seg_intersect`, `any_seg_inter`, `polygon_area`, `convex_hull`, `in_convex`, `cut_polygon`, `convex_polygon_inter`, `polygon_union_area`, `half_plane_intersection`, `lattice_boundary`, `extreme_vertex`, `circle_line_inter`, `min_enclosing_circle`, `circle_polygon_area`, `triangle_area`, `centroid`, `excenter`, `closest_pair`, `polygon_width`, `KDTree`, `delaunay_edges`, `TriangleCounter`, `Point3T`, `dist_line_3d`, `great_circle_dist`, `convex_hull_3d`

## [`geometry.cpp`](geometry.cpp)

- `Point` has real coordinates (long double) and `PointI` has integer ones (long long). Prefer `PointI` when the input is
  integer and the function allows it: there are no rounding errors.
- Polygons are lists of corners in order, without repeating the first one. CCW = counter-clockwise.
- Never compare real numbers with `==`, use `fabsl(a - b) < EPS`.

### Points

#### `Point`, `cross`, `dot`

The two basic tools:

```cpp
PointI a(0, 0), b(4, 0), c(4, 3);
cross(a, b, c)  // -> 12: > 0 left turn at b, < 0 right turn, 0 on one line; it is twice the triangle's area
dot(b - a, c - b)  // -> 0: 0 means a right angle, > 0 less than 90 degrees, < 0 more
dist(a, c)  // -> 5
norm(c - a)  // -> 25: squared distance, exact for integers
```

#### `angle`, `rotate`

In radians; degrees * PI / 180:

```cpp
angle(Point(1, 0), Point(0, 0), Point(0, 1))  // -> PI / 2: the angle at the middle point
rotate(Point(1, 0), PI / 2).y  // -> 1: counter-clockwise around the origin
```

#### `sort_by_angle`

Order points around a center:

```cpp
vector<Point> p{{0, 1}, {1, 0}, {-1, 0}};
sort_by_angle(p);
p  // -> {{1, 0}, {0, 1}, {-1, 0}}
```

### Lines and segments (a line is given by two points on it)

#### `proj_line`, `proj_seg`, `dist_pt_line`

Closest point on a line, closest point on a segment, distance to a line:

```cpp
proj_line(Point(5, 2), Point(0, 0), Point(4, 0))  // -> {5, 0}
proj_seg(Point(5, 2), Point(0, 0), Point(4, 0))  // -> {4, 0}
dist_pt_line(Point(5, 2), Point(0, 0), Point(4, 0))  // -> 2
```

#### `line_inter`

Where two lines cross; with true at the end, two segments:

```cpp
*line_inter({0, 0}, {2, 2}, {0, 2}, {2, 0})  // -> {1, 1}: nullopt if there is no single point, so check first
```

#### `seg_intersect`, `seg_seg_dist`

Do two segments touch, and how far apart are they?

```cpp
seg_intersect(PointI(0, 0), PointI(2, 2), PointI(0, 2), PointI(2, 0))  // -> true
seg_seg_dist({0, 0}, {2, 0}, {0, 3}, {2, 3})  // -> 3
```

#### `any_seg_inter`

Do any two of many segments touch?

```cpp
any_seg_inter({{{0, 0}, {2, 2}}, {{5, 5}, {6, 6}}})  // -> {-1, -1}: else the numbers of two that do
```

### Polygons

#### `polygon_area`, `polygon_centroid`, `in_polygon`

Any simple polygon:

```cpp
vector<Point> square{{0, 0}, {2, 0}, {2, 2}, {0, 2}};
polygon_area(square)  // -> 4
polygon_centroid(square)  // -> {1, 1}
in_polygon(Point(1, 1), square)  // -> 1: 1 inside, 0 on the edge, -1 outside
```

#### `convex_hull`

Smallest convex polygon around the points (CCW):

```cpp
vector<PointI> p{{0, 0}, {2, 0}, {1, 1}, {2, 2}, {0, 2}};
convex_hull(p)  // -> {{0, 0}, {2, 0}, {2, 2}, {0, 2}}
```

#### `in_convex`

Like `in_polygon` but O(log n), for a convex hull:

```cpp
vector<Point> square{{0, 0}, {2, 0}, {2, 2}, {0, 2}};
in_convex(Point(1, 1), square)  // -> true
```

#### `cut_polygon`

Keep the part on the left of the line a -> b:

```cpp
vector<Point> square{{0, 0}, {2, 0}, {2, 2}, {0, 2}};
polygon_area(cut_polygon(square, {1, 0}, {1, 2}))  // -> 2
```

#### `convex_polygon_inter`, `minkowski_sum`

Common part of two convex polygons, and all sums a + b:

```cpp
vector<Point> a{{0, 0}, {2, 0}, {2, 2}, {0, 2}}, b{{1, 1}, {3, 1}, {3, 3}, {1, 3}};
polygon_area(convex_polygon_inter(a, b))  // -> 1
polygon_area(minkowski_sum(a, b))  // -> 16
```

#### `polygon_union_area`

Total area covered; every polygon must be CCW:

```cpp
polygon_union_area({{{0, 0}, {2, 0}, {2, 2}, {0, 2}}, {{1, 1}, {3, 1}, {3, 3}, {1, 3}}})  // -> 7
```

#### `half_plane_intersection`

The region to the left of ALL lines a -> b:

```cpp
vector<pair<Point, Point>> lines{{{0, 0}, {1, 0}}, {{1, 0}, {0, 1}}, {{0, 1}, {0, 0}}};
polygon_area(half_plane_intersection(lines))  // -> 0.5
```

#### `lattice_boundary`, `lattice_interior`

Integer points on the edge and inside:

```cpp
vector<PointI> square{{0, 0}, {2, 0}, {2, 2}, {0, 2}};
lattice_boundary(square)  // -> 8
lattice_interior(square)  // -> 1
```

#### `extreme_vertex`, `convex_tangents`, `convex_line_inter`

O(log n) questions about a convex hull (CCW):

```cpp
vector<PointI> h{{0, 0}, {2, 0}, {3, 1}, {2, 2}, {0, 2}};
extreme_vertex(h, PointI(1, 0))  // -> 2: the corner furthest in direction (1, 0)
convex_line_inter(h, PointI(1, 0), PointI(1, 5))  // -> {0, 3}: in at edge h[0] h[1], out at h[3] h[4]
set<int> touch;
auto [i, j] = convex_tangents(h, PointI(9, 1));
set<int>{i, j}  // -> {1, 3}: seen from (9, 1), h[1] and h[3] are the outermost corners
```

### Circles (a center and a radius)

#### `circle_line_inter`, `circle_circle_inter`, `tangent_points`, `circle_tangents`

0, 1, 2, ... points or lines:

```cpp
circle_line_inter({0, 0}, 5, {3, 0}, {3, 1}).size()  // -> 2: (3, 4) and (3, -4)
circle_circle_inter({0, 0}, 1, {2, 0}, 1).size()  // -> 1: they touch
tangent_points({5, 0}, {0, 0}, 3).size()  // -> 2
circle_tangents({0, 0}, 1, {5, 0}, 1).size()  // -> 4
```

#### `min_enclosing_circle`

Smallest circle around the points:

```cpp
min_enclosing_circle({{0, 0}, {2, 0}, {1, 0}}).second  // -> 1: .first is the center
```

#### `circle_polygon_area`, `circle_union_area`

Common area with a polygon, and area covered by many circles:

```cpp
circle_polygon_area({1, 1}, 5, {{0, 0}, {2, 0}, {2, 2}, {0, 2}})  // -> 4
circle_union_area({{{0, 0}, 1}, {{5, 0}, 1}})  // -> 2 * PI
```

### Triangles

#### `triangle_area`, `inradius`, `cyclic_quad_area`

From the side lengths:

```cpp
triangle_area(3, 4, 5)  // -> 6
inradius(3, 4, 5)  // -> 1
cyclic_quad_area(1, 1, 1, 1)  // -> 1
```

#### `centroid`, `circumcenter`, `orthocenter`, `incenter`

Centers of the triangle A, B, C:

```cpp
Point A(0, 0), B(4, 0), C(0, 4);
circumcenter(A, B, C)  // -> {2, 2}: same distance from the three corners
abs(orthocenter(A, B, C))  // -> 0: where the heights meet
fabsl(incenter(A, B, C).x - inradius(4, 4, sqrtl(32))) < EPS  // -> true: same distance from the three sides
centroid(Point(0, 0), Point(3, 0), Point(0, 3))  // -> {1, 1}
```

#### `excenter`, `brocard`, `symmedian`, `bary`, `trilinear`

Rarer centers, called the same way:

```cpp
symmedian(Point(0, 0), Point(4, 0), Point(0, 4))  // -> {1, 1}
```

### Many points

#### `closest_pair`, `furthest_pair`

The numbers of the two points:

```cpp
vector<PointI> p{{0, 0}, {10, 0}, {1, 0}, {4, 4}};
auto [i, j] = closest_pair(p);
dist(p[i], p[j])  // -> 1
auto [k, l] = furthest_pair(p);
dist(p[k], p[l])  // -> 10
```

#### `polygon_width`, `min_area_rect`

Narrowest strip and smallest rectangle around the points:

```cpp
vector<Point> p{{0, 0}, {4, 0}, {4, 1}, {0, 1}};
polygon_width(p)  // -> 1
min_area_rect(p).first  // -> 4
```

#### `KDTree`

Nearest points to a query point:

```cpp
KDTree t({{0, 0}, {10, 0}, {1, 0}});
t.knn({2, 0}, 2)  // -> {2, 0}: the 2 nearest, nearest first
```

#### `delaunay_edges`

Few edges that surely contain the shortest spanning tree (for kruskal), when distance is straight:

```cpp
delaunay_edges({{0, 0}, {1, 0}, {0, 1}}).size()  // -> 3
```

#### `TriangleCounter`

Many questions "how many points are inside this triangle?":

```cpp
vector<PointI> corners{{0, 0}, {9, 0}, {0, 9}}, points{{1, 1}, {8, 8}};
TriangleCounter t(corners, points);
t.count(0, 1, 2)  // -> 1
```

### 3D

#### `Point3T`, `dist_pt_plane`, `proj_plane`

The plane a x + b y + c z + d = 0:

```cpp
dist_pt_plane(Point3(0, 0, 5), 0, 0, 1, -2)  // -> 3: distance to the plane z = 2
proj_plane(Point3(0, 0, 5), 0, 0, 1, -2).z  // -> 2
```

#### `dist_line_3d`

Distance between the lines AB and CD:

```cpp
dist_line_3d({0, 0, 0}, {1, 0, 0}, {0, 0, 7}, {0, 1, 7})  // -> 7
```

#### `great_circle_dist`, `great_circle_angle`

Distance on a sphere: latitude 1, longitude 1, latitude 2, longitude 2, radius:

```cpp
great_circle_dist(0, 0, 0, 90, 2)  // -> PI: a quarter of the way around
```

#### `convex_hull_3d`

Hull of points with integer coordinates, as triangles:

```cpp
vector<Point3I> p{{0, 0, 0}, {1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
convex_hull_3d(p).size()  // -> 4: .p has the 3 corners of a triangle, .q points outwards
```

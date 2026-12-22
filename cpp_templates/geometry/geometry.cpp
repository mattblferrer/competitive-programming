// Contents
//   PointT                   2D point / vector over any number type: Point (long double) and PointI (ll, exact)
//   dot                      dot product, O(1)
//   cross                    cross product, O(1)
//   norm                     squared length, O(1)
//   abs                      length, O(1)
//   dist                     distance between a and b, O(1)
//   angle                    angle abc at b in radians, in [0, pi], O(1)
//   rotate                   rotate a counter-clockwise by d radians about pivot (default the origin), O(1)
//   proj_line                projection of p onto the line ab, O(1)
//   proj_seg                 closest point to p on the segment ab, O(1)
//   dist_pt_line             distance from p to the line ax + by + c = 0, O(1)
//   line_inter               intersection of lines ab and cd (segments if seg), nullopt if there is none
//   seg_intersect            true if the closed segments ab and cd share a point (touching and collinear overlap...
//   seg_seg_dist             distance between the segments ab and cd, 0 if they intersect, O(1)
//   circle_line_inter        intersection points of the circle (c, r) and the line ab: 0, 1 (tangent), or 2 points
//   circle_circle_inter      intersection points of circles (c1, r1) and (c2, r2): 0, 1 (tangent), or 2 points
//   tangent_points           points where the tangent lines from p touch the circle (c, r): 0, 1, or 2 points, O(1)
//   circle_tangents          common tangent lines of two circles, each as its two touching points, O(1)
//   circle_polygon_area      area of the intersection of a circle and a simple polygon, O(n)
//   polygon_area             area of a simple polygon, O(n)
//   triangle_area            area of a triangle from its side lengths (Heron), O(1)
//   cyclic_quad_area         area of a cyclic quadrilateral (opposite angles sum to 180 degrees) from its side...
//   polygon_centroid         centroid (center of mass) of a simple polygon with nonzero area, O(n)
//   convex_hull              convex hull in counter-clockwise order (monotone chain), O(n log n)
//   in_polygon               1 if q is strictly inside polygon p, 0 if on its boundary, -1 if outside, O(n)
//   cut_polygon              part of polygon p to the left of the directed line a -> b, O(n)
//   bary                     point with barycentric weights a, b, c in triangle ABC, O(1)
//   trilinear                point with trilinear coordinates a : b : c in triangle ABC, O(1)
//   centroid                 centroid of a triangle, O(1)
//   circumcenter             circumcenter of a non-degenerate triangle, O(1)
//   orthocenter              orthocenter of a non-degenerate triangle, O(1)
//   incenter                 incenter of a triangle, O(1)
//   inradius                 inradius of a triangle from its side lengths, O(1)
//   excenter                 excenter opposite A; cycle the arguments for the other two, O(1)
//   brocard                  first Brocard point of a triangle (CCW); swap B and C for the other one, O(1)
//   symmedian                symmedian point of a triangle, O(1)
//   convex_polygon_inter     intersection of two convex polygons as a convex polygon, O(nm + (n + m) log(n + m))
//   lattice_boundary         number of lattice points on the boundary of a polygon of PointI, O(n log C)
//   lattice_interior         number of lattice points strictly inside a polygon of PointI (Pick's theorem), O(n log C)
//   min_enclosing_circle     smallest circle containing all points, returned as {center, radius}, O(n) expected
//   furthest_pair            indices of two points at the largest distance (rotating calipers), n >= 2, O(n log n)
//   polygon_width            smallest distance between two parallel lines containing all points between them...
//   closest_pair             indices of two points at the smallest distance (line sweep), n >= 2, O(n log n)
//   any_seg_inter            two segments that intersect, or {-1, -1} if no two do (Shamos-Hoey sweep), O(n log n)
//   KDTree                   2D tree for nearest neighbor queries, answering with the indices of the points
//   Point3T                  3D point / vector over any number type: Point3 (long double) and Point3I (ll, exact)
//   proj_plane               projection of p onto the plane ax + by + cz + d = 0, O(1)
//   dist_pt_plane            distance from p to the plane ax + by + cz + d = 0, O(1)
//   dist_line_3d             distance between the 3D lines AB and CD, O(1)
//   great_circle_dist        great-circle distance between two points given as latitude and longitude in degrees
//   great_circle_angle       great-circle angle in radians between two 3D vectors, O(1)
//   Face                     triangular face of a 3D hull, for convex_hull_3d
//   convex_hull_3d           3D convex hull with integer coordinates, O(n^2)
//   in_convex                true if q is inside or on the convex polygon h (strict hull in CCW order, at least 3...
//   convex_search            cyclic binary search over the vertices of a convex polygon, for the three below, O(log n)
//   extreme_vertex           index of a vertex of a convex polygon furthest in direction d, O(log n)
//   convex_tangents          vertices where the two tangents from an outside point touch a convex polygon, O(log n)
//   convex_line_inter        the two edges of a convex polygon that a line meets, O(log n)
//   min_area_rect            smallest-area rectangle (at any angle) containing all points, O(n log n)
//   sort_by_angle            sorts p by polar angle around o, counter-clockwise from direction s (default angle 0);
//                            atan2 order supported
//   minkowski_sum            Minkowski sum of two convex polygons given as strict hulls in CCW order
//   half_plane_intersection  intersection of half-planes as a CCW polygon
//   polygon_union_area       area of the union of simple polygons, each in CCW order
//   circle_union_area        area of the union of circles {center, radius}, O(n^2 log n)
//   delaunay_edges           Delaunay triangulation edges of PointI points (they contain a Euclidean MST), O(n log n)
//   TriangleCounter          number of PointI points strictly inside triangles of given points, O(n^2 m) build,
//                            O(1) per query

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using pll = pair<ll, ll>;
using i128 = __int128;
const ld PI = acosl(-1);
const ld EPS = 1e-9;

// 2D point / vector over T: Point (long double) for everything below, PointI (ll) for the integer-only functions
// (lattice_*, delaunay_edges, TriangleCounter); dot, cross, norm, seg_intersect, polygon_area, convex_hull, in_polygon,
// furthest_pair, closest_pair, extreme_vertex, convex_tangents and convex_line_inter work on both, and are exact on
// PointI for |coordinates| up to ~1e9
//   +, -, * scalar, / scalar   vector arithmetic, O(1)
//   ==, <                      exact comparisons (< is by x, then y), O(1)
// memory: 2 T: 32 bytes for Point, 16 for PointI
template <class T>
struct PointT {
    T x, y;
    PointT(T x = 0, T y = 0): x(x), y(y) {}
    PointT operator+(const PointT &o) const { return {x + o.x, y + o.y}; }
    PointT operator-(const PointT &o) const { return {x - o.x, y - o.y}; }
    PointT operator*(T k) const { return {x * k, y * k}; }
    PointT operator/(T k) const { return {x / k, y / k}; }
    bool operator==(const PointT &o) const { return x == o.x && y == o.y; }
    bool operator<(const PointT &o) const { return x != o.x ? x < o.x : y < o.y; }
};
using Point = PointT<ld>;
using PointI = PointT<ll>;

// dot product, O(1)
template <class T>
T dot(PointT<T> a, PointT<T> b) { return a.x * b.x + a.y * b.y; }

// cross product, O(1)
template <class T>
T cross(PointT<T> a, PointT<T> b) { return a.x * b.y - a.y * b.x; }

// cross product of b - a and c - a; positive if a, b, c turn counter-clockwise, O(1)
template <class T>
T cross(PointT<T> a, PointT<T> b, PointT<T> c) { return cross(b - a, c - a); }

// squared length, O(1)
template <class T>
T norm(PointT<T> a) { return dot(a, a); }

// length, O(1)
template <class T>
ld abs(PointT<T> a) { return hypotl(a.x, a.y); }

// distance between a and b, O(1)
template <class T>
ld dist(PointT<T> a, PointT<T> b) { return abs(a - b); }

// angle abc at b in radians, in [0, pi], O(1)
ld angle(Point a, Point b, Point c) {
    return fabsl(remainderl(atan2l((a - b).y, (a - b).x) - atan2l((c - b).y, (c - b).x), 2 * PI));
}

// rotate a counter-clockwise by d radians about pivot (default the origin), O(1)
Point rotate(Point a, ld d, Point pivot = Point()) {
    Point v = a - pivot;
    return pivot + Point(v.x * cosl(d) - v.y * sinl(d), v.x * sinl(d) + v.y * cosl(d));
}

// projection of p onto the line ab, O(1)
Point proj_line(Point p, Point a, Point b) { return a + (b - a) * (dot(p - a, b - a) / norm(b - a)); }

// closest point to p on the segment ab, O(1)
Point proj_seg(Point p, Point a, Point b) {
    if (a == b) return a;
    return a + (b - a) * min<ld>(1, max<ld>(0, dot(p - a, b - a) / norm(b - a)));
}

// distance from p to the line ax + by + c = 0, O(1)
ld dist_pt_line(Point p, ld a, ld b, ld c) { return fabsl(a * p.x + b * p.y + c) / hypotl(a, b); }

// distance from p to the line ab, O(1)
ld dist_pt_line(Point p, Point a, Point b) { return fabsl(cross(a, b, p)) / dist(a, b); }

// intersection of lines ab and cd (segments if seg), nullopt if there is none; collinear segments return their
// point only if they touch at exactly one point, O(1)
optional<Point> line_inter(Point a, Point b, Point c, Point d, bool seg = false) {
    Point ab = b - a, cd = d - c, ac = c - a;
    ld det = -cross(ab, cd), ds = cross(cd, ac), dt = cross(ab, ac);
    if (fabsl(det) < EPS) {
        if (seg && fabsl(ds) < EPS) {
            Point p[] = {a, b, c, d};
            sort(p, p + 4);
            if (dist(p[1], p[2]) < EPS) return p[1];
        }
        return nullopt;
    }
    ld s = ds / det, t = dt / det;
    if (seg && (min(s, t) < -EPS || max(s, t) > 1 + EPS)) return nullopt;
    return a + ab * s;
}

// true if the closed segments ab and cd share a point (touching and collinear overlap count), O(1)
// either they cross properly, or an endpoint of one lies on the other
template <class T>
bool seg_intersect(PointT<T> a, PointT<T> b, PointT<T> c, PointT<T> d) {
    auto sgn = [](ld v) { return (v > EPS) - (v < -EPS); };
    if (sgn(cross(a, b, c)) * sgn(cross(a, b, d)) < 0 && sgn(cross(c, d, a)) * sgn(cross(c, d, b)) < 0) return true;
    auto on = [](PointT<T> p, PointT<T> q, PointT<T> r) {  // r on segment pq
        if constexpr (is_integral_v<T>) return cross(p, q, r) == 0 && dot(p - r, q - r) <= 0;
        else return dist(proj_seg(r, p, q), r) < EPS;
    };
    return on(a, b, c) || on(a, b, d) || on(c, d, a) || on(c, d, b);
}

// distance between the segments ab and cd, 0 if they intersect, O(1)
ld seg_seg_dist(Point a, Point b, Point c, Point d) {
    if (seg_intersect(a, b, c, d)) return 0;
    return min({dist(proj_seg(a, c, d), a), dist(proj_seg(b, c, d), b), dist(proj_seg(c, a, b), c),
                dist(proj_seg(d, a, b), d)});
}

// intersection points of the circle (c, r) and the line ab: 0, 1 (tangent), or 2 points, O(1)
vector<Point> circle_line_inter(Point c, ld r, Point a, Point b) {
    Point p = proj_line(c, a, b);
    ld d = dist(c, p);
    if (d > r + EPS) return {};
    if (d > r - EPS) return {p};
    Point v = (b - a) * (sqrtl(r * r - d * d) / dist(a, b));
    return {p + v, p - v};
}

// intersection points of circles (c1, r1) and (c2, r2): 0, 1 (tangent), or 2 points; identical circles give none, O(1)
vector<Point> circle_circle_inter(Point c1, ld r1, Point c2, ld r2) {
    ld d = dist(c1, c2);
    if (d < EPS || d > r1 + r2 + EPS || d < fabsl(r1 - r2) - EPS) return {};
    ld a = (r1 * r1 - r2 * r2 + d * d) / (2 * d);
    Point v = (c2 - c1) / d, m = c1 + v * a;
    ld h2 = r1 * r1 - a * a;
    if (h2 < EPS) return {m};
    Point n = Point(-v.y, v.x) * sqrtl(h2);
    return {m + n, m - n};
}

// points where the tangent lines from p touch the circle (c, r): 0 (p inside), 1 (p on the circle), or 2 points, O(1)
vector<Point> tangent_points(Point p, Point c, ld r) {
    Point v = p - c;
    ld d = abs(v);
    if (d < r - EPS) return {};
    if (d < r + EPS) return {p};
    Point m = c + v * (r * r / (d * d)), h = Point(-v.y, v.x) * (r * sqrtl(d * d - r * r) / (d * d));
    return {m + h, m - h};
}

// common tangent lines of the circles (c1, r1) and (c2, r2) with r1, r2 > 0, each as its touching points
// {on circle 1, on circle 2}, the outer ones first: 4 if the circles are apart, 3 if they touch outside, 2 if they
// cross, 1 if they touch inside, 0 if one is inside the other or they are the same circle; at a point where the
// circles touch, the two points are equal and the tangent is perpendicular to c2 - c1, O(1)
// v is the unit normal of the tangent line, so dot(c2 - c1, v) = r1 - r2 (r2 negated for the inner tangents)
vector<pair<Point, Point>> circle_tangents(Point c1, ld r1, Point c2, ld r2) {
    vector<pair<Point, Point>> res;
    Point d = c2 - c1;
    ld len = abs(d);
    if (len < EPS) return res;
    for (ld s : {r2, -r2}) {
        ld dr = r1 - s;
        if (len < fabsl(dr) - EPS) continue;
        ld h = len < fabsl(dr) + EPS ? 0 : sqrtl(len * len - dr * dr);
        for (int sg : {1, -1}) {
            Point v = (d * dr + Point(-d.y, d.x) * (h * sg)) / (len * len);
            res.push_back({c1 + v * r1, c2 + v * s});
            if (h == 0) break;
        }
    }
    return res;
}

// area of the intersection of the circle (c, r) and a simple polygon p in either orientation, O(n)
// adds up the signed areas of the circle cut with each triangle (c, p[j], p[i]): the part of the edge inside the
// circle makes a triangle with c, the parts outside make circular sectors
ld circle_polygon_area(Point c, ld r, const vector<Point> &p) {
    auto sector = [&](Point u, Point v) { return r * r / 2 * atan2l(cross(u, v), dot(u, v)); };
    auto tri = [&](Point a, Point b) {  // a and b relative to c
        Point d = b - a;
        if (abs(d) < EPS) return (ld)0;
        ld k = dot(d, a) / norm(d), disc = k * k - (norm(a) - r * r) / norm(d);  // |a + d t| = r at t = -k +- sqrt
        if (disc <= 0) return sector(a, b);
        ld s = max<ld>(0, -k - sqrtl(disc)), t = min<ld>(1, -k + sqrtl(disc));
        if (t < 0 || s >= 1) return sector(a, b);
        Point u = a + d * s, v = a + d * t;
        return sector(a, u) + cross(u, v) / 2 + sector(v, b);
    };
    ld area = 0;
    for (int i = 0, n = p.size(), j = n - 1; i < n; j = i++) area += tri(p[j] - c, p[i] - c);
    return fabsl(area);
}

// area of a simple polygon, O(n)
template <class T>
ld polygon_area(const vector<PointT<T>> &p) {
    T a = 0;
    for (int i = 0, n = p.size(), j = n - 1; i < n; j = i++) a += cross(p[j], p[i]);
    return fabsl(a) / 2;
}

// area of a triangle from its side lengths (Heron), O(1)
ld triangle_area(ld a, ld b, ld c) {
    ld s = (a + b + c) / 2;
    return sqrtl(max<ld>(0, s * (s - a) * (s - b) * (s - c)));
}

// area of a cyclic quadrilateral (opposite angles sum to 180 degrees) from its side lengths (Brahmagupta), O(1)
ld cyclic_quad_area(ld a, ld b, ld c, ld d) {
    ld s = (a + b + c + d) / 2;
    return sqrtl(max<ld>(0, (s - a) * (s - b) * (s - c) * (s - d)));
}

// centroid (center of mass) of a simple polygon with nonzero area, O(n)
Point polygon_centroid(const vector<Point> &p) {
    Point ans;
    ld z = 0;
    for (int i = 0, n = p.size(), j = n - 1; i < n; j = i++) {
        ld c = cross(p[j], p[i]);
        ans = ans + (p[j] + p[i]) * c;
        z += c;
    }
    return ans / (3 * z);
}

// convex hull in counter-clockwise order (monotone chain), O(n log n)
// strict by default; with keep_collinear, also keeps input points in the middle of hull edges
// (if all points are collinear, returns them sorted)
template <class T>
vector<PointT<T>> convex_hull(vector<PointT<T>> p, bool keep_collinear = false) {
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    int n = p.size(), k = 0;
    if (n <= 2) return p;
    ld lim = keep_collinear ? -EPS : EPS;
    vector<PointT<T>> h(2 * n);
    for (int i = 0; i < n; h[k++] = p[i++])
        while (k >= 2 && cross(h[k - 2], h[k - 1], p[i]) < lim) k--;
    for (int i = n - 2, t = k + 1; i >= 0; h[k++] = p[i--])
        while (k >= t && cross(h[k - 2], h[k - 1], p[i]) < lim) k--;
    if (k == 2 * n - 1) return p;  // nothing popped: all points are collinear
    h.resize(k - 1);
    return h;
}

// 1 if q is strictly inside the simple polygon p (either orientation), 0 if it is on the boundary, -1 if outside;
// a ray to the right of q crosses the boundary an odd number of times iff q is inside, O(n)
template <class T>
int in_polygon(PointT<T> q, const vector<PointT<T>> &p) {
    bool in = false;
    for (int i = 0, n = p.size(), j = n - 1; i < n; j = i++) {
        T c = cross(p[j], p[i], q);
        if constexpr (is_integral_v<T>) {
            if (c == 0 && dot(p[j] - q, p[i] - q) <= 0) return 0;
        } else if (dist(proj_seg(q, p[j], p[i]), q) < EPS) return 0;
        if ((p[i].y > q.y) != (p[j].y > q.y) && (c > 0) == (p[i].y > p[j].y)) in = !in;
    }
    return in ? 1 : -1;
}

// part of polygon p to the left of the directed line a -> b, O(n)
vector<Point> cut_polygon(const vector<Point> &p, Point a, Point b) {
    vector<Point> res;
    for (int i = 0, n = p.size(), j = n - 1; i < n; j = i++) {
        ld c1 = cross(a, b, p[j]), c2 = cross(a, b, p[i]);
        if (c1 > -EPS) res.push_back(p[j]);
        if ((c1 > EPS && c2 < -EPS) || (c1 < -EPS && c2 > EPS)) res.push_back(*line_inter(p[j], p[i], a, b));
    }
    return res;
}

// point with barycentric weights a, b, c in triangle ABC, O(1)
Point bary(Point A, Point B, Point C, ld a, ld b, ld c) { return (A * a + B * b + C * c) / (a + b + c); }

// point with trilinear coordinates a : b : c in triangle ABC, O(1)
Point trilinear(Point A, Point B, Point C, ld a, ld b, ld c) {
    return bary(A, B, C, dist(B, C) * a, dist(C, A) * b, dist(A, B) * c);
}

// centroid of a triangle, O(1)
Point centroid(Point A, Point B, Point C) { return bary(A, B, C, 1, 1, 1); }

// circumcenter of a non-degenerate triangle, O(1)
Point circumcenter(Point A, Point B, Point C) {
    ld a = norm(B - C), b = norm(C - A), c = norm(A - B);
    return bary(A, B, C, a * (b + c - a), b * (c + a - b), c * (a + b - c));
}

// orthocenter of a non-degenerate triangle, O(1)
Point orthocenter(Point A, Point B, Point C) { return A + B + C - circumcenter(A, B, C) * 2; }

// incenter of a triangle, O(1)
Point incenter(Point A, Point B, Point C) { return bary(A, B, C, dist(B, C), dist(C, A), dist(A, B)); }

// inradius of a triangle from its side lengths, O(1)
ld inradius(ld a, ld b, ld c) { return triangle_area(a, b, c) / ((a + b + c) / 2); }

// excenter opposite A; cycle the arguments for the other two, O(1)
Point excenter(Point A, Point B, Point C) {
    return bary(A, B, C, -dist(B, C), dist(C, A), dist(A, B));
}

// first Brocard point of a triangle (CCW); swap B and C for the other one, O(1)
Point brocard(Point A, Point B, Point C) {
    ld a = dist(B, C), b = dist(C, A), c = dist(A, B);
    return bary(A, B, C, c / b * a, a / c * b, b / a * c);
}

// symmedian point of a triangle, O(1)
Point symmedian(Point A, Point B, Point C) { return bary(A, B, C, norm(B - C), norm(C - A), norm(A - B)); }

// intersection of two convex polygons as a convex polygon, O(nm + (n + m) log(n + m))
vector<Point> convex_polygon_inter(const vector<Point> &a, const vector<Point> &b) {
    vector<Point> pts;
    for (Point p : a) if (in_polygon(p, b) >= 0) pts.push_back(p);
    for (Point p : b) if (in_polygon(p, a) >= 0) pts.push_back(p);
    for (int i = 0, n = a.size(), I = n - 1; i < n; I = i++) {
        for (int j = 0, m = b.size(), J = m - 1; j < m; J = j++) {
            auto p = line_inter(a[i], a[I], b[j], b[J], true);
            if (p) pts.push_back(*p);
        }
    }
    return convex_hull(pts);
}

// number of lattice points on the boundary of a polygon with integer vertices, O(n log C)
ll lattice_boundary(const vector<PointI> &p) {
    ll ans = 0;
    for (int i = 0, n = p.size(), j = n - 1; i < n; j = i++) ans += gcd(llabs(p[i].x - p[j].x), llabs(p[i].y - p[j].y));
    return ans;
}

// number of lattice points strictly inside a polygon with integer vertices (Pick's theorem), O(n log C)
ll lattice_interior(const vector<PointI> &p) {
    ll area2 = 0;
    for (int i = 0, n = p.size(), j = n - 1; i < n; j = i++) area2 += cross(p[j], p[i]);
    return (llabs(area2) - lattice_boundary(p) + 2) / 2;
}

// smallest circle containing all points, returned as {center, radius}, O(n) expected
pair<Point, ld> min_enclosing_circle(vector<Point> p) {
    shuffle(p.begin(), p.end(), mt19937(chrono::steady_clock::now().time_since_epoch().count()));
    Point c;
    ld r = 0;
    int n = p.size();
    for (int i = 0; i < n; i++) {
        if (dist(c, p[i]) <= r + EPS) continue;
        c = p[i];
        r = 0;
        for (int j = 0; j < i; j++) {
            if (dist(c, p[j]) <= r + EPS) continue;
            c = (p[i] + p[j]) / 2;
            r = dist(c, p[i]);
            for (int k = 0; k < j; k++) {
                if (dist(c, p[k]) <= r + EPS) continue;
                c = circumcenter(p[i], p[j], p[k]);
                r = dist(c, p[i]);
            }
        }
    }
    return {c, r};
}

// indices {i, j}, i != j, of two of the points at the largest distance (diameter, rotating calipers over the convex
// hull), n >= 2, O(n log n); compares squared distances, so exact for integer coordinates up to ~1e9
template <class T>
pair<int, int> furthest_pair(const vector<PointT<T>> &pts) {
    vector<PointT<T>> h = convex_hull(pts);
    int k = h.size();
    pair<PointT<T>, PointT<T>> res = {h[0], h.back()};  // all points collinear: the hull is sorted
    if (k >= 3 && fabsl(cross(h[0], h[1], h[2])) >= EPS) {
        res = {h[0], h[1]};
        for (int i = 0, j = 1; i < k; i++) {
            int ni = (i + 1) % k;
            while (cross(h[i], h[ni], h[(j + 1) % k]) > cross(h[i], h[ni], h[j])) j = (j + 1) % k;
            for (PointT<T> q : {h[i], h[ni]}) if (norm(q - h[j]) > norm(res.first - res.second)) res = {q, h[j]};
        }
    }
    int a = find(pts.begin(), pts.end(), res.first) - pts.begin(), b = 0;  // back to indices
    while (b == a || !(pts[b] == res.second)) b++;
    return {a, b};
}

// smallest distance between two parallel lines containing all points between them (rotating calipers), O(n log n)
ld polygon_width(const vector<Point> &pts) {
    vector<Point> h = convex_hull(pts);
    int k = h.size();
    if (k <= 2) return 0;
    ld d = HUGE_VALL;
    for (int i = 0, j = 1; i < k; i++) {
        int ni = (i + 1) % k;
        while (cross(h[i], h[ni], h[(j + 1) % k]) > cross(h[i], h[ni], h[j])) j = (j + 1) % k;
        d = min(d, dist_pt_line(h[j], h[i], h[ni]));
    }
    return d;
}

// indices {i, j}, i != j, of two of the points at the smallest distance (line sweep), n >= 2, O(n log n)
// compares squared distances, so exact for integer coordinates up to ~1e9
template <class T>
pair<int, int> closest_pair(const vector<PointT<T>> &p) {
    int n = p.size();
    vector<int> id(n);
    iota(id.begin(), id.end(), 0);
    sort(id.begin(), id.end(), [&](int a, int b) { return p[a].y < p[b].y; });
    set<pair<PointT<T>, int>> box;  // the points within the current distance below p[id[i]], by x
    pair<int, int> res = {id[0], id[1]};
    T best = numeric_limits<T>::max();  // squared
    for (int l = 0, i = 0; i < n && best > 0; i++) {
        PointT<T> q = p[id[i]];
        T d = sqrtl(best) + is_integral_v<T>;  // rounded up on integers
        for (; q.y - p[id[l]].y > d; l++) box.erase({p[id[l]], id[l]});
        for (auto it = box.lower_bound({PointT<T>(q.x - d, numeric_limits<T>::lowest()), -1});
             it != box.end() && it->first.x <= q.x + d; it++)
            if (norm(q - it->first) < best) best = norm(q - it->first), res = {it->second, id[i]};
        box.insert({q, id[i]});
    }
    return res;
}

// indices {i, j} of two segments that intersect (touching counts), or {-1, -1} if no two do (Shamos-Hoey sweep),
// O(n log n); exact for integer coordinates up to ~1e9
// a vertical line sweeps left to right keeping the segments it crosses sorted by y; until the leftmost
// intersection, that order is consistent and the segments in it first become neighbours, so only neighbours are
// tested: on insert, the new segment with the ones above and below it, and on removal, the two that meet
pair<int, int> any_seg_inter(vector<pair<Point, Point>> s) {
    int n = s.size();
    for (auto &[p, q] : s) if (q < p) swap(p, q);
    auto y_at = [&](int i, ld x) {
        auto [p, q] = s[i];
        return q.x - p.x < EPS ? p.y : p.y + (q.y - p.y) * (x - p.x) / (q.x - p.x);  // vertical: its lowest point
    };
    auto below = [&](int i, int j) {
        ld x = max(s[i].first.x, s[j].first.x);
        return y_at(i, x) < y_at(j, x) - EPS;
    };
    auto hit = [&](int i, int j) { return seg_intersect(s[i].first, s[i].second, s[j].first, s[j].second); };
    vector<tuple<ld, int, int>> ev;  // {x, 0 = insert / 1 = remove, segment}: inserts first at equal x
    for (int i = 0; i < n; i++) ev.push_back({s[i].first.x, 0, i}), ev.push_back({s[i].second.x, 1, i});
    sort(ev.begin(), ev.end());
    set<int, decltype(below)> act(below);
    vector<decltype(act)::iterator> where(n);
    for (auto [x, type, i] : ev) {
        if (type == 0) {
            auto nx = act.lower_bound(i);
            if (nx != act.end() && hit(*nx, i)) return {*nx, i};
            if (nx != act.begin() && hit(*prev(nx), i)) return {*prev(nx), i};
            where[i] = act.insert(nx, i);
        } else {
            auto it = where[i], nx = next(it);
            if (it != act.begin() && nx != act.end() && hit(*prev(it), *nx)) return {*prev(it), *nx};
            act.erase(it);
        }
    }
    return {-1, -1};
}

// 2D tree for nearest neighbor queries; it keeps its own reordered copy of the points with their indices
//   KDTree(p)          build from p, O(n log n)
//   knn(q, k, r)       indices (into p) of the k nearest points to q within radius r (r < 0 means any), nearest
//                      first; O(k log k log n) typical
// memory: 48 bytes per point (a Point and its index), plus k entries during a query
struct KDTree {
    vector<pair<Point, int>> p;  // {point, index in the input}
    priority_queue<pair<ld, int>> pq;
    int k = 1;
    ld qx = 0, qy = 0, prune = 0;

    KDTree(const vector<Point> &pts) {
        for (int i = 0; i < (int)pts.size(); i++) p.push_back({pts[i], i});
        build(0, p.size(), false);
    }

    void build(int l, int r, bool by_x) {
        if (l >= r) return;
        int m = (l + r) / 2;
        nth_element(p.begin() + l, p.begin() + m, p.begin() + r, [&](const auto &a, const auto &b) {
            return by_x ? a.first.x < b.first.x : a.first.y < b.first.y;
        });
        build(l, m, !by_x);
        build(m + 1, r, !by_x);
    }

    void dfs(int l, int r, bool by_x) {
        if (l >= r) return;
        int m = (l + r) / 2;
        ld dx = qx - p[m].first.x, dy = qy - p[m].first.y, delta = by_x ? dx : dy, d = dx * dx + dy * dy;
        if (d <= prune && ((int)pq.size() < k || d < pq.top().first)) {
            pq.push({d, m});
            if ((int)pq.size() > k) pq.pop();
        }
        int nl = l, nr = m, fl = m + 1, fr = r;
        if (delta > 0) swap(nl, fl), swap(nr, fr);
        dfs(nl, nr, !by_x);
        d = delta * delta;
        if (d <= prune && ((int)pq.size() < k || d < pq.top().first)) dfs(fl, fr, !by_x);
    }

    vector<int> knn(Point q, int k_ = 1, ld r = -1) {
        qx = q.x;
        qy = q.y;
        k = k_;
        prune = r < 0 ? HUGE_VALL : r * r;
        dfs(0, p.size(), false);
        vector<int> v;
        while (!pq.empty()) {
            v.push_back(p[pq.top().second].second);
            pq.pop();
        }
        reverse(v.begin(), v.end());
        return v;
    }
};

// 3D point / vector over T: Point3 (long double), and Point3I (ll) for convex_hull_3d; dot, cross and abs are free
// functions like the 2D ones, O(1) each
// memory: 3 T: 48 bytes for Point3, 24 for Point3I
template <class T>
struct Point3T {
    T x, y, z;
    Point3T(T x = 0, T y = 0, T z = 0): x(x), y(y), z(z) {}
    Point3T operator+(const Point3T &o) const { return {x + o.x, y + o.y, z + o.z}; }
    Point3T operator-(const Point3T &o) const { return {x - o.x, y - o.y, z - o.z}; }
    Point3T operator*(T k) const { return {x * k, y * k, z * k}; }
};
using Point3 = Point3T<ld>;
using Point3I = Point3T<ll>;

template <class T>
T dot(Point3T<T> a, Point3T<T> b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

template <class T>
Point3T<T> cross(Point3T<T> a, Point3T<T> b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

template <class T>
ld abs(Point3T<T> a) { return sqrtl(dot(a, a)); }

// projection of p onto the line ab, O(1)
Point3 proj_line(Point3 p, Point3 a, Point3 b) {
    Point3 d = b - a;
    return a + d * (dot(p - a, d) / dot(d, d));
}

// projection of p onto the plane ax + by + cz + d = 0, O(1)
Point3 proj_plane(Point3 p, ld a, ld b, ld c, ld d) {
    Point3 n(a, b, c);
    return p - n * ((dot(n, p) + d) / dot(n, n));
}

// distance from p to the plane ax + by + cz + d = 0, O(1)
ld dist_pt_plane(Point3 p, ld a, ld b, ld c, ld d) {
    return fabsl(a * p.x + b * p.y + c * p.z + d) / sqrtl(a * a + b * b + c * c);
}

// distance between the 3D lines AB and CD, O(1)
ld dist_line_3d(Point3 A, Point3 B, Point3 C, Point3 D) {
    Point3 u = B - A, v = D - C, w = A - C, n = cross(u, v);
    if (abs(n) < EPS) return abs(cross(w, v)) / abs(v);  // parallel
    return fabsl(dot(w, n)) / abs(n);
}

// great-circle distance between two points given as latitude and longitude in degrees, O(1)
ld great_circle_dist(ld lat1, ld lon1, ld lat2, ld lon2, ld r) {
    ld k = PI / 180;
    lat1 *= k; lon1 *= k; lat2 *= k; lon2 *= k;
    ld c = sinl(lat1) * sinl(lat2) + cosl(lat1) * cosl(lat2) * cosl(lon1 - lon2);
    return r * acosl(max<ld>(-1, min<ld>(1, c)));
}

// great-circle angle in radians between two 3D vectors, O(1)
ld great_circle_angle(Point3 a, Point3 b) { return atan2l(abs(cross(a, b)), dot(a, b)); }

// 3D convex hull with integer coordinates, O(n^2)
// requires points[0..2] to be non-collinear and no four points to be coplanar;
// returns triangular faces (outward normal q)
struct Face { array<int, 3> p; Point3I q; };  // memory: 40 bytes

vector<Face> convex_hull_3d(const vector<Point3I> &pts) {
    int n = pts.size();
    vector<Face> faces;
    vector<vector<char>> dead(n, vector<char>(n, true));
    auto add_face = [&](int a, int b, int c) {
        faces.push_back({{a, b, c}, cross(pts[b] - pts[a], pts[c] - pts[a])});
        dead[a][b] = dead[b][c] = dead[c][a] = false;
    };
    add_face(0, 1, 2);
    add_face(0, 2, 1);
    for (int i = 3; i < n; i++) {
        vector<Face> keep;
        for (Face &f : faces) {
            if (dot(pts[i] - pts[f.p[0]], f.q) > 0) {
                for (int j = 0; j < 3; j++) dead[f.p[j]][f.p[(j + 1) % 3]] = true;
            } else {
                keep.push_back(f);
            }
        }
        faces.clear();
        for (Face &f : keep) {
            for (int j = 0; j < 3; j++) {
                int a = f.p[j], b = f.p[(j + 1) % 3];
                if (dead[b][a]) add_face(b, a, i);
            }
        }
        faces.insert(faces.end(), keep.begin(), keep.end());
    }
    return faces;
}

// true if q is inside or on the convex polygon h (strict hull in CCW order, at least 3 vertices), O(log n)
bool in_convex(Point q, const vector<Point> &h) {
    int n = h.size();
    if (cross(h[0], h[1], q) < -EPS || cross(h[0], h[n - 1], q) > EPS) return false;
    int l = 1, r = n - 1;
    while (r - l > 1) {
        int m = (l + r) / 2;
        if (cross(h[0], h[m], q) >= 0) l = m;
        else r = m;
    }
    return cross(h[l], h[l + 1], q) >= -EPS;
}

// index of the best of n vertices in cyclic order, when better(i, j) (is vertex i strictly better than j?) rises to one
// peak and falls to one valley around the cycle, as for a linear function over a convex polygon, O(log n)
template <class F>
int convex_search(int n, F better) {
    if (n == 1) return 0;
    int l = 0, r = n;
    bool up = better(1, 0);
    while (r - l > 1) {
        int m = (l + r) / 2;
        if (better(0, m) ? up : better(m, (m + 1) % n)) r = m;
        else l = m;
    }
    return better(l, r % n) ? l : r % n;
}

// index of a vertex with the largest dot(h[i], d), h a strict convex hull in CCW order; uses convex_search, O(log n)
template <class T>
int extreme_vertex(const vector<PointT<T>> &h, PointT<T> d) {
    return convex_search(h.size(), [&](int i, int j) { return dot(h[i] - h[j], d) > 0; });
}

// indices {i, j} where the tangents from q touch h, a strict convex hull in CCW order with at least 3 vertices and q
// strictly outside: all of h is on or to the left of q -> h[i], and on or to the right of q -> h[j]; if a tangent runs
// along an edge, either end of it; uses convex_search, O(log n)
template <class T>
pair<int, int> convex_tangents(const vector<PointT<T>> &h, PointT<T> q) {
    int n = h.size();
    return {convex_search(n, [&](int i, int j) { return cross(q, h[i], h[j]) > 0; }),
            convex_search(n, [&](int i, int j) { return cross(q, h[i], h[j]) < 0; })};
}

// the two edges of h (a strict convex hull in CCW order, at least 3 vertices) that the line a -> b meets, as {i, j}: it
// leaves h through edge i, which goes from its left side to its right side, and enters through edge j, which goes from
// right to left (edge i joins h[i] and h[i + 1]); {-1, -1} if the line misses h. Ends of an edge can be on the line, so
// touching h counts; line_inter gives the points, or nullopt for an edge along the line; uses extreme_vertex, O(log n)
template <class T>
pair<int, int> convex_line_inter(const vector<PointT<T>> &h, PointT<T> a, PointT<T> b) {
    int n = h.size();
    PointT<T> left(a.y - b.y, b.x - a.x);
    int p = extreme_vertex(h, left), q = extreme_vertex(h, left * -1);
    if (cross(a, b, h[p]) < 0 || cross(a, b, h[q]) > 0) return {-1, -1};
    auto edge = [&](int from, int to, int s) {  // the edge where s * cross first drops to <= 0 on the way
        int lo = 0, hi = (to - from + n) % n;
        while (hi - lo > 1) {
            int m = (lo + hi) / 2;
            (s * cross(a, b, h[(from + m) % n]) <= 0 ? hi : lo) = m;
        }
        return (from + lo) % n;
    };
    return {edge(p, q, 1), edge(q, p, -1)};
}

// smallest-area rectangle (at any angle) containing all points, as {area, corners in CCW order}, O(n log n)
// one side lies along an edge of the convex hull; for each edge, rotating calipers keep the furthest vertices along it
// (r), away from it (t) and against it (l)
pair<ld, array<Point, 4>> min_area_rect(const vector<Point> &pts) {
    vector<Point> h = convex_hull(pts);
    int k = h.size();
    if (k <= 2) return {0, {h[0], h[k - 1], h[k - 1], h[0]}};
    pair<ld, array<Point, 4>> res = {HUGE_VALL, {}};
    auto at = [&](int i) { return h[i % k]; };
    for (int i = 0, r = 1, t = 1, l = 1; i < k; i++) {
        Point p = h[i], u = (at(i + 1) - p) / dist(p, at(i + 1)), v(-u.y, u.x);
        for (r = max(r, i + 1); dot(u, at(r + 1) - at(r)) > 0;) r++;
        for (t = max(t, r); dot(v, at(t + 1) - at(t)) > 0;) t++;
        for (l = max(l, t); dot(u, at(l + 1) - at(l)) < 0;) l++;
        ld lo = min<ld>(0, dot(u, at(l) - p)), hi = dot(u, at(r) - p), up = dot(v, at(t) - p);
        if ((hi - lo) * up < res.first)
            res = {(hi - lo) * up, {p + u * lo, p + u * hi, p + u * hi + v * up, p + u * lo + v * up}};
    }
    return res;
}

// sorts p by polar angle around o, counter-clockwise from direction s: angles in [0, 2 pi), or (0, 2 pi] if s_last
// (points in direction s go last); points equal to o count as direction (1, 0), like atan2(0, 0) = 0;
// ties nearest first
// default: from angle 0 up to 2 pi, points equal to o first; atan2 order (-pi, pi]: sort_by_angle(p, o, {-1, 0}, true)
// exact for integer coordinates up to ~1e9, O(n log n)
void sort_by_angle(vector<Point> &p, Point o = Point(), Point s = Point(1, 0), bool s_last = false) {
    auto dir = [&](const Point &a) { return a == o ? Point(1, 0) : a - o; };
    auto half = [&](const Point &u) {  // 0: angle from s in [0, pi) ((0, pi] if s_last), 1: the rest
        ld c = cross(s, u), d = dot(s, u);
        return c > 0 || (c == 0 && (s_last ? d < 0 : d > 0)) ? 0 : 1;
    };
    sort(p.begin(), p.end(), [&](const Point &a, const Point &b) {
        Point u = dir(a), v = dir(b);
        if (half(u) != half(v)) return half(u) < half(v);
        ld c = cross(u, v);
        return c != 0 ? c > 0 : norm(a - o) < norm(b - o);
    });
}

// Minkowski sum of two convex polygons given as strict hulls in CCW order, as a CCW polygon, O(n + m)
vector<Point> minkowski_sum(vector<Point> a, vector<Point> b) {
    auto to_lowest = [](vector<Point> &p) {
        int s = 0;
        for (int i = 1; i < (int)p.size(); i++) {
            if (p[i].y < p[s].y || (p[i].y == p[s].y && p[i].x < p[s].x)) s = i;
        }
        rotate(p.begin(), p.begin() + s, p.end());
    };
    to_lowest(a);
    to_lowest(b);
    int n = a.size(), m = b.size();
    a.push_back(a[0]);
    a.push_back(a[1 % n]);
    b.push_back(b[0]);
    b.push_back(b[1 % m]);
    vector<Point> res;
    for (int i = 0, j = 0; i < n || j < m; ) {
        res.push_back(a[i] + b[j]);
        ld c = cross(a[i + 1] - a[i], b[j + 1] - b[j]);
        if (c >= 0 && i < n) i++;
        if (c <= 0 && j < m) j++;
    }
    return res;
}

// intersection of half-planes as a CCW polygon, each {a, b} keeping the points to the left of a -> b, O(n log n)
// clipped to the square |x|, |y| <= box; returns an empty list if the intersection is empty or has zero area
vector<Point> half_plane_intersection(vector<pair<Point, Point>> lines, ld box = 1e9) {
    lines.push_back({Point(-box, -box), Point(box, -box)});
    lines.push_back({Point(box, -box), Point(box, box)});
    lines.push_back({Point(box, box), Point(-box, box)});
    lines.push_back({Point(-box, box), Point(-box, -box)});
    struct Half { Point p, d; ld ang; };  // d is a unit direction, so outside tests measure real distance
    vector<Half> hs;
    for (auto &[a, b] : lines) {
        Point d = (b - a) / dist(a, b);
        hs.push_back({a, d, atan2l(d.y, d.x)});
    }
    sort(hs.begin(), hs.end(), [](const Half &x, const Half &y) { return x.ang < y.ang; });
    auto out = [](const Half &h, Point q) { return cross(h.d, q - h.p) < -EPS; };
    auto inter = [](const Half &s, const Half &t) { return s.p + s.d * (cross(t.p - s.p, t.d) / cross(s.d, t.d)); };
    deque<Half> dq;
    for (const Half &h : hs) {
        while (dq.size() >= 2 && out(h, inter(dq[dq.size() - 1], dq[dq.size() - 2]))) dq.pop_back();
        while (dq.size() >= 2 && out(h, inter(dq[0], dq[1]))) dq.pop_front();
        if (!dq.empty() && fabsl(cross(h.d, dq.back().d)) < EPS) {
            if (dot(h.d, dq.back().d) < 0) return {};  // opposite directions facing away from each other
            if (out(h, dq.back().p)) dq.back() = h;  // same direction: keep the more restrictive one
            continue;
        }
        dq.push_back(h);
    }
    while (dq.size() > 2 && out(dq[0], inter(dq[dq.size() - 1], dq[dq.size() - 2]))) dq.pop_back();
    while (dq.size() > 2 && out(dq[dq.size() - 1], inter(dq[0], dq[1]))) dq.pop_front();
    if (dq.size() < 3) return {};
    vector<Point> res;
    for (int i = 0; i < (int)dq.size(); i++) {  // lines meeting at one point would otherwise repeat a vertex
        Point q = inter(dq[i], dq[(i + 1) % dq.size()]);
        if (res.empty() || dist(q, res.back()) > EPS) res.push_back(q);
    }
    if (res.size() > 1 && dist(res[0], res.back()) <= EPS) res.pop_back();
    if (res.size() < 3 || polygon_area(res) < EPS) return {};
    return res;
}

// area of the union of simple polygons, each in CCW order; they may overlap freely and need not be convex,
// O(N^2 log N) for N total edges
// for each edge, finds the parts not covered by another polygon; those parts are exactly the boundary of the union
ld polygon_union_area(const vector<vector<Point>> &poly) {
    auto sgn = [](ld v) { return (v > EPS) - (v < -EPS); };
    int k = poly.size();
    ld area = 0;
    for (int i = 0; i < k; i++) {
        for (int v = 0, sv = poly[i].size(); v < sv; v++) {
            Point A = poly[i][v], B = poly[i][(v + 1) % sv];
            if (A == B) continue;
            vector<pair<ld, int>> segs = {{0, 0}, {1, 0}};  // {position along AB, change in cover count}
            for (int j = 0; j < k; j++) {
                if (j == i) continue;
                for (int u = 0, su = poly[j].size(); u < su; u++) {
                    Point C = poly[j][u], D = poly[j][(u + 1) % su];
                    int sc = sgn(cross(A, B, C)), sd = sgn(cross(A, B, D));
                    if (sc != sd) {
                        if (min(sc, sd) < 0) {
                            ld sa = cross(C, D, A), sb = cross(C, D, B);
                            segs.push_back({sa / (sa - sb), sgn(sc - sd)});
                        }
                    } else if (sc == 0 && j < i && dot(B - A, D - C) > 0) {  // shared edges count for only one polygon
                        segs.push_back({dot(C - A, B - A) / norm(B - A), 1});
                        segs.push_back({dot(D - A, B - A) / norm(B - A), -1});
                    }
                }
            }
            sort(segs.begin(), segs.end());
            for (auto &s : segs) s.first = min<ld>(max<ld>(s.first, 0), 1);
            ld visible = 0;
            int cnt = segs[0].second;
            for (int j = 1; j < (int)segs.size(); j++) {
                if (cnt == 0) visible += segs[j].first - segs[j - 1].first;
                cnt += segs[j].second;
            }
            area += cross(A, B) * visible;
        }
    }
    return area / 2;
}

// area of the union of circles {center, radius}; they may overlap freely, and copies of a circle count once,
// O(n^2 log n)
// by Green's theorem the area is the integral of (x dy - y dx) / 2 around the boundary of the union, which is made
// of the arcs of each circle not inside any other circle
ld circle_union_area(const vector<pair<Point, ld>> &cs) {
    int n = cs.size();
    ld area = 0;
    for (int i = 0; i < n; i++) {
        auto [c, r] = cs[i];
        if (r < EPS) continue;
        vector<pair<ld, ld>> cov;  // angle ranges of circle i inside other circles, within [-pi, pi]
        bool inside = false;
        for (int j = 0; j < n && !inside; j++) {
            auto [c2, r2] = cs[j];
            ld d = dist(c, c2);
            if (j == i) continue;
            if (d + r <= r2 + EPS) {  // i inside j, or j is an earlier copy of i
                inside = r < r2 - EPS || j < i;
                continue;
            }
            if (d >= r + r2 - EPS || d + r2 <= r + EPS) continue;  // apart, or j inside i
            ld a = atan2l(c2.y - c.y, c2.x - c.x);
            ld b = acosl(clamp((r * r + d * d - r2 * r2) / (2 * r * d), -1.0L, 1.0L));  // law of cosines
            ld lo = a - b, hi = a + b;
            if (lo < -PI) cov.push_back({lo + 2 * PI, PI}), lo = -PI;
            if (hi > PI) cov.push_back({-PI, hi - 2 * PI}), hi = PI;
            cov.push_back({lo, hi});
        }
        if (inside) continue;
        auto arc = [&](ld a, ld b) {  // twice the integral over the arc from angle a to b
            return r * r * (b - a) + c.x * r * (sinl(b) - sinl(a)) - c.y * r * (cosl(b) - cosl(a));
        };
        sort(cov.begin(), cov.end());
        cov.push_back({PI, PI});
        ld from = -PI;
        for (auto [lo, hi] : cov) {
            if (lo > from) area += arc(from, lo);
            from = max(from, hi);
        }
    }
    return area / 2;
}

// Delaunay triangulation of integer points (Guibas-Stolfi divide and conquer on quad-edges): its edges as index pairs;
// a repeated point is joined to its first copy and collinear points to their neighbours on the line. A Euclidean MST
// only uses these edges (pass them to kruskal with squared lengths); exact for |coordinates| up to ~5e8, O(n log n)
vector<pair<int, int>> delaunay_edges(const vector<PointI> &pts) {
    int n = pts.size();
    vector<int> ord(n), id;
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int a, int b) { return pts[a] < pts[b]; });
    vector<PointI> p;  // distinct points in (x, y) order, and id = their index in pts
    vector<pair<int, int>> res;
    for (int i : ord) {
        if (!p.empty() && pts[i] == p.back()) res.push_back({id.back(), i});
        else p.push_back(pts[i]), id.push_back(i);
    }
    // quad-edge: edge e owns nodes 4e..4e+3 (e, rot, sym, rot of sym); nxt = onext, org = origin of primal nodes
    vector<int> nxt, org;
    vector<char> dead;
    auto rot = [](int e) { return (e & ~3) | ((e + 1) & 3); };
    auto rotinv = [](int e) { return (e & ~3) | ((e + 3) & 3); };
    auto sym = [](int e) { return e ^ 2; };
    auto oprev = [&](int e) { return rot(nxt[rot(e)]); };
    auto lnext = [&](int e) { return rot(nxt[rotinv(e)]); };
    auto dest = [&](int e) { return org[e ^ 2]; };
    auto make_edge = [&](int a, int b) {
        int e = nxt.size();
        nxt.insert(nxt.end(), {e, e + 3, e + 2, e + 1});
        org.insert(org.end(), {a, -1, b, -1});
        dead.push_back(0);
        return e;
    };
    auto splice = [&](int a, int b) {
        int x = rot(nxt[a]), y = rot(nxt[b]);
        swap(nxt[a], nxt[b]);
        swap(nxt[x], nxt[y]);
    };
    auto connect = [&](int a, int b) {  // new edge from dest(a) to org(b), with a, e, b sharing a left face
        int e = make_edge(dest(a), org[b]);
        splice(e, lnext(a));
        splice(sym(e), b);
        return e;
    };
    auto remove = [&](int e) {
        splice(e, oprev(e));
        splice(sym(e), oprev(sym(e)));
        dead[e >> 2] = 1;
    };
    auto ccw = [&](int a, int b, int c) {
        return (i128)(p[b].x - p[a].x) * (p[c].y - p[a].y) - (i128)(p[b].y - p[a].y) * (p[c].x - p[a].x) > 0;
    };
    auto in_circle = [&](int a, int b, int c, int d) {  // d strictly inside the circle through ccw a, b, c
        i128 m[3][3];
        int q[3] = {a, b, c};
        for (int i = 0; i < 3; i++) {
            i128 x = p[q[i]].x - p[d].x, y = p[q[i]].y - p[d].y;
            m[i][0] = x, m[i][1] = y, m[i][2] = x * x + y * y;
        }
        return m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0]) +
               m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]) > 0;
    };
    auto right_of = [&](int x, int e) { return ccw(x, dest(e), org[e]); };
    auto left_of = [&](int x, int e) { return ccw(x, org[e], dest(e)); };
    // triangulates p[l, r), returns {ccw hull edge out of the leftmost point, cw hull edge out of the rightmost}
    auto rec = [&](auto &self, int l, int r) -> pair<int, int> {
        if (r - l == 2) {
            int a = make_edge(l, l + 1);
            return {a, sym(a)};
        }
        if (r - l == 3) {
            int a = make_edge(l, l + 1), b = make_edge(l + 1, l + 2);
            splice(sym(a), b);
            if (ccw(l, l + 1, l + 2)) {
                connect(b, a);
                return {a, sym(b)};
            }
            if (ccw(l, l + 2, l + 1)) {
                int c = connect(b, a);
                return {sym(c), c};
            }
            return {a, sym(b)};  // collinear
        }
        int mid = (l + r) / 2;
        auto [ldo, ldi] = self(self, l, mid);
        auto [rdi, rdo] = self(self, mid, r);
        while (true) {  // lower common tangent of the two halves
            if (left_of(org[rdi], ldi)) ldi = lnext(ldi);
            else if (right_of(org[ldi], rdi)) rdi = nxt[sym(rdi)];
            else break;
        }
        int base = connect(sym(rdi), ldi);
        if (org[ldi] == org[ldo]) ldo = sym(base);
        if (org[rdi] == org[rdo]) rdo = base;
        auto valid = [&](int e) { return right_of(dest(e), base); };
        while (true) {  // zip the halves together upward, deleting edges that fail the empty-circle test
            int lc = nxt[sym(base)], rc = oprev(base);
            if (valid(lc)) {
                while (in_circle(dest(base), org[base], dest(lc), dest(nxt[lc]))) {
                    int t = nxt[lc];
                    remove(lc);
                    lc = t;
                }
            }
            if (valid(rc)) {
                while (in_circle(dest(base), org[base], dest(rc), dest(oprev(rc)))) {
                    int t = oprev(rc);
                    remove(rc);
                    rc = t;
                }
            }
            bool vl = valid(lc), vr = valid(rc);
            if (!vl && !vr) break;
            if (!vl || (vr && in_circle(dest(lc), org[lc], org[rc], dest(rc)))) base = connect(rc, sym(base));
            else base = connect(sym(base), sym(lc));
        }
        return {ldo, rdo};
    };
    if (p.size() >= 2) rec(rec, 0, p.size());
    for (int e = 0; e < (int)dead.size(); e++) if (!dead[e]) res.push_back({id[org[4 * e]], id[org[4 * e + 2]]});
    return res;
}

// number of points of B strictly inside the triangle A[a] A[b] A[c], for many queries; |coordinates| up to 1e9
// in (x, y) order (as if rotated slightly, so no two x are equal), below[i][j] counts the B points strictly between
// A[i] < A[j] and strictly below the segment, on[i][j] those on it; a triangle is its upper chain minus its lower one
//   TriangleCounter(A, B)   precompute, O(|A|^2 |B|)
//   count(a, b, c)          points strictly inside A[a] A[b] A[c] (0 if degenerate), O(1)
// memory: 2 |A|^2 ints (below, on), plus |A| ints and |A| PointI
struct TriangleCounter {
    vector<PointI> A;
    vector<vector<int>> below, on;
    vector<int> same;  // number of B points equal to A[i]

    TriangleCounter(const vector<PointI> &A, const vector<PointI> &B)
        : A(A), below(A.size(), vector<int>(A.size())), on(below), same(A.size()) {
        int n = A.size();
        for (int i = 0; i < n; i++) {
            for (const PointI &q : B) same[i] += q == A[i];
            for (int j = 0; j < n; j++) {
                if (!(A[i] < A[j])) continue;
                for (const PointI &q : B) {
                    if (!(A[i] < q && q < A[j])) continue;
                    ll c = cross(A[i], A[j], q);
                    if (c < 0) below[i][j]++;
                    else if (c == 0) on[i][j]++;
                }
            }
        }
    }

    int count(int a, int b, int c) const {
        if (A[b] < A[a]) swap(a, b);
        if (A[c] < A[b]) swap(b, c);
        if (A[b] < A[a]) swap(a, b);
        ll s = cross(A[a], A[c], A[b]);
        if (s == 0) return 0;
        if (s > 0) return below[a][b] + below[b][c] - below[a][c] - on[a][c];  // b above the segment a c
        return below[a][c] - below[a][b] - below[b][c] - on[a][b] - on[b][c] - same[b];
    }
};

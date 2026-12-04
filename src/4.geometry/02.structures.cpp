// Title: Planar primitives
// Task: Use Point for coordinates and displacement vectors. dot measures alignment, while the sign of cross(a,b,c) tells whether c lies left or right of the directed line a to b. Its magnitude is twice the triangle area. Normalize only nonzero vectors.
// Time: O(1) for vector primitives, logarithmic for integer line normalization

const ld eps = 1e-9L;
struct Point {
    ld x, y;
    Point operator+(Point b) const { return {x + b.x, y + b.y}; }
    Point operator-(Point b) const { return {x - b.x, y - b.y}; }
    Point operator*(ld t) const { return {x * t, y * t}; }
    bool operator==(Point b) const {
        return abs(x - b.x) <= eps && abs(y - b.y) <= eps;
    }
    ld len() const { return hypotl(x, y); }
    Point norm() const { return *this * (1 / len()); }
};
struct Seg {
    Point a, b;
    Point to_vec() const { return b - a; }
};
ld dot(Point a, Point b) { return a.x * b.x + a.y * b.y; }
ld cross(Point a, Point b) { return a.x * b.y - a.y * b.x; }
ld dot(Point a, Point b, Point c) { return dot(b - a, c - a); }
ld cross(Point a, Point b, Point c) { return cross(b - a, c - a); }

// Strict triangle membership (boundary excluded), O(1).
bool inside(Point a, Point b, Point c, Point p) {
    ld u = cross(a, b, p), v = cross(b, c, p), w = cross(c, a, p);
    return min({u, v, w}) > eps || max({u, v, w}) < -eps;
}
// Internal angle bisector direction at b, O(1); adjacent sides nonzero.
Point find_bis(Point a, Point b, Point c) {
    return (a - b).norm() + (c - b).norm();
}
// Build Ax+By+C=0 through distinct integer points, O(log max(|A|,|B|,|C|)).
// The coefficients before normalization must fit ll.
struct Line {
    ll A, B, C;
};
Line make_line(pll p, pll q) {
    ll a = q.second - p.second, b = p.first - q.first;
    ll c = (ll)((__int128)p.second * q.first - (__int128)p.first * q.second);
    ll g = gcd(abs(a), gcd(abs(b), abs(c)));
    if (a < 0 || (!a && b < 0)) g = -g;
    return {a / g, b / g, c / g};
}
// Unique intersection of two nonparallel lines, or empty. O(1).
optional<Point> intersect(Line a, Line b) {
    auto det = [](ll u, ll v, ll x, ll y) {
        return (__int128)u * y - (__int128)v * x;
    };
    ld d = det(a.A, a.B, b.A, b.B);
    if (d == 0) return {};
    return Point{det(a.B, a.C, b.B, b.C) / d, det(a.C, a.A, b.C, b.A) / d};
}

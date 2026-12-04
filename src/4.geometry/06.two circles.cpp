// Title: Two circles
// Task: Given two centers and radii, find the points on both circumferences or the lines touching both. An empty vector means no solution, and nullopt means infinitely many. A tangent line is stored as a unit normal n and a constant c such that dot(n,p) = c.
// Time: O(1)

// Uses Planar primitives and Line and circle. Radii are nonnegative.
optional<vector<Point>> circle_hits(Point a, ld r, Point b, ld R) {
    Point v = b - a;
    ld d = v.len();
    if (d == 0) {
        if (r != R) return vector<Point>{};
        if (r == 0) return vector<Point>{a};
        return nullopt;
    }
    // Origin at a. Subtract the circle equations to get dot(v/d,p) = h.
    Point u = v * (1 / d);
    ld h = (d + (r - R) * (r + R) / d) / 2;
    auto hits = line_circle({0,0}, r, u.x, u.y, -h);
    fx(hits) x = x + a;
    return hits;
}
struct Tangent { Point n; ld c; };
// Common tangent lines for positive radii, including internal tangents.
optional<vector<Tangent>> tangents(Point a, ld r, Point b, ld R) {
    vector<Tangent> res;
    Point v = b - a;
    ld d = v.len();
    if (d == 0) {
        if (r == R) return nullopt;
        return res;
    }
    Point u = v * (1 / d), perp{-u.y, u.x};
    for (ld s : {R, -R}) {
        ld k = r - s, gap = d - abs(k);
        ld tol = 32 * numeric_limits<ld>::epsilon() * max(d, abs(k));
        if (gap < -tol) continue;
        ld x = clamp(k / d, -1.L, 1.L);
        ld y = gap <= tol ? 0 : sqrtl((1 - x) * (1 + x));
        if (y == 0) x = copysignl(1.L, x);
        for (int sign : {1, -1}) {
            Point n = u * x + perp * (sign * y);
            res.pb({n, dot(n, a) + r});
            if (y == 0) break;
        }
    }
    return res;
}

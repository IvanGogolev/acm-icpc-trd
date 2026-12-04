// Title: Line and circle
// Task: Given a circle and the infinite line Ax+By+C=0, return their common points. Project the center onto the line. If the distance exceeds the radius there is no crossing, equality gives one tangent point, and a shorter distance gives two.
// Time: O(1)

// Uses Point and dot from Planar primitives. Require r >= 0 and (A,B) != 0.
vector<Point> line_circle(Point o, ld r, ld A, ld B, ld C) {
    ld len = hypotl(A, B);
    Point n{A / len, B / len};
    ld d = fmal(A, o.x, fmal(B, o.y, C)) / len; // Signed distance from o to the line.
    Point foot = o - n * d;
    ld gap = r - abs(d);
    ld tol = 32 * numeric_limits<ld>::epsilon() * max(r, abs(d));
    if (gap < -tol) return {};
    if (gap <= tol) return {foot};
    Point v = Point{-n.y, n.x} * sqrtl(gap * (r + abs(d)));
    return {foot - v, foot + v};
}

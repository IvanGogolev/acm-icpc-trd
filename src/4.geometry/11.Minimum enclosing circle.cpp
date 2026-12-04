// Title: Minimum enclosing circle
// Task: Given a nonempty set of planar points, choose a center that minimizes the largest distance to any input point. Return this center and that distance as the radius. The optimum is fixed by at most three boundary points. Uses Planar primitives.
// Time: Expected O(n) after shuffling, O(n^3) worst case

struct Circle { Point c; ld r; };
Circle diameter(Point a, Point b) {
    Point c = (a + b) * 0.5L;
    return {c, (a - c).len()};
}
Circle through(Point a, Point b, Point c) {
    Point u = b - a, v = c - a;
    ld d = 2 * cross(u, v);
    if (d == 0) {
        Circle res = diameter(a, b);
        for (Circle t : {diameter(a,c), diameter(b,c)}) {
            if (t.r > res.r) res = t;
        }
        return res;
    }
    ld su = dot(u,u), sv = dot(v,v);
    Point offset{(su*v.y - sv*u.y)/d, (sv*u.x - su*v.x)/d};
    return {a + offset, offset.len()};
}
Circle enclosing_circle(vector<Point> p) {
    shuffle(All(p), rnd);
    Circle c{p[0], 0};
    auto outside = [&](Point v) { return (v - c.c).len() > c.r + eps; };
    fi(1, sz(p) - 1) {
        if (outside(p[i])) {
            c = {p[i], 0};
            fj(0, i - 1) {
                if (outside(p[j])) {
                    c = diameter(p[i], p[j]);
                    fo(0, j - 1) {
                        if (outside(p[o])) c = through(p[i], p[j], p[o]);
                    }
                }
            }
        }
    }
    return c;
}

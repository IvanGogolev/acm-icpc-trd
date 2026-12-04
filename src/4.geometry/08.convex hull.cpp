// Title: Convex hull
// Task: Find the smallest convex polygon enclosing all input points, as if a rubber band were stretched around them. The function replaces the point array with the boundary in clockwise order. Set include_collinear to keep distinct points lying along straight hull edges.
// Time: O(n log n)

struct pt {
    double x, y;
};

int orientation(pt a, pt b, pt c) {
    double v = a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y);
    if (v < 0) return -1; // clockwise
    if (v > 0) return +1; // counter-clockwise
    return 0;
}

bool cw(pt a, pt b, pt c, bool include_collinear) {
    int o = orientation(a, b, c);
    return o < 0 || (include_collinear && o == 0);
}
bool ccw(pt a, pt b, pt c, bool include_collinear) {
    int o = orientation(a, b, c);
    return o > 0 || (include_collinear && o == 0);
}

void convex_hull(vector<pt> &a, bool include_collinear = false) {
    if (sz(a) <= 1) return;

    sort(All(a), [](pt a, pt b) { return mp(a.x, a.y) < mp(b.x, b.y); });
    a.erase(
        unique(All(a), [](pt p, pt q) { return p.x == q.x && p.y == q.y; }),
        a.end());
    if (sz(a) <= 1) return;
    pt p1 = a[0], p2 = a.back();
    vector<pt> up, down;
    up.pb(p1);
    down.pb(p1);
    fi(1, sz(a) - 1) {
        if (i == sz(a) - 1 || cw(p1, a[i], p2, include_collinear)) {
            while (up.size() >= 2 &&
                   !cw(up[up.size() - 2], up[up.size() - 1], a[i],
                       include_collinear)) {
                up.pop_back();
            }
            up.pb(a[i]);
        }
        if (i == sz(a) - 1 || ccw(p1, a[i], p2, include_collinear)) {
            while (down.size() >= 2 &&
                   !ccw(down[down.size() - 2], down[down.size() - 1], a[i],
                        include_collinear)) {
                down.pop_back();
            }
            down.pb(a[i]);
        }
    }

    if (include_collinear && up.size() == a.size()) {
        reverse(All(a));
        return;
    }
    a.clear();
    fi(0, sz(up) - 1) a.pb(up[i]);
    fdi(sz(down) - 2, 1) a.pb(down[i]);
}

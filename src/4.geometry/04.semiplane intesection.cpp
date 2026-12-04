// Title: Half-plane intersection
// Task: Each directed line from a to b allows points on its left or on the line. Find the region satisfying every such constraint inside the square [-bound,bound]^2. Return its vertices counterclockwise, or empty if it has no area. Use distinct endpoints and choose a box enclosing the region of interest.
// Time: O(n log n)

// Requires Point, Seg and cross. Each boundary keeps its left side.
vector<Point> halfplanes(vector<Seg> lines, ld bound) {
    Point a{-bound, -bound}, b{bound, -bound};
    Point c{bound, bound}, d{-bound, bound};
    for (Seg h : {Seg{a,b}, Seg{b,c}, Seg{c,d}, Seg{d,a}}) lines.pb(h);
    // Normalize so the parallel and outside tests use consistent units.
    fx(lines) x.b = x.a + x.to_vec().norm();
    auto angle = [](Seg h) {
        Point v = h.to_vec();
        return atan2l(v.y == 0 ? 0.L : v.y, v.x);
    };
    sort(All(lines), [&](Seg p, Seg q) { return angle(p) < angle(q); });
    auto outside = [](Seg h, Point p) {
        return cross(h.to_vec(), p - h.a) < -eps;
    };
    auto meet = [](Seg p, Seg q) {
        Point u = p.to_vec(), v = q.to_vec();
        return p.a + u * (cross(q.a - p.a, v) / cross(u, v));
    };
    deque<Seg> q;
    for (Seg h : lines) {
        while (sz(q) >= 2 && outside(h, meet(q[sz(q)-2], q.back()))) {
            q.pop_back();
        }
        while (sz(q) >= 2 && outside(h, meet(q[0], q[1]))) q.pop_front();
        if (!q.empty() && abs(cross(q.back().to_vec(), h.to_vec())) < eps) {
            if (dot(q.back().to_vec(), h.to_vec()) < 0) return {};
            if (outside(h, q.back().a)) q.back() = h;
            continue;
        }
        q.pb(h);
    }
    while (sz(q) >= 3 && outside(q[0], meet(q[sz(q)-2], q.back()))) {
        q.pop_back();
    }
    while (sz(q) >= 3 && outside(q.back(), meet(q[0], q[1]))) q.pop_front();
    vector<Point> res;
    if (sz(q) < 3) return res;
    fi(0, sz(q) - 1) res.pb(meet(q[i], q[(i + 1) % sz(q)]));
    ld twice = 0;
    fi(1, sz(res) - 2) twice += cross(res[0], res[i], res[i + 1]);
    if (abs(twice) <= eps) return {};
    return res;
}

// Polygon chord test: do all right sides of chords i -> i+t+1 share
// positive area inside the box? O(n log n) for 0 <= t < n-1.
bool chord_region(const vector<Point> &p, int t, ld bound) {
    if (!t) return true;
    vector<Seg> h;
    fi(0, sz(p) - 1) h.pb({p[(i + t + 1) % sz(p)], p[i]});
    return !halfplanes(h, bound).empty();
}

// Title: Minkowski sum
// Task: Given two convex polygons P and Q, form all points p+q by choosing one point from each polygon. Return the boundary of the resulting polygon. This is the area swept by Q as its origin moves throughout P. Supply nondegenerate polygons in counterclockwise order without a repeated closing vertex.
// Time: O(n+m)

struct pt {
    ll x, y;
    pt operator+(const pt &p) const { return pt{x + p.x, y + p.y}; }
    pt operator-(const pt &p) const { return pt{x - p.x, y - p.y}; }
    ll cross(const pt &p) const { return x * p.y - y * p.x; }
};

void reorder_polygon(vector<pt> &P) {
    int pos = 0;
    fi(1, sz(P) - 1) {
        if (P[i].y < P[pos].y || (P[i].y == P[pos].y && P[i].x < P[pos].x)) {
            pos = i;
        }
    }
    rotate(P.begin(), P.begin() + pos, P.end());
}

vector<pt> minkowski(vector<pt> P, vector<pt> Q) {
    // the first vertex must be the lowest
    reorder_polygon(P);
    reorder_polygon(Q);
    // we must ensure cyclic indexing
    P.pb(P[0]);
    P.pb(P[1]);
    Q.pb(Q[0]);
    Q.pb(Q[1]);
    // main part
    vector<pt> result;
    int i = 0, j = 0;
    while (i < sz(P) - 2 || j < sz(Q) - 2) {
        result.pb(P[i] + Q[j]);
        if (i == sz(P) - 2) {
            j++;
            continue;
        }
        if (j == sz(Q) - 2) {
            i++;
            continue;
        }
        auto cross = (P[i + 1] - P[i]).cross(Q[j + 1] - Q[j]);
        if (cross >= 0 && i < sz(P) - 2) ++i;
        if (cross <= 0 && j < sz(Q) - 2) ++j;
    }
    return result;
}

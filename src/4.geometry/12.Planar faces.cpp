// Title: Faces and dual of a plane graph
// Task: Given a connected straight-line drawing with distinct integer vertices, list the boundary walk of each face and identify the unbounded face. Edges meet only at shared endpoints. Each dual edge joins the faces on either side of the corresponding input edge. A bridge has the same face on both sides.
// Time: O(n + m log m), O(n + m) space

struct Faces {
    vvi walk;
    vector<pii> dual;
    int outer = 0;
};
Faces planar_faces(const vector<pll> &p, const vector<pii> &edges) {
    int m = sz(edges); // n >= 1, |coordinate| <= 10^9, no loops
    Faces res;
    if (!m) { res.walk = {{0}}; return res; }
    vi to, next(2 * m), face(2 * m, -1);
    vvi out(sz(p));
    for (auto [u, v] : edges) {
        out[u].pb(sz(to)); to.pb(v);
        out[v].pb(sz(to)); to.pb(u);
    }
    auto upper = [](ll x, ll y) { return y > 0 || (y == 0 && x > 0); };
    fi(0, sz(p) - 1) {
        auto &a = out[i];
        sort(All(a), [&](int h, int k) {
            ll x = p[to[h]].first - p[i].first, y = p[to[h]].second - p[i].second;
            ll u = p[to[k]].first - p[i].first, v = p[to[k]].second - p[i].second;
            if (upper(x, y) != upper(u, v)) return upper(x, y);
            return x * v > y * u;
        });
        // Predecessor of the reverse edge keeps the face on the left.
        fj(0, sz(a) - 1) next[a[j] ^ 1] = a[(j + sz(a) - 1) % sz(a)];
    }
    fi(0, 2 * m - 1) {
        if (face[i] != -1) continue;
        int id = sz(res.walk), h = i;
        res.walk.pb({});
        __int128 area = 0;
        do {
            int u = to[h ^ 1], v = to[h];
            face[h] = id; res.walk.back().pb(u);
            area += p[u].first * p[v].second - p[u].second * p[v].first;
            h = next[h];
        } while (h != i);
        if (area < 0) res.outer = id; // for a tree the only face is 0
    }
    fi(0, m - 1) res.dual.pb({face[2*i], face[2*i+1]});
    return res;
}

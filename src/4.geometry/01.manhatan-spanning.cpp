// Title: Manhattan spanning tree
// Task: Connect all given points as cheaply as possible when an edge costs abs(dx)+abs(dy), the distance traveled along grid streets. The function returns a short list of (cost,u,v) candidates containing a minimum spanning tree. Run Kruskal on those edges to select the tree.
// Time: O(n log n)

struct point {
    ll x, y;
};
// Returns a list of edges in the format (weight, u, v).
// Passing this list to Kruskal algorithm will give the Manhattan MST.
vector<tuple<ll, int, int>> manhattan_mst_edges(vector<point> ps) {
    vi ids(sz(ps));
    iota(All(ids), 0);
    vector<tuple<ll, int, int>> edges;
    for (int rot = 0; rot < 4; rot++) { // for every rotation
        sort(All(ids), [&](int i, int j) {
            return (ps[i].x + ps[i].y) < (ps[j].x + ps[j].y);
        });
        map<ll, int, greater<ll>> active; // (xs, id)
        for (auto i : ids) {
            for (auto it = active.lower_bound(ps[i].x); it != active.end();
                 active.erase(it++)) {
                int j = it->second;
                if (ps[i].x - ps[i].y > ps[j].x - ps[j].y) break;
                assert(ps[i].x >= ps[j].x && ps[i].y >= ps[j].y);
                edges.pb({(ps[i].x - ps[j].x) + (ps[i].y - ps[j].y), i, j});
            }
            active[ps[i].x] = i;
        }
        for (auto &p : ps) { // rotate
            if (rot & 1) p.x *= -1;
            else swap(p.x, p.y);
        }
    }
    return edges;
}

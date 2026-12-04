// Title: Flow with lower bounds
// Task: Ship an integer amount from s to t while respecting a minimum and maximum on each edge and conserving flow at other vertices. Given an upper limit U, return the smallest feasible shipment in [0,U] and its edge flows, or nullopt. Set minimum=false to accept any feasible shipment.
// Time: One circulation test for feasibility, O(log(U+2)) for minimization

// Uses Feasible circulation. Require s != t and U >= 0.
optional<pair<ll, vll>> bounded_flow(int n, vector<BoundEdge> edges,
                                     int s, int t, ll U, bool minimum = true) {
    edges.pb({t, s, 0, U});
    // Flow on the return edge equals the amount shipped from s to t.
    auto best = circulation(n, edges);
    if (!best) return nullopt;
    ll lo = 0, hi = best->back();
    while (minimum && lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        edges.back().high = mid;
        auto trial = circulation(n, edges);
        if (trial) {
            best = move(trial);
            hi = best->back();
        } else {
            lo = mid + 1;
        }
    }
    ll value = best->back();
    best->pop_back();
    return make_pair(value, move(*best));
}

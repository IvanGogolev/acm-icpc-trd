// Title: Stoer-Wagner global minimum cut
// Task: Split at least two vertices into two nonempty sets minimizing the total weight of edges between them. Pass a symmetric nonnegative weight matrix with zero diagonal. Sum parallel edge weights. Returns the minimum weight and the original vertices on one side. All weight sums must fit in ll.
// Time: O(n^3), O(n^2) space

pair<ll, vi> min_cut(vvll w) {
    int n = sz(w);
    vi active(n), side;
    iota(All(active), 0);
    vvi group(n);
    fi(0, n - 1) group[i] = {i};
    ll best = LLONG_MAX;
    while (sz(active) > 1) {
        vll weight(n);
        vi used(n);
        int prev = -1;
        fi(0, sz(active) - 1) {
            int v = -1;
            for (int u : active) {
                if (!used[u] && (v == -1 || weight[u] > weight[v])) v = u;
            }
            if (i + 1 == sz(active)) {
                if (side.empty() || weight[v] < best) {
                    best = weight[v]; side = group[v];
                }
                for (int u : active) {
                    if (u != v && u != prev) w[u][prev] = w[prev][u] += w[v][u];
                }
                group[prev].insert(group[prev].end(), All(group[v]));
                active.erase(find(All(active), v));
                break;
            }
            used[v] = 1; prev = v;
            for (int u : active) if (!used[u]) weight[u] += w[v][u];
        }
    }
    return {best, side};
}

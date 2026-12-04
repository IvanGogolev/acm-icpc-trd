// Title: Bridges
// Task: Find the edges whose removal disconnects their endpoints in an undirected graph. The result contains indices in the input edge list. Two parallel edges between the same vertices protect each other, so neither is a bridge. Vertices are zero-based.
// Time: O(V+E)

vi bridges(int n, const vector<pii> &edges) {
    vector<vector<pii>> e(n);
    fi(0, sz(edges) - 1) {
        auto [a, b] = edges[i];
        e[a].pb({b, i}); e[b].pb({a, i});
    }
    int timer = 0;
    vi tin(n, -1), low(n), ans;
    auto dfs = [&](int v, int parent_edge, auto &&self) -> void {
        tin[v] = low[v] = timer++;
        for (auto [y, id] : e[v]) {
            if (id == parent_edge) continue;
            if (tin[y] != -1) low[v] = min(low[v], tin[y]);
            else {
                self(y, id, self);
                low[v] = min(low[v], low[y]);
                if (low[y] > tin[v]) ans.pb(id);
            }
        }
    };
    fi(0, n - 1) {
        if (tin[i] == -1) dfs(i, -1, dfs);
    }
    return ans;
}

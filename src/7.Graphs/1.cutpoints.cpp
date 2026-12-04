// Title: Articulation vertices
// Task: Find every vertex whose removal, together with its incident edges, disconnects vertices that could previously reach each other in an undirected graph. For the chain 0-1-2, removing 1 separates 0 from 2. The function returns each such vertex once.
// Time: O(V+E)

vi cutpoints(const vvi &e) {
    int n = sz(e), timer = 0;
    vi tin(n, -1), low(n), ans;
    auto dfs = [&](int v, int p, auto &&self) -> void {
        tin[v] = low[v] = timer++;
        int children = 0;
        bool cut = false;
        fy(e[v]) {
            if (y == p) continue;
            if (tin[y] != -1) low[v] = min(low[v], tin[y]);
            else {
                self(y, v, self);
                low[v] = min(low[v], low[y]);
                cut |= low[y] >= tin[v];
                children++;
            }
        }
        if (p == -1 ? children > 1 : cut) ans.pb(v);
    };
    fi(0, n - 1) {
        if (tin[i] == -1) dfs(i, -1, dfs);
    }
    return ans;
}

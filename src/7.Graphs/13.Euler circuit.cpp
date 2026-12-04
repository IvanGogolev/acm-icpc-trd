// Title: Euler circuit
// Task: Start at the given vertex, traverse each undirected edge exactly once and return to the start. Vertices may repeat. Return the vertices in walk order, or empty if no such tour exists. Number parallel edges and loops separately so each occurrence is used once.
// Time: O(V+E)

vi euler(int n, const vector<pii> &edges, int start) {
    vector<vector<pii>> e(n);
    fi(0, sz(edges) - 1) {
        auto [a, b] = edges[i];
        e[a].pb({b, i}); e[b].pb({a, i});
    }
    fx(e) {
        if (sz(x) % 2) return {};
    }
    vi st{start}, ord, used(sz(edges));
    while (!st.empty()) {
        int v = st.back();
        if (e[v].empty()) {
            ord.pb(v); st.pop_back();
        } else {
            auto [u, id] = e[v].back();
            e[v].pop_back();
            if (used[id]) continue;
            used[id] = 1;
            st.pb(u);
        }
    }
    if (sz(ord) != sz(edges) + 1) return {};
    return ord;
}

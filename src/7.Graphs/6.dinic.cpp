// Title: Dinic with scaling
// Task: Find the maximum flow from s to a different vertex t using the preceding Network. Each round groups vertices by distance from s and sends flow along several paths. Call on a fresh network for the total, or on an existing residual network for the additional amount.
// Time: O(V(V+E) log(U+2)) with capacity scaling

// Uses Network from Capacity scaling. Mutates residual capacities.
ll dinic(Network &g, int s, int t) {
    int n = sz(g.e);
    vi d(n), ptr(n);
    ll ans = 0, scale = 1, cap = 0;
    fx(g.edges) cap = max(cap, x.cap);
    while (scale <= cap / 2) scale *= 2;
    auto bfs = [&]() {
        fill(All(d), -1);
        vi q{s}; d[s] = 0;
        fi(0, sz(q) - 1) {
            int v = q[i];
            for (int id : g.e[v]) {
                auto z = g.edges[id];
                if (z.cap < scale || d[z.to] != -1) continue;
                d[z.to] = d[v] + 1; q.pb(z.to);
            }
        }
        return d[t] != -1;
    };
    auto dfs = [&](int v, ll f, auto &&self) -> ll {
        if (v == t) return f;
        for (int &i = ptr[v]; i < sz(g.e[v]); i++) {
            int id = g.e[v][i];
            auto z = g.edges[id];
            if (d[z.to] != d[v] + 1 || z.cap < scale) continue;
            ll sent = self(z.to, min(f, z.cap), self);
            if (sent) { g.push(id, sent); return sent; }
        }
        return 0;
    };
    for (; scale; scale /= 2) {
        while (bfs()) {
            fill(All(ptr), 0);
            while (ll f = dfs(s, LLONG_MAX, dfs)) ans += f;
        }
    }
    return ans;
}

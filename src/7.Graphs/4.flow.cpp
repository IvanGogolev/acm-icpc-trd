// Title: Capacity scaling
// Task: Given integer edge capacities, find how much can be sent from source s to a different sink t. Intermediate vertices must pass on everything they receive. Start with zero flow. The function returns the maximum amount and updates the residual capacities. Set back=cap for an undirected edge.
// Time: O((V+E) E log(U+2)), maximum capacity U

struct Network {
    struct Edge { int to; ll cap; };
    vector<Edge> edges;
    vvi e;
    explicit Network(int n) : e(n) {}
    // Set back = cap for an undirected edge. Consecutive IDs are reverses.
    void add(int a, int b, ll cap, ll back = 0) {
        e[a].pb(sz(edges)); edges.pb({b, cap});
        e[b].pb(sz(edges)); edges.pb({a, back});
    }
    void push(int id, ll f) { edges[id].cap -= f; edges[id ^ 1].cap += f; }
};
ll scaling_flow(Network &g, int s, int t) {
    ll ans = 0, scale = 1, cap = 0;
    fx(g.edges) cap = max(cap, x.cap);
    while (scale <= cap / 2) scale *= 2;
    vi seen(sz(g.e));
    auto dfs = [&](int v, auto &&self) -> bool {
        if (v == t) return true;
        seen[v] = 1;
        for (int id : g.e[v]) {
            auto z = g.edges[id];
            if (z.cap >= scale && !seen[z.to] && self(z.to, self)) {
                g.push(id, scale); return true;
            }
        }
        return false;
    };
    for (; scale; scale /= 2) {
        while (true) {
            fill(All(seen), 0);
            if (!dfs(s, dfs)) break;
            ans += scale;
        }
    }
    return ans;
}

// Title: Offline dynamic connectivity
// Task: Given the whole timeline of edge additions and removals in an undirected graph, find the component count at every time. For an edge added at l and removed at r, insert [l,r). Count isolated vertices as components. Run dfs once to fill ans for all q times.
// Time: O(q + K log(q+1) log(n+1)) for K lifetimes

struct Connectivity {
    int q, components;
    vi p, size, ans;
    vector<vector<pii>> tree;
    Connectivity(int n, int times) : q(times), components(n),
        p(n), size(n, 1), ans(q), tree(4 * q) { iota(All(p), 0); }
    int root(int v) {
        while (v != p[v]) v = p[v];
        return v;
    }
    void add(pii edge, int l, int r, int x, int lx, int rx) {
        if (r <= lx || rx <= l) return;
        if (l <= lx && rx <= r) { tree[x].pb(edge); return; }
        int m = (lx + rx) / 2;
        add(edge, l, r, 2*x, lx, m);
        add(edge, l, r, 2*x+1, m, rx);
    }
    void dfs(int x, int lx, int rx) {
        vi changed;
        for (auto [a, b] : tree[x]) {
            a = root(a); b = root(b);
            if (a == b) continue;
            if (size[a] > size[b]) swap(a, b);
            changed.pb(a); p[a] = b; size[b] += size[a]; components--;
        }
        if (rx - lx == 1) ans[lx] = components;
        else {
            int m = (lx + rx) / 2;
            dfs(2*x, lx, m); dfs(2*x+1, m, rx);
        }
        reverse(All(changed));
        fx(changed) {
            size[p[x]] -= size[x]; p[x] = x; components++;
        }
    }
    // Insert every active interval [l,r); then call dfs(1,0,q), q > 0.
    void add(pii edge, int l, int r) { add(edge, l, r, 1, 0, q); }
};

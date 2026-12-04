// Title: Edmonds' blossom matching
// Task: Choose as many vertex-disjoint edges as possible in an undirected unweighted graph, including graphs with odd cycles. Pass the adjacency lists in both directions. The returned array gives each vertex's partner or -1 if unmatched. Output (v, mate[v]) once, for v < mate[v].
// Time: O(n^3) for a simple graph, O(n) extra space

struct Blossom {
    const vvi &g;
    vi mate, parent, base, q;
    vi outer, inside;
    Blossom(const vvi &g) : g(g), mate(sz(g), -1) {}
    int common_base(int a, int b) {
        vi seen(sz(g));
        while (true) {
            a = base[a];
            seen[a] = 1;
            if (mate[a] == -1) break;
            a = parent[mate[a]];
        }
        while (!seen[base[b]]) b = parent[mate[base[b]]];
        return base[b];
    }
    void mark(int v, int b, int child) {
        while (base[v] != b) {
            inside[base[v]] = inside[base[mate[v]]] = 1;
            parent[v] = child;
            child = mate[v];
            v = parent[child];
        }
    }
    void augment(int root) {
        int n = sz(g);
        parent.assign(n, -1); outer.assign(n, 0);
        base.resize(n); iota(All(base), 0);
        q = {root}; outer[root] = 1;
        fi(0, sz(q) - 1) {
            int v = q[i];
            for (int u : g[v]) {
                if (base[u] == base[v] || mate[v] == u) continue;
                if (u == root || (mate[u] != -1 && parent[mate[u]] != -1)) {
                    int b = common_base(v, u);
                    inside.assign(n, 0);
                    mark(v, b, u); mark(u, b, v);
                    fj(0, n - 1) {
                        if (!inside[base[j]]) continue;
                        base[j] = b;
                        if (!outer[j]) { outer[j] = 1; q.pb(j); }
                    }
                } else if (parent[u] == -1) {
                    parent[u] = v;
                    if (mate[u] == -1) {
                        while (u != -1) {
                            int p = parent[u], next = mate[p];
                            mate[u] = p; mate[p] = u; u = next;
                        }
                        return;
                    }
                    outer[mate[u]] = 1;
                    q.pb(mate[u]);
                }
            }
        }
    }
    vi solve() {
        fi(0, sz(g) - 1) if (mate[i] == -1) augment(i);
        return mate;
    }
};

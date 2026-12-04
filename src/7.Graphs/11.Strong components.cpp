// Title: Strongly connected components
// Task: Group vertices of a directed graph so that any two vertices in the same group can reach each other in both directions. The result gives one group ID per vertex. Contracting each group to one vertex gives an acyclic graph, and every edge between groups goes from a smaller ID to a larger one.
// Time: O(V+E)

vi scc(const vvi &e) {
    int n = sz(e);
    vvi er(n);
    fi(0, n - 1) {
        fy(e[i]) er[y].pb(i);
    }
    vi ord, seen(n), comp(n, -1);
    auto dfs = [&](int v, auto &&self) -> void {
        seen[v] = 1;
        fy(e[v]) {
            if (!seen[y]) self(y, self);
        }
        ord.pb(v);
    };
    fi(0, n - 1) {
        if (!seen[i]) dfs(i, dfs);
    }
    reverse(All(ord));
    auto paint = [&](int v, int c, auto &&self) -> void {
        comp[v] = c;
        fy(er[v]) {
            if (comp[y] == -1) self(y, c, self);
        }
    };
    int c = 0;
    fx(ord) {
        if (comp[x] == -1) paint(x, c++, paint);
    }
    return comp;
}

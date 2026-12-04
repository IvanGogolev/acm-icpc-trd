// Title: Feasible circulation
// Task: Each directed edge must carry an integer flow between its lower and upper bounds. Find one flow per edge, in input order, such that every vertex receives as much as it sends. Return nullopt if the requirements conflict.
// Time: O(V+E) setup and one max-flow call

// Uses Network and dinic. Vertices are 0..n-1. Totals must fit ll.
struct BoundEdge { int from, to; ll low, high; };
optional<vll> circulation(int n, const vector<BoundEdge> &edges) {
    int S = n, T = n + 1;
    Network g(n + 2);
    vll balance(n);
    for (auto [a, b, low, high] : edges) {
        if (low < 0 || high < low) return nullopt;
        g.add(a, b, high - low);
        balance[a] -= low; balance[b] += low;
    }
    ll need = 0;
    fi(0, n - 1) {
        if (balance[i] > 0) {
            g.add(S, i, balance[i]); need += balance[i];
        } else if (balance[i] < 0) {
            g.add(i, T, -balance[i]);
        }
    }
    if (dinic(g, S, T) != need) return nullopt;
    vll flow(sz(edges));
    fi(0, sz(edges) - 1) {
        flow[i] = edges[i].low + g.edges[2*i + 1].cap;
    }
    return flow;
}

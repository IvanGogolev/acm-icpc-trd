// Title: Minimum-cost maximum flow
// Task: Ship as much as possible from s to t up to limit, then minimize total cost among shipments of that size. Each directed edge has an integer capacity and a cost per unit. Return (amount,total cost). Require s != t and no initial negative-cost cycle. Individual edge costs may be negative.
// Time: O(V(E+V) + (A+1)(V+E) log(V+1)) for A augmentations

struct MinCost {
    struct Edge { int to; ll cap, w; };
    vvi e;
    vector<Edge> edges;
    explicit MinCost(int n) : e(n) {}
    void add(int a, int b, ll cap, ll w) {
        e[a].pb(sz(edges)); edges.pb({b, cap, w});
        e[b].pb(sz(edges)); edges.pb({a, 0, -w});
    }
    pll run(int s, int t, ll limit = LLONG_MAX) {
        const ll inf = LLONG_MAX / 4;
        int n = sz(e);
        vll h(n);
        // Super-source Bellman-Ford supplies feasible initial potentials.
        fi(1, n - 1) {
            bool changed = false;
            fj(0, n - 1) {
                for (int id : e[j]) {
                    auto z = edges[id];
                    if (z.cap && h[z.to] > h[j] + z.w) {
                        h[z.to] = h[j] + z.w;
                        changed = true;
                    }
                }
            }
            if (!changed) break;
        }
        ll flow = 0, cost = 0;
        while (flow < limit) {
            vll d(n, inf);
            vi par(n, -1);
            set<pll> q{{0, s}};
            d[s] = 0;
            while (!q.empty()) {
                auto [dv, v] = *q.begin();
                q.erase(q.begin());
                for (int id : e[v]) {
                    auto z = edges[id];
                    if (!z.cap) continue;
                    ll nd = dv + z.w + h[v] - h[z.to];
                    if (nd >= d[z.to]) continue;
                    q.erase({d[z.to], z.to});
                    q.ins({nd, z.to}); d[z.to] = nd; par[z.to] = id;
                }
            }
            if (par[t] == -1) break;
            fi(0, n - 1) {
                if (d[i] != inf) h[i] += d[i];
            }
            ll f = limit - flow;
            for (int v = t; v != s; v = edges[par[v] ^ 1].to) {
                f = min(f, edges[par[v]].cap);
            }
            for (int v = t; v != s; v = edges[par[v] ^ 1].to) {
                edges[par[v]].cap -= f; edges[par[v] ^ 1].cap += f;
            }
            flow += f; cost += f * (h[t] - h[s]);
        }
        return {flow, cost};
    }
};

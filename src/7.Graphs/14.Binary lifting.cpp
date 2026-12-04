// Title: Binary lifting and LCA
// Task: Preprocess a rooted tree for two queries. ancestor(v,k) moves k parent links upward and returns -1 if that goes above the root. lca(a,b) returns the deepest vertex that is an ancestor of both, the first meeting point when walking up their paths. A vertex is its own zeroth ancestor.
// Time: O(n log n) preprocessing, O(log n) per query

struct Lifting {
    vvi up;
    vi depth;
    Lifting(const vvi &e, int root) : depth(sz(e)) {
        int n = sz(e), log = 1;
        while ((1LL << log) < n) log++;
        up.assign(log, vi(n, root));
        vi q{root};
        fi(0, sz(q) - 1) {
            int v = q[i];
            fy(e[v]) {
                if (y != up[0][v]) {
                    depth[y] = depth[v] + 1;
                    up[0][y] = v; q.pb(y);
                }
            }
        }
        fi(1, log - 1) {
            fj(0, n - 1) up[i][j] = up[i-1][up[i-1][j]];
        }
    }
    int ancestor(int v, ll k) const {
        if (k > depth[v]) return -1;
        fi(0, sz(up) - 1) {
            if ((k >> i) & 1) v = up[i][v];
        }
        return v;
    }
    int lca(int a, int b) const {
        if (depth[a] < depth[b]) swap(a,b);
        a = ancestor(a, depth[a] - depth[b]);
        if (a == b) return a;
        fdi(sz(up) - 1, 0) {
            if (up[i][a] != up[i][b]) {
                a = up[i][a]; b = up[i][b];
            }
        }
        return up[0][a];
    }
};

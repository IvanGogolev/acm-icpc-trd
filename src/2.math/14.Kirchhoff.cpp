// Title: Kirchhoff's matrix-tree theorem
// Task: Count spanning trees of an undirected multigraph modulo the prime in Modular arithmetic. Each parallel edge is a separate choice. Delete the last row and column of the degree matrix minus the adjacency matrix. Its determinant is the answer, including 0 for a disconnected graph and 1 for a single vertex.
// Time: O(m + n^3 + n log mod), O(n^2) space

// Uses add, mult, obr and mod from Modular arithmetic.
int det_mod(vvi a) { // entries in [0, mod)
    int n = sz(a), ans = 1;
    fi(0, n - 1) {
        int r = i;
        while (r < n && !a[r][i]) r++;
        if (r == n) return 0;
        if (r != i) {
            swap(a[r], a[i]);
            ans = mod - ans;
        }
        ans = mult(ans, a[i][i]);
        int inv = obr(a[i][i]);
        fj(i + 1, n - 1) {
            int k = mult(a[j][i], inv);
            fo(i + 1, n - 1) {
                a[j][o] = add(a[j][o], mod - mult(k, a[i][o]));
            }
        }
    }
    return ans;
}
int spanning_trees(int n, const vector<pii> &edges) { // n >= 1
    vvi a(n - 1, vi(n - 1));
    for (auto [u, v] : edges) {
        if (u == v) continue;
        if (u < n - 1) a[u][u] = add(a[u][u], 1);
        if (v < n - 1) a[v][v] = add(a[v][v], 1);
        if (max(u, v) < n - 1) a[u][v] = a[v][u] = add(a[u][v], mod - 1);
    }
    return det_mod(move(a));
}

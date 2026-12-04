// Title: Centroid decomposition
// Task: For each unordered pair of distinct vertices in a weighted tree, take the lightest edge on the path joining them. Sum these values over all pairs. For example, if weights are road capacities, this sums the bottleneck capacity between each pair of towns. Call solve(root) once and read ans.
// Time: O(n log^2 n) including sorting at centroids

struct Centroids {
    vector<vector<pii>> e;
    vi used, s;
    ll ans = 0;
    explicit Centroids(vector<vector<pii>> graph) : e(move(graph)),
        used(sz(e)), s(sz(e)) {}
    void sizes(int v, int p) {
        s[v] = 1;
        for (auto [u, w] : e[v]) {
            if (u != p && !used[u]) {
                sizes(u, v); s[v] += s[u];
            }
        }
    }
    int centroid(int v, int p, int n) {
        for (auto [u, w] : e[v]) {
            if (u != p && !used[u] && s[u] > n/2) return centroid(u, v, n);
        }
        return v;
    }
    void collect(int v, int p, int d, int c, vector<pii> &arr) {
        arr.pb({d, c});
        for (auto [u, w] : e[v]) {
            if (u != p && !used[u]) collect(u, v, min(d, w), c, arr);
        }
    }
    void solve(int root) {
        sizes(root, -1);
        int v = centroid(root, -1, s[root]), k = 0;
        used[v] = 1;
        vector<pii> arr;
        for (auto [u, w] : e[v]) {
            if (!used[u]) collect(u, v, w, k++, arr);
        }
        sort(Allr(arr));
        vi cnt(k);
        fi(0, sz(arr) - 1) {
            auto [d, c] = arr[i];
            ans += (ll)d * (1 + i - cnt[c]); // Includes the path to v.
            cnt[c]++;
        }
        for (auto [u, w] : e[v]) {
            if (!used[u]) solve(u);
        }
    }
};

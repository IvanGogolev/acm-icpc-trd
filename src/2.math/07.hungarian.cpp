// Title: Hungarian assignment
// Task: Assign each of n workers to a different one of m jobs (n <= m). Entry a[i][j] is the cost of giving job j to worker i. With rows and columns numbered from 1, the function returns the minimum total cost and the chosen job for every worker.
// Time: O(n^2 m)

pair<ll, vi> hungarian(const vvll &a) {
    int n = sz(a) - 1, m = sz(a[0]) - 1;
    const ll inf = (1LL << 60);
    vll u(n + 1), v(m + 1);
    vi p(m + 1), way(m + 1);
    fi(1, n) {
        p[0] = i;
        int j0 = 0;
        vll best(m + 1, inf);
        vb used(m + 1);
        do {
            used[j0] = true;
            int row = p[j0], j1 = 0;
            ll delta = inf;
            fj(1, m) {
                if (!used[j]) {
                    ll cur = a[row][j] - u[row] - v[j];
                    if (cur < best[j]) { best[j] = cur; way[j] = j0; }
                    if (best[j] < delta) { delta = best[j]; j1 = j; }
                }
            }
            fj(0, m) {
                if (used[j]) { u[p[j]] += delta; v[j] -= delta; }
                else best[j] -= delta;
            }
            j0 = j1;
        } while (p[j0]);
        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0);
    }
    vi ans(n + 1);
    fj(1, m) {
        if (p[j]) ans[p[j]] = j;
    }
    return {-v[0], ans};
}

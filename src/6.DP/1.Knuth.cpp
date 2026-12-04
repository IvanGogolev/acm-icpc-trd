// Title: Knuth optimization
// Task: Find the cheapest way to combine adjacent intervals, for example merging neighboring piles at a cost equal to their total size. A split k costs D[i,k]+D[k+1,j]+cost(i,j), with D[i,i]=0. Use this optimization only when the best splits satisfy opt[i,j-1] <= opt[i,j] <= opt[i+1,j].
// Time: O(n^2) for constant-time cost

template<class Cost>
ll knuth(int n, Cost cost) {
    if (!n) return 0;
    vvll dp(n, vll(n));
    vvi opt(n, vi(n));
    fi(0, n - 1) opt[i][i] = i;
    fdi(n - 2, 0) {
        fj(i + 1, n - 1) {
            ll best = LLONG_MAX;
            for (int k = opt[i][j - 1]; k <= min(j - 1, opt[i + 1][j]); k++) {
                ll v = dp[i][k] + dp[k + 1][j];
                if (v <= best) { best = v; opt[i][j] = k; }
            }
            dp[i][j] = best + cost(i, j);
        }
    }
    return dp[0][n - 1];
}

// Title: 2-SAT
// Task: Choose true or false for each variable so every two-choice clause (a OR b) has at least one true literal. Each literal may be a variable or its negation. Return one assignment, or empty if impossible. For zero-based variable i, use 2*i+1 for true and 2*i for its negation.
// Time: O(variables + clauses)

// Requires scc above. Positive literal i is 2*i+1, negative is 2*i.
optional<vi> two_sat(int n, const vector<pii> &clauses) {
    vvi e(2 * n);
    for (auto [a, b] : clauses) {
        e[a ^ 1].pb(b);
        e[b ^ 1].pb(a);
    }
    vi c = scc(e), ans(n);
    fi(0, n - 1) {
        if (c[2*i] == c[2*i+1]) return {};
        ans[i] = c[2*i+1] > c[2*i];
    }
    return ans;
}

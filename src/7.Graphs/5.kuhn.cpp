// Title: Kuhn matching
// Task: Given two groups and their allowed pairs, choose as many pairs as possible with no person or item used twice. List the allowed right neighbors for each left vertex. The result gives each right vertex's matched left partner, or -1 if it has none.
// Time: O(L(E+1)+R) for L left and R right vertices

vi kuhn(const vvi &e, int right_size) {
    vi seen(sz(e), -1), p(right_size, -1);
    int cur = 0;
    auto dfs = [&](int v, auto &&self) -> bool {
        if (seen[v] == cur) return false;
        seen[v] = cur;
        fz(e[v]) {
            if (p[z] == -1 || self(p[z], self)) {
                p[z] = v;
                return true;
            }
        }
        return false;
    };
    fi(0, sz(e) - 1) { cur = i; dfs(i, dfs); }
    return p;
}

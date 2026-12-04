// Title: Fenwick trees
// Task: Maintain an initially zero array under point additions. sum(i) gives a[0]+...+a[i], so sum(r)-sum(l-1) gives the inclusive interval [l,r]. The matrix version adds to one cell and sums the rectangle from (0,0) through (x,y). Indices start at zero.
// Time: O(log n) in 1D, O(log n log m) in 2D

struct Fenwick {
    vll fen;
    explicit Fenwick(int n) : fen(n) {}
    void add(int p, ll val) {
        for (int i = p; i < sz(fen); i |= i + 1) fen[i] += val;
    }
    ll sum(int p) {
        ll res = 0;
        for (int i = p; i >= 0; i = (i & (i + 1)) - 1) res += fen[i];
        return res;
    }
};
// Sum of [0,x] by [0,y] after point additions. Both calls take O(log n log m).
struct Fenwick2D {
    vvll fen;
    Fenwick2D(int n, int m) : fen(n, vll(m)) {}
    void add(int x, int y, ll val) {
        for (int i = x; i < sz(fen); i |= i + 1) {
            for (int j = y; j < sz(fen[i]); j |= j + 1) fen[i][j] += val;
        }
    }
    ll sum(int x, int y) {
        ll res = 0;
        for (int i = x; i >= 0; i = (i & (i + 1)) - 1) {
            for (int j = y; j >= 0; j = (j & (j + 1)) - 1) res += fen[i][j];
        }
        return res;
    }
};

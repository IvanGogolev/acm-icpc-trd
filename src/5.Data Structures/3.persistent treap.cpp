// Title: Persistent implicit treap
// Task: Keep old versions of a sequence while editing a new one. Each root represents one version. seg_copy(root,from,to,k) copies k consecutive values from the original version into the destination, even if the ranges overlap. Positions start at zero. Save the returned root to keep the edit.
// Time: Expected O(log n) time and new nodes per operation

struct PersistentTreap {
    struct Node { int val, l, r, size; };
    vector<Node> t{{0, 0, 0, 0}}; // Index 0 is the empty tree.
    int node(int val) { t.pb({val, 0, 0, 1}); return sz(t) - 1; }
    int copy(int v) { Node a = t[v]; t.pb(a); return sz(t) - 1; }
    void upd(int v) { t[v].size = 1 + t[t[v].l].size + t[t[v].r].size; }
    int merge(int l, int r) {
        if (!l || !r) return l ? l : r;
        int a = t[l].size, b = t[r].size;
        if (uniform_int_distribution<int>(1, a + b)(rnd) <= a) {
            l = copy(l); t[l].r = merge(t[l].r, r); upd(l); return l;
        }
        r = copy(r); t[r].l = merge(l, t[r].l); upd(r); return r;
    }
    pii split(int v, int k) { // First k elements, then the rest.
        if (!k) return {0, v};
        if (k == t[v].size) return {v, 0};
        v = copy(v);
        int left = t[t[v].l].size;
        if (k <= left) {
            auto [a, b] = split(t[v].l, k);
            t[v].l = b; upd(v); return {a, v};
        }
        auto [a, b] = split(t[v].r, k - left - 1);
        t[v].r = a; upd(v); return {v, b};
    }
    int seg_copy(int root, int from, int to, int k) {
        auto src = split(root, from);
        auto part = split(src.second, k);
        auto dst = split(root, to);
        auto tail = split(dst.second, k);
        return merge(dst.first, merge(part.first, tail.second));
    }
};

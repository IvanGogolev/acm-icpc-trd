// Title: Persistent segment tree
// Task: Keep several versions of a nonempty array. sett changes one position and returns a new root, so earlier roots can still answer queries. gett(root,l,r) sums positions l through r-1 in the chosen version. Two versions can share a root until one is changed.
// Time: O(n) build, O(log n) update/query, O(log n) new nodes per update

struct Node {
    int lx;
    int rx;
    ll s;
    Node *left;
    Node *right;
};
Node *make(const vll &a, int lx, int rx) {
    Node *v = new Node{lx, rx, 0, nullptr, nullptr};
    if (rx - lx == 1) {
        v->s = a[lx];
        return v;
    }
    int m = (lx + rx) / 2;
    v->left = make(a, lx, m);
    v->right = make(a, m, rx);
    v->s = v->left->s + v->right->s;
    return v;
}
ll gett(Node *v, int l, int r) {
    if (l >= v->rx || v->lx >= r) return 0;
    if (l <= v->lx && v->rx <= r) return v->s;
    return gett(v->left, l, r) + gett(v->right, l, r);
}
Node *sett(Node *v, int i, ll val) {
    Node *t = new Node{*v};
    if (t->rx - t->lx == 1) {
        t->s = val;
        return t;
    }
    int m = (t->lx + t->rx) / 2;
    if (i < m) {
        t->left = sett(t->left, i, val);
    } else {
        t->right = sett(t->right, i, val);
    }
    t->s = t->left->s + t->right->s;
    return t;
}

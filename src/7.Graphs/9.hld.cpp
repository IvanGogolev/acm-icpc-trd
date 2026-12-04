// Title: Heavy-light decomposition
// Task: Maintain weights on the vertices of a rooted tree, initially all zero. Assign a new weight to one vertex or sum every vertex on the path from a to b, including both ends. The same structure finds their lowest common ancestor, the deepest vertex on both paths to the root.
// Time: O(n) build, O(log n) update/LCA, O(log^2 n) path sum

struct HLD {
    vvi e;
    vi par, depth, size, heavy, head, pos;
    vll tree;
    int n, timer = 0;
    HLD(vvi graph, int root) : e(move(graph)), par(sz(e), -1), depth(sz(e)),
        size(sz(e)), heavy(sz(e), -1), head(sz(e)), pos(sz(e)),
        tree(2 * sz(e)), n(sz(e)) {
        sizes(root); build(root, root);
    }
    void sizes(int v) {
        size[v] = 1;
        fy(e[v]) {
            if (y != par[v]) {
                par[y] = v; depth[y] = depth[v] + 1; sizes(y);
                size[v] += size[y];
                if (heavy[v] == -1 || size[y] > size[heavy[v]]) heavy[v] = y;
            }
        }
    }
    void build(int v, int h) {
        head[v] = h; pos[v] = timer++;
        if (heavy[v] != -1) build(heavy[v], h);
        fy(e[v]) {
            if (y != par[v] && y != heavy[v]) build(y, y);
        }
    }
    void change(int v, ll val) {
        int i = pos[v] + n;
        tree[i] = val;
        while (i > 1) {
            i /= 2; tree[i] = tree[2*i] + tree[2*i+1];
        }
    }
    ll sum(int l, int r) { // inclusive
        ll res = 0;
        for (l += n, r += n + 1; l < r; l /= 2, r /= 2) {
            if (l & 1) res += tree[l++];
            if (r & 1) res += tree[--r];
        }
        return res;
    }
    int lca(int a, int b) {
        while (head[a] != head[b]) {
            if (depth[head[a]] < depth[head[b]]) swap(a, b);
            a = par[head[a]];
        }
        return depth[a] < depth[b] ? a : b;
    }
    ll get(int a, int b) {
        ll res = 0;
        while (head[a] != head[b]) {
            if (depth[head[a]] < depth[head[b]]) swap(a, b);
            res += sum(pos[head[a]], pos[a]); a = par[head[a]];
        }
        return res + sum(min(pos[a], pos[b]), max(pos[a], pos[b]));
    }
};

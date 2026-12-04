// Title: Lazy segment tree for range sums
// Task: Given an array, add d to every element of [l,r) with update(l,r,1,d), or assign them all v with update(l,r,0,v). sum(l,r) returns their total. A pending update stores the map x -> m*x+b, so an assignment to zero works like any other assignment. Arithmetic must fit ll.
// Time: O(n) build, O(log(n+1)) per operation

struct RangeSum {
    int n = 1;
    vll tree, add;
    vi mul;
    explicit RangeSum(const vll &a) {
        while (n < sz(a)) n *= 2;
        tree.assign(2*n, 0); add.assign(2*n, 0); mul.assign(2*n, 1);
        fi(0, sz(a) - 1) tree[n+i] = a[i];
        fdi(n - 1, 1) tree[i] = tree[2*i] + tree[2*i+1];
    }
    void apply(int v, int len, int m, ll b) {
        tree[v] = m * tree[v] + len * b;
        mul[v] *= m; add[v] = m * add[v] + b;
    }
    void push(int v, int half) {
        apply(2*v, half, mul[v], add[v]);
        apply(2*v+1, half, mul[v], add[v]);
        mul[v] = 1; add[v] = 0;
    }
    void update(int l, int r, int m, ll b, int v, int a, int z) {
        if (r <= a || z <= l) return;
        if (l <= a && z <= r) { apply(v, z-a, m, b); return; }
        int h = (a+z)/2;
        push(v, h-a);
        update(l, r, m, b, 2*v, a, h);
        update(l, r, m, b, 2*v+1, h, z);
        tree[v] = tree[2*v] + tree[2*v+1];
    }
    ll sum(int l, int r, int v, int a, int z) {
        if (r <= a || z <= l) return 0;
        if (l <= a && z <= r) return tree[v];
        int h = (a+z)/2;
        push(v, h-a);
        return sum(l,r,2*v,a,h) + sum(l,r,2*v+1,h,z);
    }
    void update(int l, int r, int m, ll b) { update(l,r,m,b,1,0,n); }
    ll sum(int l, int r) { return sum(l,r,1,0,n); }
};

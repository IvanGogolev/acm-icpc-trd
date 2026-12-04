// Title: Union area of rectangles
// Task: Given axis-aligned rectangles as (x1,y1,x2,y2) with ordered endpoints, find the area covered by at least one rectangle. Overlapping regions count once. The sweep multiplies the width of each vertical strip by its covered height. The total must fit ll.
// Time: O(n log n)

ll rectangle_area(const vector<array<int, 4>> &rect) {
    vector<array<int, 4>> events;
    vi ys;
    for (auto [x1, y1, x2, y2] : rect) {
        if (x1 == x2 || y1 == y2) continue;
        events.pb({x1, y1, y2, 1});
        events.pb({x2, y1, y2, -1});
        ys.pb(y1); ys.pb(y2);
    }
    if (ys.empty()) return 0;
    sort(All(ys)); ys.erase(unique(All(ys)), ys.end());
    sort(All(events));
    vi cnt(4 * sz(ys));
    vll len(4 * sz(ys));
    auto add = [&](int l, int r, int v, int x, int lx, int rx,
                   auto &&self) -> void {
        if (r <= lx || rx <= l) return;
        if (l <= lx && rx <= r) cnt[x] += v;
        else {
            int m = (lx + rx) / 2;
            self(l, r, v, x * 2, lx, m, self);
            self(l, r, v, x * 2 + 1, m, rx, self);
        }
        if (cnt[x]) len[x] = (ll)ys[rx] - ys[lx];
        else len[x] = rx - lx == 1 ? 0 : len[x * 2] + len[x * 2 + 1];
    };
    ll ans = 0, last = events[0][0];
    for (auto [x, y1, y2, v] : events) {
        ans += (x - last) * len[1];
        int l = lower_bound(All(ys), y1) - ys.begin();
        int r = lower_bound(All(ys), y2) - ys.begin();
        add(l, r, v, 1, 0, sz(ys) - 1, add);
        last = x;
    }
    return ans;
}

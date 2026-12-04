// Title: Closest pair of points
// Task: Among at least two integer points, find the smallest squared Euclidean distance, dx*dx+dy*dy, over all pairs of input positions. Duplicate points give zero. Compare the returned value directly to a squared distance limit. All squared distances must fit ll.
// Time: O(n log n) time, O(n) auxiliary space

ll closest_pair(vector<pll> p) {
    sort(All(p));
    vector<pll> tmp(sz(p)), strip(sz(p));
    auto by_y = [](pll a, pll b) { return a.second < b.second; };
    auto square = [](ll v) { return v * v; };
    auto dist = [&](pll a, pll b) {
        return square(a.first - b.first) + square(a.second - b.second);
    };
    auto solve = [&](int l, int r, auto &&self) -> ll {
        ll best = LLONG_MAX;
        if (r - l <= 3) {
            fi(l, r - 1) {
                fj(i + 1, r - 1) best = min(best, dist(p[i], p[j]));
            }
            sort(p.begin() + l, p.begin() + r, by_y);
            return best;
        }
        int m = (l + r) / 2;
        ll x = p[m].first;
        ll left = self(l, m, self), right = self(m, r, self);
        best = min(left, right);
        merge(p.begin()+l, p.begin()+m, p.begin()+m, p.begin()+r,
              tmp.begin()+l, by_y);
        copy(tmp.begin()+l, tmp.begin()+r, p.begin()+l);
        int k = 0;
        fi(l, r - 1) {
            if (square(p[i].first - x) < best) {
                fdj(k - 1, 0) {
                    if (square(p[i].second - strip[j].second) >= best) break;
                    best = min(best, dist(p[i], strip[j]));
                }
                strip[k++] = p[i];
            }
        }
        return best;
    };
    return solve(0, sz(p), solve);
}

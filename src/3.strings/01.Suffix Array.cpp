// Title: Suffix array and LCP
// Task: Sort all nonempty suffixes of a string alphabetically and store their starting indices in arr. For "aba" the order is [2,0,1], spelling "a", "aba", "ba". init_lcp() records how many leading characters each neighboring pair shares, which helps find repeated substrings.
// Time: O(n log n) construction, O(n) LCP

struct Suff_arr {
    string s;
    vi arr, LCP;
    void init(string text) {
        s = move(text);
        int n = sz(s) + 1;
        vi cls(n), cnt(max(n, 257)), tmp(n);
        arr.resize(n);
        fi(0, n - 2) cls[i] = 1 + (unsigned char)s[i];
        fx(cls) cnt[x]++;
        fi(1, sz(cnt) - 1) cnt[i] += cnt[i - 1];
        fdi(n - 1, 0) arr[--cnt[cls[i]]] = i;
        for (int len = 1; len < n; len *= 2) {
            fi(0, n - 1) tmp[i] = (arr[i] - len + n) % n;
            fill(All(cnt), 0);
            fx(cls) cnt[x]++;
            fi(1, sz(cnt) - 1) cnt[i] += cnt[i - 1];
            fdi(n - 1, 0) arr[--cnt[cls[tmp[i]]]] = tmp[i];
            tmp[arr[0]] = 0;
            fi(1, n - 1) {
                int u = arr[i - 1], v = arr[i];
                bool diff = cls[u] != cls[v] ||
                    cls[(u + len) % n] != cls[(v + len) % n];
                tmp[v] = tmp[u] + diff;
            }
            cls.swap(tmp);
        }
        arr.erase(arr.begin()); // Drop the sentinel suffix.
        LCP.clear();
    }
    // LCP[i] compares arr[i] with arr[i+1]; the last value is zero.
    void init_lcp() {
        int n = sz(s), k = 0;
        vi rank(n);
        LCP.assign(n, 0);
        fi(0, n - 1) rank[arr[i]] = i;
        fi(0, n - 1) {
            int r = rank[i];
            if (r == n - 1) { k = 0; continue; }
            int j = arr[r + 1];
            while (max(i, j) + k < n && s[i + k] == s[j + k]) k++;
            LCP[r] = k;
            if (k) k--;
        }
    }
};

// Title: Z-function
// Task: For every position i > 0, count how many letters starting there match the beginning of the string. In "ababa", z[2]=3 because the suffix starts with "aba". To search for a pattern, compute Z on pattern + separator + text using a separator absent from both.
// Time: O(n)

vi z_function(const string &s) {
    int n = sz(s);
    vi z(n);
    int l = 0, r = 0;
    fi(1, n - 1) {
        if (i <= r) z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
            z[i]++;
        }
        if (i + z[i] - 1 > r) {
            l = i;
            r = i + z[i] - 1;
        }
    }
    return z;
}

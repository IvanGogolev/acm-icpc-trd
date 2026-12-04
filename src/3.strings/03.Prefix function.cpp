// Title: Prefix function
// Task: For each prefix ending at i, find the longest shorter string that is both its beginning and its ending. Store that length in pi[i]. For "ababa" the last value is 3 because "aba" occurs at both ends. This tells KMP how much of a match it can keep after a mismatch.
// Time: O(n)

vi prefix_function(const string &s) {
    int n = sz(s);
    vi pi(n);
    fi(1, n - 1) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) {
            j = pi[j - 1];
        }
        if (s[i] == s[j]) j++;
        pi[i] = j;
    }
    return pi;
}

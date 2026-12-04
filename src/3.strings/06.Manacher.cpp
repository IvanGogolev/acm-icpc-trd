// Title: Manacher palindrome radii
// Task: Find the longest palindrome around every character and every gap. At character i its length is 2*odd[i]-1. At the gap before i its length is 2*even[i]. For "abba", even[2]=2 describes the whole string.
// Time: O(n)

pair<vi, vi> manacher(const string &s) {
    int n = sz(s), l = 0, r = -1;
    vi odd(n), even(n);
    fi(0, n - 1) {
        int k = i > r ? 1 : min(odd[l + r - i], r - i + 1);
        while (i >= k && i + k < n && s[i - k] == s[i + k]) k++;
        odd[i] = k--;
        if (i + k > r) { l = i - k; r = i + k; }
    }
    l = 0; r = -1;
    fi(0, n - 1) {
        int k = i > r ? 0 : min(even[l + r - i + 1], r - i + 1);
        while (i > k && i + k < n && s[i - k - 1] == s[i + k]) k++;
        even[i] = k--;
        if (i + k > r) { l = i - k - 1; r = i + k; }
    }
    return {odd, even};
}

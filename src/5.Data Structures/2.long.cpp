// Title: Nonnegative big integers
// Task: Use Long when an exact nonnegative integer can exceed 64 bits, for example while counting arrangements. It stores groups of four decimal digits and supports addition, multiplication, decimal conversion and division by a positive int with quotient and remainder. n and m count digit groups.
// Time: O(n+m) add, O(nm) multiply, O(n) scalar and conversion

struct Long {
    static const int base = 10000;
    vi num{0}; // Little-endian base-10000 digits.
    void trim() { while (sz(num) > 1 && !num.back()) num.pop_back(); }
};
Long operator+(const Long &a, const Long &b) {
    Long res;
    res.num.resize(max(sz(a.num), sz(b.num)));
    int carry = 0;
    fi(0, sz(res.num) - 1) {
        if (i < sz(a.num)) carry += a.num[i];
        if (i < sz(b.num)) carry += b.num[i];
        res.num[i] = carry % Long::base; carry /= Long::base;
    }
    if (carry) res.num.pb(carry);
    return res;
}
Long operator*(const Long &a, int b) {
    Long res = a;
    ll carry = 0;
    fx(res.num) {
        carry += (ll)x * b; x = carry % Long::base; carry /= Long::base;
    }
    while (carry) { res.num.pb(carry % Long::base); carry /= Long::base; }
    res.trim();
    return res;
}
Long operator*(const Long &a, const Long &b) {
    Long res;
    res.num.resize(sz(a.num) + sz(b.num));
    fi(0, sz(a.num) - 1) {
        int carry = 0;
        fj(0, sz(b.num) - 1) {
            int v = res.num[i+j] + a.num[i] * b.num[j] + carry;
            res.num[i+j] = v % Long::base; carry = v / Long::base;
        }
        res.num[i + sz(b.num)] = carry;
    }
    res.trim();
    return res;
}
pair<Long, int> operator/(const Long &a, int b) {
    Long res = a;
    ll rem = 0;
    fdi(sz(a.num) - 1, 0) {
        rem = rem * Long::base + a.num[i];
        res.num[i] = rem / b; rem %= b;
    }
    res.trim();
    return {res, rem};
}
Long str_to_Long(const string &s) {
    Long res;
    res.num.clear();
    for (int j = sz(s); j > 0; j -= 4) {
        int l = max(0, j - 4);
        res.num.pb(stoi(s.substr(l, j - l)));
    }
    res.trim();
    return res;
}
Long int_to_Long(int x) { return str_to_Long(to_string(x)); }
void print(const Long &a) {
    cout << a.num.back();
    char old = cout.fill('0');
    fdi(sz(a.num) - 2, 0) cout << setw(4) << a.num[i];
    cout.fill(old); cout << ln;
}

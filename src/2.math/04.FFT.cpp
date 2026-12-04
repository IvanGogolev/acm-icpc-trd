// Title: FFT convolution
// Task: Given two integer arrays, compute c[k] = sum of a[i]*b[j] over i+j=k. If the arrays count items of each weight, c[k] counts ways to pick one item from each group with total weight k. Coefficients must fit int and round reliably in double. Trailing zeros are removed.
// Time: O(N log N), N the padded length

using cd = complex<double>;
const double PI = acos(-1);
void fft(vector<cd> &a, bool invert) {
    int n = sz(a);

    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;

        if (i < j) swap(a[i], a[j]);
    }

    for (int len = 2; len <= n; len <<= 1) {
        double ang = 2 * PI / len * (invert ? -1 : 1);
        cd wlen(cos(ang), sin(ang));
        for (int i = 0; i < n; i += len) {
            cd w(1);
            fj(0, len / 2 - 1) {
                cd u = a[i+j], v = a[i+j+len/2] * w;
                a[i+j] = u + v;
                a[i+j+len/2] = u - v;
                w *= wlen;
            }
        }
    }

    if (invert) {
        for (cd &x : a) x /= n;
    }
}
vi multiply(const vi &a, const vi &b) {
    if (a.empty() || b.empty()) return {};
    vector<cd> fa(All(a)), fb(All(b));
    int n = 1;
    while (n < sz(a) + sz(b) - 1) {
        n <<= 1;
    }
    fa.resize(n);
    fb.resize(n);

    fft(fa, false);
    fft(fb, false);
    fi(0, n - 1) fa[i] *= fb[i];
    fft(fa, true);

    vi result(n);
    fi(0, n - 1) result[i] = round(fa[i].real());
    while (!result.empty() && result.back() == 0) result.pop_back();
    return result;
}

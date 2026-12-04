// Title: XOR and AND convolution
// Task: Suppose a[i] and b[j] count objects with bitmasks i and j. Compute how many pairs give each result k under XOR or AND by summing a[i]*b[j] for matching masks. Use arrays of the same power-of-two length, transform both, multiply pointwise and invert.
// Time: O(N log N)

vll FWHT(vll P, bool inverse) {
    for (int len = 1; 2 * len <= sz(P); len <<= 1) {
        for (int i = 0; i < sz(P); i += 2 * len) {
            fj(0, len - 1) {
                ll u = P[i + j];
                ll v = P[i + len + j];
                P[i + j] = u + v;
                P[i + len + j] = u - v;
            }
        }
    }

    if (inverse) {
        fi(0, sz(P) - 1) P[i] = P[i] / sz(P);
    }

    return P;
}

// AND convolution: upper-subset sums (inverse subtracts), O(n log n).
void and_transform(vll &a, bool inverse) {
    for (int bit = 1; bit < sz(a); bit *= 2) {
        fi(0, sz(a) - 1) {
            if (!(i & bit)) a[i] += inverse ? -a[i | bit] : a[i | bit];
        }
    }
}

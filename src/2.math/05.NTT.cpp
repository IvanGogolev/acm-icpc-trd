// Title: Number-theoretic transform
// Task: Multiply two coefficient arrays modulo 998244353. Entry k of the product is the sum of a[i]*b[j] for i+j=k, computed exactly modulo the prime. Use residues in [0,998244353) and an output length at most 2^23. For this prime, copy the code through multiply().
// Time: O(N log N) for padded length N

int MOD = 998244353, G = 3;
int power(int x, int p) {
    int ans = 1;
    while (p) {
        if (p & 1) ans = (ll)ans * x % MOD;
        x = (ll)x * x % MOD;
        p >>= 1;
    }
    return ans;
}
void ntt(vi &a, bool inv) {
    int n = sz(a);
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len *= 2) {
        int root = power(G, (MOD - 1) / len);
        if (inv) root = power(root, MOD - 2);
        for (int i = 0; i < n; i += len) {
            int w = 1;
            fj(0, len / 2 - 1) {
                int u = a[i + j], v = (ll)a[i + j + len / 2] * w % MOD;
                a[i + j] = (u + v) % MOD;
                a[i + j + len / 2] = (u - v + MOD) % MOD;
                w = (ll)w * root % MOD;
            }
        }
    }
    if (inv) {
        int k = power(n, MOD - 2);
        fx(a) x = (ll)x * k % MOD;
    }
}
vi multiply(vi a, vi b) {
    if (a.empty() || b.empty()) return {};
    int len = sz(a) + sz(b) - 1, n = 1;

    while (n < len) n *= 2;
    ass((MOD - 1) % n == 0);
    a.resize(n); b.resize(n);
    ntt(a, false); ntt(b, false);
    fi(0, n - 1) a[i] = (ll)a[i] * b[i] % MOD;
    ntt(a, true);
    a.resize(len);
    return a;
}

// Optional: choose a prime p = k*2^lg+1 and primitive generator.
// Test C candidates and G generators: O(C log p + sqrt(p) + G log^2 p).
// Uses is_prime and pow_mod from Miller-Rabin. Keep p < 2^30.
pii ntt_parameters(int lg) { // 1 <= lg <= 29
    ll step = 1LL << lg;
    for (ll p = step + 1; p < (1LL << 30); p += step) {
        if (!is_prime(p)) continue;
        vi factors;
        int d = p - 1;
        for (int q = 2; (ll)q * q <= d; q++) {
            if (d % q == 0) {
                factors.pb(q);
                while (d % q == 0) d /= q;
            }
        }
        if (d > 1) factors.pb(d);
        for (int g = 2; g < p; g++) {
            bool ok = true;
            fx(factors) {
                if (pow_mod(g, (p - 1) / x, p) == 1) ok = false;
            }
            if (ok) return {p, g};
        }
    }
    return {-1, -1};
}

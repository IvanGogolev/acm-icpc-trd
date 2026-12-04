// Title: Miller-Rabin primality test
// Task: Given a signed 64-bit integer n, decide whether its only positive divisors are 1 and n. The seven fixed bases in this listing make the answer deterministic throughout that range, so the test also works for large n where trial division is slow.
// Time: O(log n) word operations

ll mult_mod(ll a, ll b, ll n) {
    return (__int128)a * b % n;
}
ll pow_mod(ll a, ll p, ll n) {
    ll res = 1;
    while (p) {
        if (p & 1) res = mult_mod(res, a, n);
        a = mult_mod(a, a, n);
        p >>= 1;
    }
    return res;
}
bool is_prime(ll n) {
    if (n < 2 || n % 2 == 0) return n == 2;
    ll d = n - 1;
    while (d % 2 == 0) d /= 2;
    for (ll a : {2, 325, 9375, 28178, 450775, 9780504, 1795265022}) {
        if (a % n == 0) continue;
        ll x = pow_mod(a % n, d, n);
        if (x == 1) continue;
        for (ll p = d; p < n - 1 && x != n - 1; p *= 2) {
            x = mult_mod(x, x, n);
        }
        if (x != n - 1) return false;
    }
    return true;
}

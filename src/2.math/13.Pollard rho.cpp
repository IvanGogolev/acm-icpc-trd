// Title: Pollard rho factorization
// Task: Split a positive signed 64-bit integer into prime factors, including repetitions. Append the factors to out in arbitrary order. For example, 12 contributes 2, 2 and 3. This is useful when trial division up to the square root is too slow.
// Time: Heuristically O(sqrt(p)) modular steps to find a factor, where p is the smallest prime factor

// Uses mult_mod and is_prime from Miller-Rabin.
ll rho(ll n) { // Composite n.
    if (n % 2 == 0) return 2;
    uniform_int_distribution<ll> pick(1, n - 1);
    while (true) {
        ll x = pick(rnd), y = x, c = pick(rnd), g = 1;
        auto step = [&](ll v) -> ll {
            return ((__int128)mult_mod(v, v, n) + c) % n;
        };
        while (g == 1) {
            x = step(x); y = step(step(y));
            g = gcd(abs(x - y), n);
        }
        if (g < n) return g;
    }
}
void factor(ll n, vll &out) {
    if (n == 1) return;
    if (is_prime(n)) { out.pb(n); return; }
    ll p = rho(n);
    factor(p, out);
    factor(n / p, out);
}

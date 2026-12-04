// Title: Chinese remainder theorem
// Task: Find all integers with remainder a modulo m and b modulo n, even when the moduli share factors. Return the least nonnegative solution and its repeat period, or empty if none exists. For example, remainders 1 mod 4 and 3 mod 6 give 9 mod 12. Normalize residues and keep the period within ll.
// Time: O(log min(m,n))

// Requires egcd from Extended Euclid.
optional<pll> crt(ll a, ll m, ll b, ll n) {
    ll x, y, g = egcd(m, n, x, y);
    if ((b - a) % g) return {};
    ll q = n / g, period = m * q;
    ll k = (__int128)((b - a) / g) * x % q;
    if (k < 0) k += q;
    return pll{a + m * k, period};
}

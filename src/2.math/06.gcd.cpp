// Title: Extended Euclid
// Task: Find integers x and y such that a*x+b*y equals gcd(a,b). This also solves equations with a specified right-hand side c. For example, 6x+10y=8 has a solution because 2 divides 8. The wrapper accepts signed coefficients and returns one integer pair if possible.
// Time: O(log(max(abs(a),abs(b))+2))

ll egcd(ll a, ll b, ll &x, ll &y) {
    if (!b) {
        x = 1; y = 0;
        return a;
    }
    ll u, v, g = egcd(b, a % b, u, v);
    x = v;
    y = u - a / b * v;
    return g;
}
bool find_any_solution(ll a, ll b, ll c, ll &x, ll &y, ll &g) {
    g = egcd(abs(a), abs(b), x, y);
    if (!g) { x = y = 0; return c == 0; }
    if (c % g) return false;
    x *= c / g; y *= c / g;
    if (a < 0) x = -x;
    if (b < 0) y = -y;
    return true;
}

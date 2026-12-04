// Title: Discrete logarithms and roots
// Task: Given nonzero residues a,b modulo prime p, find the first exponent x >= 0 for which a^x equals b modulo p. Return -1 if no exponent works. The root variant finds one y with y^k equal to b modulo p. Supply a primitive root g, whose powers generate every nonzero residue.
// Time: Expected O(sqrt(p)) time and space

// Prime p, 0 < a,b < p. Uses pow_mod from Miller-Rabin.
int discrete_log(int a, int b, int p) {
    int step = (int)sqrt(p) + 1;
    unordered_map<int, int> baby;
    ll v = 1;
    fi(0, step - 1) {
        baby.emplace(v, i); // Keep the smallest exponent.
        v = v * a % p;
    }
    ll jump = pow_mod(v, p - 2, p);
    v = b;
    fi(0, step) {
        auto it = baby.find(v);
        if (it != baby.end()) return (ll)i * step + it->second;
        v = v * jump % p;
    }
    return -1;
}
// One kth root of b mod prime p, k > 0, g a primitive root.
// Solve k*t = log_g(b) mod (p-1) by Extended Euclid. Same time as above.
int discrete_root(int b, int k, int p, int g) {
    if (!b) return 0;
    int v = discrete_log(g, b, p);
    ll x, y, d = egcd(k, p - 1, x, y);
    if (v % d) return -1;
    ll period = (p - 1) / d;
    ll t = (x * (v / d) % period + period) % period;
    return pow_mod(g, t, p);
}

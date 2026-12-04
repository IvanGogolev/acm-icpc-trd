// Title: Burnside's lemma
// Task: Count circular arrangements of n beads with q independent color choices. Necklaces identify rotations. Bracelets also identify reflections. For any finite symmetry group, the number of orbits is the average number of objects fixed by one symmetry. A permutation with c cycles fixes q^c colorings.
// Time: O(n log n + log mod), O(log n + log mod) stack

// Uses Modular arithmetic. Requires 1 <= n < mod (odd prime).
int bead_orbits(int n, int q, bool reflections) {
    q %= mod;
    int sum = 0;
    fi(0, n - 1) sum = add(sum, pown(q, gcd(n, i)));
    if (!reflections) return mult(sum, obr(n));
    if (n % 2) {
        sum = add(sum, mult(n, pown(q, n / 2 + 1)));
    } else {
        int edge = pown(q, n / 2); // axes through opposite gaps
        int vertex = mult(edge, q); // axes through opposite beads
        sum = add(sum, mult(n / 2, add(edge, vertex)));
    }
    return mult(sum, obr(add(n, n)));
}

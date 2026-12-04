// Title: Modular arithmetic
// Task: When a problem asks for the remainder modulo a prime p, keep each number in [0,p). Use add, mult and pown for sums, products and nonnegative powers. To divide by a nonzero b modulo p, multiply by obr(b), the residue whose product with b is 1.
// Time: O(1) add/multiply, O(log e) power, O(log p) inverse

#define mod 1'000'000'007
int add(int a, int b) { return (a + b) % mod; }
int mult(int a, int b) { return (ll)a * b % mod; }
int pown(int a, ll n) {
    if (n == 0) return 1;
    if (n % 2 == 0) {
        int x = pown(a, n / 2);
        return mult(x, x);
    }
    return mult(a, pown(a, n - 1));
}
int obr(int a) { return pown(a, mod - 2); }

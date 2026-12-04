// Title: Counting labeled trees (Pruefer)
// Task: Each tree on n labeled vertices has a unique Pruefer sequence of length n-2. Vertex v occurs degree[v]-1 times. Thus there are n^(n-2) trees in total and (n-2)! / product((degree[v]-1)!) with prescribed degrees. The function counts the latter modulo the prime in Modular arithmetic.
// Time: O(n + log mod)

int trees_with_degrees(const vi &deg) { // 1 <= n < mod
    int n = sz(deg);
    if (n == 1) return deg[0] == 0;
    if (*min_element(All(deg)) < 1) return 0;
    if (accumulate(All(deg), 0LL) != 2LL * n - 2) return 0;
    int num = 1, den = 1;
    fx(deg) {
        fi(2, x - 1) den = mult(den, i);
    }
    fi(2, n - 2) num = mult(num, i);
    return mult(num, obr(den));
}

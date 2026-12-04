// Title: Gaussian elimination
// Task: Solve n simultaneous linear equations in m unknowns, n > 0. Each input row contains the coefficients followed by the right-hand side. Return 0 for no solution, 1 for a unique solution and 2 for multiple solutions. When solvable, ans holds one solution. The bitset version works modulo 2.
// Time: O(n m min(n,m)) over the reals

int gauss(vector<vd> a, vd &ans) {
    const ld eps = 1e-9L;
    int n = sz(a), m = sz(a[0]) - 1, row = 0;
    vi where(m, -1);
    fi(0, m - 1) {
        if (row == n) break;
        int sel = row;
        fj(row + 1, n - 1) {
            if (abs(a[j][i]) > abs(a[sel][i])) sel = j;
        }
        if (abs(a[sel][i]) < eps) continue;
        swap(a[sel], a[row]);
        where[i] = row;
        fj(0, n - 1) {
            if (j != row) {
                ld c = a[j][i] / a[row][i];
                fo(i, m) a[j][o] -= a[row][o] * c;
            }
        }
        row++;
    }
    ans.assign(m, 0);
    fi(0, m - 1) {
        if (where[i] != -1) ans[i] = a[where[i]][m] / a[where[i]][i];
    }
    fi(row, n - 1) {
        if (abs(a[i][m]) > eps) return 0;
    }
    return row == m ? 1 : 2;
}
// Solve over GF(2) with m unknowns, RHS in bit m, N > m.
// O(n*m + n*rank*ceil(N/word_bits)) word operations.
template<size_t N>
int gauss(vector<bitset<N>> a, int m, bitset<N> &ans) {
    int n = sz(a), row = 0;
    vi where(m, -1);
    fi(0, m - 1) {
        int sel = row;
        while (sel < n && !a[sel][i]) sel++;
        if (sel == n) continue;
        swap(a[row], a[sel]); where[i] = row;
        fj(0, n - 1) {
            if (j != row && a[j][i]) a[j] ^= a[row];
        }
        row++;
    }
    ans.reset();
    fi(0, m - 1) {
        if (where[i] != -1) ans[i] = a[where[i]][m];
    }
    fi(row, n - 1) {
        if (a[i][m]) return 0;
    }
    return row == m ? 1 : 2;
}

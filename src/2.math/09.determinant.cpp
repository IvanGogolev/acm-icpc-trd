// Title: Determinant
// Task: Given a square matrix of real numbers, compute its determinant. A zero determinant means the rows are linearly dependent, so the matrix has no inverse. The code swaps rows to choose a large pivot and treats very small pivots as zero.
// Time: O(n^3)

ld determinant(vector<vd> a) {
    int n = sz(a);
    ld det = 1;
    fi(0, n - 1) {
        int k = i;
        fj(i + 1, n - 1) {
            if (abs(a[j][i]) > abs(a[k][i])) k = j;
        }
        if (abs(a[k][i]) < 1e-12L) return 0;
        swap(a[i], a[k]);
        det *= (k == i ? 1 : -1) * a[i][i];
        fj(i + 1, n - 1) {
            ld c = a[j][i] / a[i][i];
            fo(i + 1, n - 1) a[j][o] -= c * a[i][o];
        }
    }
    return det;
}

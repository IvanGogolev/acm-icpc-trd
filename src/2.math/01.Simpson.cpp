// Title: Composite Simpson rule
// Task: Estimate the signed area under y=f(x) on [a,b] when you can evaluate f but have no convenient antiderivative. Choose a positive even n. The rule fits a parabola across each pair of equal subintervals. For smooth f, doubling n reduces the leading error by a factor of 16.
// Time: O(n) evaluations

template<class F>
ld simpson(ld a, ld b, int n, F fun) {
    ass(n > 0 && n % 2 == 0);
    ld h = (b - a) / n;
    ld sum = fun(a) + fun(b);
    fi(1, n - 1) sum += (i % 2 ? 4 : 2) * fun(a + h * i);
    return sum * h / 3;
}

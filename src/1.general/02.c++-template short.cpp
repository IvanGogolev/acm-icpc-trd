// Title: Short C++17 template

#include <bits/stdc++.h>
using namespace std;
#define ln '\n'
#define All(x) (x).begin(), (x).end()
#define Allr(x) (x).rbegin(), (x).rend()
#define Allf(x) x.begin() + 1, x.end()
#define fi(a, b) for (auto i = (a); i <= (b); i++)
#define fj(a, b) for (auto j = (a); j <= (b); j++)
#define fo(a, b) for (auto o = (a); o <= (b); o++)
#define fdi(a, b) for (auto i = (a); i >= (b); i--)
#define fdj(a, b) for (auto j = (a); j >= (b); j--)
#define fdo(a, b) for (auto o = (a); o >= (b); o--)
#define fx(A) for (auto &x : (A))
#define fy(A) for (auto &y : (A))
#define fz(A) for (auto &z : (A))
#define pb push_back
#define mp make_pair
#define sz(x) (int)x.size()

#ifdef _DEBUG
#define LOCAL
#endif
typedef long long ll;
#ifdef LOCAL
#define dbg(x) {cerr << __LINE__ << "\t" << #x << ": " << (x) << endl;}
#else
#define dbg(x) {}
#endif

void solve() {
}

double START_TIME = (double)clock();

void exit() {
#ifdef LOCAL
    double seconds = (clock() - START_TIME) / CLOCKS_PER_SEC;
        cerr << "TIME: " << fixed << setprecision(5) << seconds << ln;
#endif
    exit(0);
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cout << setprecision(20);
    #ifdef LOCAL
        freopen("input.txt", "r", stdin);
        freopen("output.txt", "w", stdout);
    #endif
    solve();
    exit();
    return 0;
}

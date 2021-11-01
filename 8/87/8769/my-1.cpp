#include <bits/stdc++.h>

using namespace std;

typedef double f64;
typedef unsigned long long u64;

vector<map<u64, f64>> f;
f64 dp(int n, u64 k, f64 p) {
    if (k == 0) return 0;
    if (k == (1ull << n)) return 1;
    if (f[n].count(k)) return f[n][k];
    u64 kn = 1ull << (n - 1);
    f64 p1 = dp(n - 1, k & kn - 1, p);
    f64 p2 = dp(n - 1, k & kn, p);
    f64 fnk = p1 * p2 + p1 * (1 - p2) * p + (1 - p1) * p2 * p;
    f[n][k] = fnk;
    return fnk;
}

int main() {
    int T;
    for (scanf("%d", &T); T --; printf("%.6lf\n", [] () {
        u64 n, k, ki;
        f64 p, pi, ans = 1;
        scanf("%llu%llu%lf", &n, &k, &p), k --;
        if (p < 0.5) p = 1 - p, k = (1ull << n) - 1 - k;
        if (p == 0.5) return 1.0 / (1ull << n);
        if (p == 1) return k == 1 ? 1.0 : 0.0;
        f.clear(), f.resize(n + 1);
        for (int i = n - 1; i >= 0; i --) {
            k -= ki = min(k, 1ull << i);
            pi = dp(i, ki, p);
            ans *= pi * (1 - p) + (1 - pi) * p;
        }
        return ans;
    } ()));
    return 0;
}
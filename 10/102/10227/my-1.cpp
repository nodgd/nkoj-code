#include <bits/stdc++.h>

using namespace std;

typedef double f64;

const int MAX_N = 2000 + 5;

int N, M;
f64 f[MAX_N], g[MAX_N], p[MAX_N], ans;

f64 power(f64 a, int b) {
    f64 c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c *= a;
        a *= a;
    }
    return c;
}

int main() {
    scanf("%d%d%lf", &N, &M, &p[1]);
    if (p[1] == 0) {
        printf("0\n");
        return 0;
    }
    p[0] = 1;
    for (int i = 2; i <= M + 1; i ++) {
        p[i] = p[i - 1] * p[1];
    }
    f64 q = 1.0 / (1 - p[1]), F;
    for (int len = 0; len < M; len ++) {
        f[0] = 1, g[0] = 1;
        for (int i = 1; i <= M + 1; i ++) {
            f[i] = g[i - 1];
            if (i - len - 2 >= 0) {
                f[i] -= g[i - len - 2] * p[len + 1];
            }
            if (i <= M) f[i] = f[i] * (1 - p[1]);
            g[i] = g[i - 1] * p[1] + f[i];
        }
        ans += 1 - power(f[M + 1], N);
    }
    printf("%.15lf\n", ans);
    return 0;
}
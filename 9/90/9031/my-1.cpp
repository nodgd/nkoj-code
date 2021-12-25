#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 5000 + 5;
const int P = 1e9 + 7;

int N, X;
i64 f[2][MAX_N][2];
i64 g[2][MAX_N][2];

int main() {
    scanf("%d%d", &N, &X);
    f[0][0][0] = 1;
    for (int i = 0; i < N; i ++) {
        auto ff = f[~i & 1], gg = g[~ i & 1];
        int jl = max(0, X - N + i), jr = min(i, X);
        for (int j = jl; j <= jr; j ++) {
            i64 &f0 = f[i & 1][j][0] %= P;
            i64 &g0 = g[i & 1][j][0] %= P;
            ff[j + 1][0] += f0 * (j + 1);
            gg[j + 1][0] += g0 * (j + 1);
            ff[j + 0][1] += f0;
            gg[j + 0][1] += g0;
            ff[j + 0][0] += f0 * (i - j);
            gg[j + 0][0] += g0 * (i - j);
            i64 &f1 = f[i & 1][j][1] %= P;
            i64 &g1 = g[i & 1][j][1] %= P;
            ff[j + 1][1] += f1 * j;
            gg[j + 1][1] += g1 * j;
            ff[j + 1][0] += f1;
            gg[j + 1][0] += g1 + f1;
            ff[j + 0][1] += f1 * (i - j + 1);
            gg[j + 0][1] += g1 * (i - j + 1);
            f0 = g0 = f1 = g1 = 0;
        }
    }
    int ans = (g[N & 1][X][0] + g[N & 1][X][1]) % P;
    printf("%d\n", ans);
    return 0;
}
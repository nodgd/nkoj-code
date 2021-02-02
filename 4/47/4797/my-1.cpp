#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 20 + 5;
const int MAX_2N = 1 << 20 | 5;
const int P = 1000000007;

int N, e[MAX_N][MAX_N];
int g[MAX_2N], f[MAX_2N];

int main() {
    scanf("%d", &N);
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < N; j ++) {
            scanf("%d", &e[i][j]);
            e[i][j] = (e[i][j] + 1) % P;
        }
    }
    g[0] = 1;
    for (int s = 1, i = 0; s < 1 << N; s ++) {
        i += 1 << i + 1 <= s;
        g[s] = g[s ^ 1 << i];
        for (int j = 0; j < N; j ++) {
            if (s >> j & 1) {
                g[s] = 1ll * g[s] * e[i][j] % P;
            }
        }
        for (int t = s - 1 & s; t << 1 >= s; t = t - 1 & s) {
            f[s] = (f[s] + 1ll * f[t] * g[s - t]) % P;
        }
        f[s] = (g[s] - f[s] + P) % P;
    }
    printf("%d\n", f[(1 << N) - 1]);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
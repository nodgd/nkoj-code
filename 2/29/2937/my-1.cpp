#include <bits/stdc++.h>

using namespace std;

int T, N, K, P, K2;
int f[10000 + 5], a[55 + 5];
int g[55 + 5][10 + 5][1100 + 5];

int main() {
    scanf("%d", &T);
    while (T --) {
        scanf("%d%d%d", &N, &K, &P);
        K2 = K * (K + 1) >> 1;
        a[0] = P - 1;
        for (int i = 1; i <= K; i ++) {
            for (int j = i * (i + 1) >> 1; j >= i; j --) {
                a[j] -= a[j - i];
                a[j] += a[j] < 0 ? P : 0;
            }
        }

        int m = K2 * K;
        g[0][0][m] = 1;
        g[0][1][m] = 1;
        f[0] = K == 1;
        for (int i = 1; i < K2; i ++) {
            for (int j = 0; j <= K && j <= (i << 1 | 1); j ++) {
                int si = min(i * (i + 1) >> 1, i * j - (j * (j - 1) >> 1));
                for (int s = m - si; s <= m + si; s ++) {
                    g[i][j][s] = (
                        g[i - 1][j][s] +
                        (j >= 1 ? g[i - 1][j - 1][s + i] : 0) +
                        (j >= 1 ? g[i - 1][j - 1][s - i] : 0) +
                        (j >= 2 ? g[i - 1][j - 2][s] : 0)
                    ) % P;
                }
            }
            f[i] = g[i][K][m];
        }
        for (int i = K2; i <= N; i ++) {
            for (int j = 1; j <= K2; j ++) {
                f[i] = (f[i] + f[i - j] * a[j]) % P;
            }
        }
        printf("%d\n", f[N]);

        memset(f, 0, sizeof(f));
        memset(a, 0, sizeof(a));
        memset(g, 0, sizeof(g));
    }
    return 0;
}
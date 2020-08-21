#include <bits/stdc++.h>

using namespace std;

const int INF32 = 1e9;

int n, m, ans;
int a[55][55], g[55][55][2];
int f[2][55][5005];

int main() {
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= m; j ++) {
            scanf("%d", &a[i][j]);
        }
    }
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= m; j ++) {
            int x = a[i][j];
            if (i == 1 && j == 1) {
                g[i][j][0] = x;
                g[i][j][1] = x;
                f[i & 1][j][x] = x * x;
            } else {
                g[i][j][0] = min(i == 1 ? INF32 : g[i - 1][j][0], j == 1 ? INF32 : g[i][j - 1][0]) + x;
                g[i][j][1] = max(i == 1 ? 0 : g[i - 1][j][1], j == 1 ? 0 : g[i][j - 1][1]) + x;
                int s0 = g[i][j][0], s1 = g[i][j][1];
                for (int s = s0; s <= s1; s ++) {
                    int t = INF32;
                    if (i > 1 && g[i - 1][j][0] <= s - x && s - x <= g[i - 1][j][1]) {
                        t = min(t, f[~i & 1][j][s - x] + x * x);
                    }
                    if (j > 1 && g[i][j - 1][0] <= s - x && s - x <= g[i][j - 1][1]) {
                        t = min(t, f[i & 1][j - 1][s - x] + x * x);
                    }
                    f[i & 1][j][s] = t;
                }
            }
        }
    }
    ans = INF32;
    for (int s = g[n][m][0]; s <= g[n][m][1]; s ++) {
        ans = min(1ll * ans, f[n & 1][m][s] * (n + m - 1ll) - s * s);
    }
    printf("%d\n", ans);
    return 0;
}
#include <bits/stdc++.h>

using namespace std;

const int INF32 = 2e7;

int n, m, ans;
int a[55][55];
int f[55][55][5005];

int main() {
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= m; j ++) {
            scanf("%d", &a[i][j]);
        }
    }
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= m; j ++) {
            for (int s = 0; s <= 5000; s ++) {
                f[i][j][s] = INF32;
            }
            int x = a[i][j];
            if (i == 1 && j == 1) {
                f[i][j][x] = x * x;
            } else {
                for (int s = x; s <= 5000; s ++) {
                    if (i > 1) f[i][j][s] = min(f[i][j][s], f[i - 1][j][s - x] + x * x);
                    if (j > 1) f[i][j][s] = min(f[i][j][s], f[i][j - 1][s - x] + x * x);
                }
            }
        }
    }
    ans = INF32;
    for (int s = 0; s <= 5000; s ++) {
        ans = min(1ll * ans, f[n][m][s] * (n + m - 1ll) - s * s);
    }
    printf("%d\n", ans);
    return 0;
}
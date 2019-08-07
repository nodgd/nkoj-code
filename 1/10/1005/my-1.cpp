#include <cstdio>

const int MAX_F = 100 + 5;
const int MAX_V = 100 + 5;
const int INF = 999999999;

int F, V;
int a[MAX_F][MAX_V];
int f[MAX_F][MAX_V];

int main() {
    scanf("%d%d", &F, &V);
    for (int i = 1; i <= F; i ++) {
        for (int j = 1; j <= V; j ++) {
            scanf("%d", &a[i][j]);
        }
    }
    for (int j = 1; j <= V; j ++) {
        f[1][j] = a[1][j];
    }
    for (int i = 2; i <= F; i ++) {
        for (int j = i; j <= V; j ++) {
            for (int jj = i - 1; jj < j; jj ++) {
                if (f[i][j] < f[i - 1][jj] + a[i][j]) {
                    f[i][j] = f[i - 1][jj] + a[i][j];
                }
            }
        }
    }
    int ans = -INF;
    for (int j = F; j <= V; j ++) {
        if (ans < f[F][j]) {
            ans = f[F][j];
        }
    }
    printf("%d\n", ans);
    return 0;
}
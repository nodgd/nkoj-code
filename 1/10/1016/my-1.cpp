#include <cstdio>

const int MAX_M = 100 + 5;
const int MAX_N = 500 + 5;
const int INF = 1999999999;

int M, N;
int a[MAX_M][MAX_N];
int f[MAX_M][MAX_N];

int main() {
    scanf("%d%d", &M, &N);
    for (int i = 1; i <= M; i ++) {
        for (int j = 1; j <= N; j ++) {
            scanf("%d", &a[i][j]);
        }
    }
    for (int i = 1; i <= M; i ++) {
        for (int j = 1; j <= N; j ++) {
            f[i][j] = f[i - 1][j] + a[i][j];
        }
        for (int j = 2; j <= N; j ++) {
            int tmp = f[i][j - 1] + a[i][j];
            if (f[i][j] > tmp) {
                f[i][j] = tmp;
            }
        }
        for (int j = N - 1; j >= 1; j --) {
            int tmp = f[i][j + 1] + a[i][j];
            if (f[i][j] > tmp) {
                f[i][j] = tmp;
            }
        }
    }
    int ans = INF;
    for (int j = 1; j <= N; j ++) {
        if (ans > f[M][j]) {
            ans = f[M][j];
        }
    }
    printf("%d\n", ans);
    return 0;
}
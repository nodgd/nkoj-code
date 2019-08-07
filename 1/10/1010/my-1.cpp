#include <cstdio>

const int MAX_N = 100 + 5;
const int MAX_M = 200 + 5;

int N, M;
int a[MAX_M];
int f[MAX_N][MAX_M];

int main() {
    scanf("%d", &N);
    M = N * 2;
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= N; i ++) {
        a[i + N] = a[i];
    }
    for (int j = 2; j <= N; j ++) {
        for (int i = 1; i + j <= M; i ++) {
            for (int ii = i + 1; ii <= i + j - 1; ii ++) {
                int tmp = f[ii - i][i] + f[i + j - ii][ii];
                tmp += a[i] * a[ii] * a[i + j];
                if (f[j][i] < tmp) {
                    f[j][i] = tmp;
                }
            }
        }
    }
    int ans = 0;
    for (int i = 1; i <= N; i ++) {
        if (ans < f[N][i]) {
            ans = f[N][i];
        }
    }
    printf("%d\n", ans);
    return 0;
}
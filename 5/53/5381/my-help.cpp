#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 1000 + 5;
const i64 INF64 = 1e18;

int N, a[MAX_N];
int f[MAX_N][MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= i; j ++) {
            if (j < i && f[i - 1][j] > f[i - 1][j - 1] + 1ll * j * a[i]) {
                f[i][j] = f[i - 1][j];
                printf("0");
            } else {
                f[i][j] = f[i - 1][j - 1] + 1ll * j * a[i];
                printf("1");
            }
        }
        printf("\n");
        for (int j = 1; j <= i; j ++) {
            printf("    %d    %.6lf\n", f[i][j], (f[i][j] - f[i][j - 1]) * 1.0 / j);
        }
        for (int j = 1; j <= i; j ++) {
            printf("%d%c", f[i][j], j < i ? ' ' : '\n');
        }
    }
    return 0;
}
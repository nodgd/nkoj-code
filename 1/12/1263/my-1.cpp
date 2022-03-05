#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;
const int INF32 = 1e9;

int N;
int a[MAX_N][MAX_N];
int f[MAX_N][MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= i; j ++) {
            scanf("%d", &a[i][j]);
        }
    }
    for (int j = 1; j <= N; j ++) {
        f[N][j] = f[N][j - 1] + a[N][j];
        // f[N][j] = a[N][j];
    }
    f[N][N] = min(f[N][N], a[N][1] + a[N][N]);
    for (int j = N - 1; j >= 1; j --) {
        f[N][j] = min(f[N][j], f[N][j + 1] + a[N][j]);
    }
    for (int i = N - 1; i >= 1; i --) {
        for (int j = 1; j <= i; j ++) {
            f[i][j] = min(f[i + 1][j], (j > 1 ? f[i + 1][j - 1] : INF32)) + a[i][j];
        }
        f[i][i] = min(f[i][i], f[i + 1][1] + a[i][i]);
        for (int j = i - 1; j >= 1; j --) {
            f[i][j] = min(f[i][j], f[i][j + 1] + a[i][j]);
        }
        f[i][i] = min(f[i][i], f[i][1] + a[i][i]);
        for (int j = i - 1; j >= 1; j --) {
            f[i][j] = min(f[i][j], f[i][j + 1] + a[i][j]);
        }
        f[i][1] = min(f[i][1], f[i][i] + a[i][1]);
        for (int j = 2; j <= i; j ++) {
            f[i][j] = min(f[i][j], f[i][j - 1] + a[i][j]);
        }
        f[i][1] = min(f[i][1], f[i][i] + a[i][1]);
        for (int j = 2; j <= i; j ++) {
            f[i][j] = min(f[i][j], f[i][j - 1] + a[i][j]);
        }
    }
    printf("%d\n", f[1][1]);
    return 0;
}
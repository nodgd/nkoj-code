#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef double f64;

const int MAX_N = 70 + 5;

int N, M;
f64 a[MAX_N][MAX_N], f[MAX_N][MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            scanf("%lf", &a[i][j]);
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            for (int jj = 0; jj <= j; jj ++) {
                if (f[i][j] < f[i - 1][jj] + a[i][j - jj]) {
                    f[i][j] = f[i - 1][jj] + a[i][j - jj];
                }
            }
        }
    }
    printf("%.2lf\n", f[N][M]);
    return 0;
}
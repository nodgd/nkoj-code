#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200 + 5;

int N, P;
int f[MAX_N], g[MAX_N][MAX_N];
int h[MAX_N], c[MAX_N][MAX_N], p[MAX_N][MAX_N];

int main() {
    scanf("%d%d", &N, &P);
    for (int i = 0; i <= N; i ++) {
        h[i] = i <= 3 ? 1 : h[i - 1] * (i - 1ll) % P;
        c[i][0] = c[i][i] = 1;
        for (int j = 1; j < i; j ++) {
            c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
            c[i][j] -= c[i][j] >= P ? P : 0;
        }
        p[i][0] = 1;
        for (int j = 1; j <= N; j ++) {
            p[i][j] = 1ll * p[i][j - 1] * i % P;
        }
    }
    f[0] = 1;
    g[0][0] = 1;
    for (int i = 1; i <= N; i ++) {
        for (int k = 1; k <= i; k ++) {
            if (k == 2) {
                continue;
            }
            int tmp = 0;
            for (int j = 0; j <= i - k; j ++) {
                tmp = (tmp + 1ll * g[i - k][j] * p[k][j]) % P;
            }
            f[i] = (f[i] + 1ll * tmp * h[k] % P * c[i - 1][k - 1]) % P;
        }
        for (int j = 1; j <= i; j ++) {
            for (int k = 1; k <= i - j + 1; k ++) {
                g[i][j] = (g[i][j] + 1ll * f[k] * k % P * c[i - 1][k - 1] % P * g[i - k][j - 1]) % P;
            }
        }
    }
    printf("%d\n", f[N]);
    return 0;
}
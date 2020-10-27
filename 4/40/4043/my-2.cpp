#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;
const int P = 1000000007;

int N;
char op[MAX_N];
int c[MAX_N][MAX_N];
int siz[MAX_N], f[MAX_N][MAX_N];

int main() {
    scanf("%d%s", &N, op + 2);
    for (int i = N; i >= 1; i --) {
        siz[i] += 1;
        siz[i >> 1] += siz[i];
    }
    for (int i = 0; i <= N; i ++) {
        c[i][0] = c[i][i] = 1;
        for (int j = 1; j < i; j ++) {
            c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
            c[i][j] -= c[i][j] >= P ? P : 0;
        }
    }
    for (int j = 1; j <= N; j ++) {
        f[N + 1][j] = 1;
    }
    int ans = 0;
    for (int n = 1; n <= N; n ++) {
        for (int i = N; i >= 1; i --) {
            int *f0 = i << 1 <= N ? f[i << 1] : f[N + 1];
            int* f1 = (i << 1 | 1) <= N ? f[i << 1 | 1] : f[N + 1];
            int *fi = f[i];
            for (int j = 1; j <= n; j ++) {
                fi[j] = 1ll * f0[j] * f1[j] % P;
            }
            if (i > 1) {
                if (op[i] == '>') {
                    for (int j = 1, s = 0, t; j <= n; j ++) {
                        s += t = fi[j];
                        fi[j] = s -= s >= P ? P : 0;
                    }
                } else {
                    for (int j = n, s = 0, t; j >= 1; j --) {
                        s += t = fi[j];
                        fi[j] = s -= s >= P ? P : 0;
                    }
                }
            }
        }
        int res = 0;
        for (int j = 1; j <= n; j ++) {
            res += f[1][j];
            res -= res >= P ? P : 0;
        }
        ans = (1ll * res * c[N][n] - ans + P) % P;
    }
    printf("%d\n", ans);
    return 0;
}
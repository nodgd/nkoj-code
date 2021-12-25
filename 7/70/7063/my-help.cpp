#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;

int N = 100;
int f[MAX_N][MAX_N];
int M = 30;
int g[MAX_N];

int main() {
    freopen("my-help.out", "w", stdout);
    g[1] = 1;
    for (int i = 2; i <= M; i ++) {
        g[i] = g[i - 1] + g[i - 2];
    }
    for (int n = 1; n <= N; n ++) {
        for (int k = 1; k <= n; k ++) {
            if (n == 1) {
                f[n][k] = 0;
            } else if (k >= n - 1) {
                f[n][k] = 1;
            } else {
                int t = 1;
                for (int i = 1; i <= k && t; i ++) {
                    t &= f[n - i][min(n - i, i * 2)];
                }
                f[n][k] = !t;
            }
            printf("%d ", f[n][k]);
        }
        printf("    ::    ");

        if (n >= 2) {
            int t = n - 1, p = 0;
            for (int i = M; i >= 1; i --) {
                if (t >= g[i]) {
                    printf("%d ", g[i]);
                    t -= p = g[i];
                }
            }
            assert(f[n][p] == 1 && f[n][p - 1] == 0);
        }
        printf("\n");
    }
    return 0;
}
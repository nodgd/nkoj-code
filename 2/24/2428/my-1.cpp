#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 20 + 5;
const int MAX_T = 200 + 5;
const int INF32 = 999999999;

int N, T, ans;
char a[MAX_N];
int f[MAX_N][MAX_N][MAX_T];
int g[MAX_N][MAX_T];

int main() {
    while (true) {
        scanf("%s%d", a + 1, &T);
        if (T == -1) {
            break;
        }
        N = strlen(a + 1);
        for (int l = 1; l <= N; l ++) {
            int alr = 0;
            for (int r = l; r <= N; r ++) {
                for (int v = 0; v <= T + 1; v ++) {
                    f[l][r][v] = INF32;
                }
                alr = alr * 10 + a[r] - '0';
                alr = min(alr, T + 1);
                f[l][r][alr] = 0;
            }
        }
        for (int l = N - 1; l >= 1; l --) {
            for (int r = l + 1; r <= N; r ++) {
                for (int k = l; k < r; k ++) {
                    for (int v1 = 0; v1 <= T + 1; v1 ++) {
                        if (f[l][k][v1] < INF32) {
                            for (int v2 = 0; v2 <= T + 1 && v1 * v2 <= T; v2 ++) {
                                if (f[l][r][v1 * v2] > f[l][k][v1] + f[k + 1][r][v2] + 1) {
                                    f[l][r][v1 * v2] = f[l][k][v1] + f[k + 1][r][v2] + 1;
                                }
                            }
                        }
                    }
                }
            }
        }
        // for (int l = 1; l <= N; l ++) {
        //     for (int r = l; r <= N; r ++) {
        //         printf("l=%d,r=%d :: ", l, r);
        //         for (int v = 0; v <= T + 1; v ++) {
        //             if (f[l][r][v] < INF32) {
        //                 printf("[%d]=%d,", v, f[l][r][v]);
        //             }
        //         }
        //         printf("\n");
        //     }
        // }
        for (int i = 1; i <= N; i ++) {
            for (int v = 0; v <= T; v ++) {
                g[i][v] = f[1][i][v];
                for (int j = i - 1; j >= 1; j --) {
                    for (int v1 = 0; v1 <= v; v1 ++) {
                        if (g[i][v] > g[j][v1] + f[j + 1][i][v - v1] + 1) {
                            g[i][v] = g[j][v1] + f[j + 1][i][v - v1] + 1;
                        }
                    }
                }
            }
        }
        // for (int i = 1; i <= N; i ++) {
        //     printf("i=%d :: ");
        //     for (int v = 0; v <= T; v ++) {
        //         if (g[i][v] < INF32) {
        //             printf("[%d]=%d,", v, g[i][v]);
        //         }
        //     }
        //     printf("\n");
        // }
        ans = g[N][T] == INF32 ? -1 : g[N][T];
        printf("%d\n", ans);
    }
    return 0;
}
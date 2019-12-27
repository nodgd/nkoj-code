#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 15 + 5;
const int MAX_2N = 1 << 15 | 5;
const int INF32 = 999999999;

int N, M, T;
int d[MAX_N][MAX_N];
int f[MAX_2N][MAX_N];
int ft[MAX_2N];
int gc[MAX_2N], gt[MAX_2N];

int main() {
    scanf("%d%d%d", &N, &M, &T);
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < N; j ++) {
            scanf("%d", &d[i][j]);
        }
    }
    for (int k = 0; k < N; k ++) {
        for (int i = 0; i < N; i ++) {
            for (int j = 0; j < N; j ++) {
                if (d[i][j] > d[i][k] + d[k][j]) {
                    d[i][j] = d[i][k] + d[k][j];
                }
            }
        }
    }
    for (int s = 1; s < 1 << N; s ++) {
        ft[s] = INF32;
        for (int i = 0; i < N; i ++) {
            if (s >> i & 1) {
                if (s ^ 1 << i) {
                    f[s][i] = INF32;
                    for (int j = 0; j < N; j ++) {
                        if (i != j && s >> j & 1 && f[s][i] > f[s ^ 1 << i][j] + d[j][i]) {
                            f[s][i] = f[s ^ 1 << i][j] + d[j][i];
                        }
                    }
                } else {
                    f[s][i] = 0;
                }
                if (ft[s] > f[s][i]) {
                    ft[s] = f[s][i];
                }
            }
        }
    }
    for (int s = 1; s < 1 << N; s ++) {
        if (ft[s] <= T) {
            gc[s] = 0;
            gt[s] = ft[s];
        } else {
            gc[s] = N + 1;
            for (int r = s - 1 & s; r; r = r - 1 & s) {
                int c = gc[s ^ r];
                if (ft[r] + c * M <= T) {
                    int t = max(gt[s ^ r], ft[r] + c * M);
                    if (gc[s] > c + 1 || gc[s] == c + 1 && gt[s] > t) {
                        gc[s] = c + 1;
                        gt[s] = t;
                    }
                }
            }
        }
    }
    printf("%d\n", gc[(1 << N) - 1]);
    printf("%d\n", gt[(1 << N) - 1]);
    return 0;
}
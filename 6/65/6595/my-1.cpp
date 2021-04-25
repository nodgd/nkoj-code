#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 12 + 5;
const int MAX_2N = 1 << 12 | 5;
const int INF32 = 1e9;

int T, N, M;
int e[MAX_N][MAX_N];
int f[MAX_2N], g[MAX_2N][MAX_N];

inline void umin(int &a, int b) {
    a = a > b ? b : a;
}
int main() {
    scanf("%d", &T);
    for (; T --; ) {
        scanf("%d%d", &N, &M);
        for (int s = 1; s < 1 << N; s ++) {
            f[s] = s & s - 1 ? INF32 : 0;
        }
        for (int i = 0; i < N; i ++) {
            for (int j = 0; j < N; j ++) {
                e[i][j] = INF32;
            }
        }
        for (int i = 1, x, y, z; i <= M; i ++) {
            scanf("%d%d%d", &x, &y, &z), x --, y --;
            umin(f[1 << x | 1 << y], e[x][y] + z);
            umin(f[1 << y | 1 << x], e[y][x] + z);
            umin(e[x][y], z);
            umin(e[y][x], z);
        }
        for (int u = 1; u < N; u ++) {
            for (int s = 1; s < 1 << u; s ++) {
                for (int i = 0; i < u; i ++) {
                    if (s >> i & 1) {
                        if (s == 1 << i) {
                            g[s][i] = e[u][i];
                        } else {
                            int gsi = INF32;
                            for (int j = 0; j < u; j ++) {
                                if (i != j && (s >> j & 1)) {
                                    umin(gsi, g[s ^ 1 << i][j] + e[i][j]);
                                }
                            }
                            g[s][i] = gsi;
                            umin(f[s | 1 << u], gsi + e[i][u]);
                        }
                    }
                }
            }
        }
        for (int s = 1; s < 1 << N; s ++) {
            for (int t = s - 1 & s; t << 1 >= s; t = t - 1 & s) {
                if (f[t] < f[s]) {
                    for (int i = 0; i < N; i ++) {
                        if (t >> i & 1) {
                            umin(f[s], f[t] + f[s ^ t ^ 1 << i]);
                        }
                    }
                }   
            }
        }
        M = f[(1 << N) - 1];
        printf(M < INF32 ? "%d\n" : "Impossible\n", f[(1 << N) - 1]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
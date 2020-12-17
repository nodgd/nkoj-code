#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 15 + 5;
const int MAX_2N = 1 << 15 | 5;
const int INF32 = 1.1e9;

int N, M, E;
int e[MAX_N][MAX_N];
long long g[MAX_2N], f[MAX_2N][MAX_N], ans;

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        int x, y, z;
        scanf("%d%d%d", &x, &y, &z);
        x --, y --;
        e[x][y] = e[y][x] = z;
        E += z;
    }
    for (int s = 1; s < 1 << N; s ++) {
        g[s] = -INF32;
        for (int i = 0; i < N; i ++) {
            if (s == 1 << i) {
                g[s] = 0;
                break;
            } else if ((s >> i & 1) && g[s ^ 1 << i] >= 0) {
                int t = 0, c = 0;
                for (int j = 0; j < N; j ++) {
                    if (i != j && (s >> j & 1) && e[i][j]) {
                        t += e[i][j], c ++;
                    }
                }
                if (c) {
                    g[s] = g[s ^ 1 << i] + t;
                    break;
                }
            }
        }
    }
    for (int s = 0, s_all = (1 << N) - 1; s < 1 << N - 2; s ++) {
        int ss = s << 1 | 1;
        f[s][0] = g[ss];
        if (e[0][N - 1]) {
            ans = max(ans, f[s][0] + e[0][N - 1] + g[s_all - ss]);
        }
        for (int i = 1; i < N - 1; i ++) {
            if (ss >> i & 1) {
                int s_i = s ^ 1 << i - 1;
                long long fsi = e[i][0] ? e[i][0] + g[ss ^ 1] : -INF32;
                int x_tt = -1, x_j = -1, x_f = -1, x_e = -1, x_g = -1;
                for (int t = s_i; t; t = t - 1 & s_i) {
                    int tt = t << 1 | 1;
                    assert(ss - tt == (ss ^ tt));
                    for (int j = 0; j < N - 1; j ++) {
                        if ((tt >> j & 1) && e[i][j] && fsi > f[t][j] + e[i][j] + g[ss - tt]) {
                            fsi = max(fsi, f[t][j] + e[i][j] + g[ss - tt]);
                            x_tt = tt, x_j = j, x_f = f[t][j], x_e = e[i][j], x_g = g[ss - tt];
                        }
                    }
                }
                printf("fa[%04x][%d] %10d <- fb[%04x][%d]  %d + %d + %d\n", 
                    ss, i + 1, fsi, x_tt, x_j + 1, x_f, x_e, x_g);
                f[s][i] = fsi;
                if (e[i][N - 1] && ans < fsi + e[i][N - 1] + g[s_all - ss]) {
                    ans = max(ans, fsi + e[i][N - 1] + g[s_all - ss]);
                    printf("ans <- f[%04x][%d]  %d + %d + %d\n", ss, i + 1, fsi, e[i][N - 1], g[s_all - ss]);
                }
            }
        }
    }
    printf("E=%d, ans=%d\n", E, ans);
    printf("%d\n", E - ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
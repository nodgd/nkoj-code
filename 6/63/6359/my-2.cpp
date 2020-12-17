#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 15 + 5;
const int MAX_2N = 1 << 15 | 5;
const int INF32 = 1.1e9;

int N, M, E;
int e[MAX_N][MAX_N], g[MAX_2N];
int f1[MAX_2N][MAX_N], f2[MAX_2N][MAX_N], ans;

inline void umax(register int &a, register int b) {
    a = a < b ? b : a;
}
int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        int x, y, z;
        scanf("%d%d%d", &x, &y, &z);
        x --, y --;
        e[x][y] = e[y][x] = z;
    }
    for (int s = 1, i = 0; s < 1 << N; s ++) {
        i += 1 << i + 1 <= s;
        g[s] = g[s ^ 1 << i];
        for (int j = 0; j < i; j ++) {
            if (s >> j & 1) {
                g[s] += e[i][j];
            }
        }
    }
    for (int s = 0; s < 1 << N - 2; s ++) {
        int ss = s << 1 | 1;
        for (int i = 0; i < N - 1; i ++) {
            if (ss >> i & 1) {
                register int fsi = f1[s][i];
                register int t_ = (1 << N - 2) - 1 - s, t = t_;
                do {
                    umax(f2[s | t][i], fsi + g[t << 1 | 1 << i]);
                } while ((t = t - 1 & t_) != t_);
                fsi = f2[s][i];
                for (register int j = 1; j < N - 1; j ++) {
                    if ((~ss >> j & 1) && e[i][j]) {
                        umax(f1[s | 1 << j - 1][j], fsi + e[i][j]);
                    }
                }
                if (e[i][N - 1]) {
                    umax(ans, fsi + e[i][N - 1] + g[(1 << N) - 1 - ss]);
                }
            }
        }
    }
    printf("%d\n", g[(1 << N) - 1] - ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
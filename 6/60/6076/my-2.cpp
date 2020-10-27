#include <bits/stdc++.h>

using namespace std;

typedef bitset<95> Vset;

int N, M, D, ans;
Vset e0[95], e1[95];
Vset f[2][1 << 10][95];
Vset f1[1 << 10], f2[1 << 10];

int main() {
    scanf("%d%d%d", &N, &M, &D);
    for (int i = 1; i <= M; i ++) {
        int x, y, z;
        scanf("%d%d%d", &x, &y, &z);
        if (z) {
            e1[x][y] = 1, e1[y][x] = 1;
        } else {
            e0[x][y] = 1, e0[y][x] = 1;
        }
    }
    for (int u = 1; u <= N; u ++) {
        f[0][0][u][u] = 1;
    }
    for (int d = 1; d <= D + 1 >> 1; d ++) {
        for (int x = 0; x < 1 << d; x ++) {
            for (int u = 1; u <= N; u ++) {
                f[d & 1][x][u].reset();
            }
        }
        for (int x = 0; x < 1 << d - 1; x ++) {
            for (int u = 1; u <= N; u ++) {
                Vset &fd = f[~d & 1][x][u];
                if (fd.any()) {
                    Vset &fx = f[d & 1][x][u];
                    Vset &fy = f[d & 1][x | 1 << d - 1][u];
                    for (int v = 1; v <= N; v ++) {
                        if (fd[v]) fx |= e0[v];
                        if (fd[v]) fy |= e1[v];
                    }
                }
            }
        }
    }
    int d1 = D >> 1, d2 = D + 1 >> 1;
    for (int x = 0; x < 1 << d1; x ++) {
        f1[x] = f[d1 & 1][x][1];
    }
    for (int x = 0; x < 1 << d2; x ++) {
        for (int u = 1; u <= N; u ++) {
            f2[x] |= f[d2 & 1][x][u];
        }
    }
    for (int x = 0; x < 1 << d1; x ++) {
        for (int y = 0; y < 1 << d2; y ++) {
            ans += (f1[x] & f2[y]).any();
        }
    }
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
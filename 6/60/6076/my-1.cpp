#include <bits/stdc++.h>

using namespace std;

int N, M, D;
int e[95][95];
bitset<1 << 10> f[2][95][95];
bitset<1 << 20> ans;

int main() {
    scanf("%d%d%d", &N, &M, &D);
    for (int i = 1; i <= M; i ++) {
        int x, y, z;
        scanf("%d%d%d", &x, &y, &z);
        e[x][y] |= 1 << z;
        e[y][x] |= 1 << z;
    }
    for (int u = 1; u <= N; u ++) {
        f[0][u][u][0] = 1;
    }
    for (int d = 1; d <= D + 1 >> 1; d ++) {
        for (int u = 1; u <= N; u ++) {
            for (int v = 1; v <= N; v ++) {
                f[d & 1][u][v].reset();
            }
        }
        for (int u = 1; u <= N; u ++) {
            for (int v = 1; v <= N; v ++) {
                auto &fuv = f[~d & 1][u][v];
                int offset = 1 << d - 1;
                for (int w = 1; w <= N; w ++) {
                    if (e[v][w] & 1) {
                        f[d & 1][u][w] |= fuv;
                    }
                    if (e[v][w] & 2) {
                        f[d & 1][u][w] |= fuv << offset;
                    }
                }
            }
        }
        // for (int u = 1; u <= N; u ++) {
        //     for (int v = 1; v <= N; v ++) {
        //         printf("d=%d, u=%d, v=%d, f=", d, u, v);
        //         for (int i = 0; i < 1 << d; i ++) printf("%d", (int)f[d & 1][u][v][i]);
        //         printf("\n");
        //     }
        // }
    }
    int d1 = D >> 1, d2 = D + 1 >> 1;
    for (int u = 1; u <= N; u ++) {
        auto &f1 = f[d1 & 1][1][u];
        bitset<1 << 10> f2;
        for (int v = 1; v <= N; v ++) {
            f2 |= f[d2 & 1][u][v];
        }
        // printf("u=%d, f1=");
        // for (int i = 0; i < 1 << d1; i ++) printf("%d", (int)f1[i]);
        // printf(", f2=");
        // for (int i = 0; i < 1 << d2; i ++) printf("%d", (int)f2[i]);
        // printf("\n");

        for (int y = 0; y < 1 << d2; y ++) {
            if (f2[y]) {
                for (int x = 0; x < 1 << d1; x ++) {
                    if (f1[x]) {
                        // printf("x=%d,y=%d\n", x, y);
                        ans[x | y << d1] = 1;
                    }
                }
            }
        }
    }
    printf("%d\n", ans.count());
    return 0;
}
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 60 + 5;
const int INF32 = 1e9 + 100;

int N, M, Q;
int e[MAX_N][MAX_N];
int f[MAX_N][MAX_N][MAX_N];

int main() {
    scanf("%d%d%d", &N, &M, &Q);
    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= N; y ++) {
            e[x][y] = INF32;
        }
        e[x][x] = 0;
    }
    for (int i = 1; i <= M; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        e[x][y] = e[y][x] = 1;
    }
    for (int k = 1; k <= N; k ++) {
        for (int x = 1; x <= N; x ++) {
            for (int y = 1; y <= N; y ++) {
                e[x][y] = min(e[x][y], e[x][k] + e[k][y]);
            }
        }
    }
    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= N; y ++) {
            f[0][x][y] = INF32;
            if (x == y) f[0][x][y] = 0;
            if (e[x][y] == 1 + (~x & 1)) f[0][x][y] = 1;
        }
    }
    for (int i = 0; i <= N / 3; i ++) {
        for (int k = 1; k <= N; k ++) {
            for (int x = 1; x <= N; x ++) {
                for (int y = 1; y <= N; y ++) {
                    f[i][x][y] = min(f[i][x][y], f[i][x][k] + f[0][k][y]);
                }
            }
        }
        for (int x = 1; x <= N; x ++) {
            for (int y = 1; y <= N; y ++) {
                f[i + 1][x][y] = f[i][x][y];
            }
        }
        for (int k = 1; k <= N; k ++) {
            for (int x = 1; x <= N; x ++) {
                for (int y = 1; y <= N; y ++) {
                    f[i + 1][x][y] = min(f[i + 1][x][y], f[i][x][k] + (e[k][y] <= 3 ? 1 : INF32));
                }
            }
        }
    }
    for (int i = 1; i <= Q; i ++) {
        int s, t, k, j;
        scanf("%d%d%d", &s, &t, &k);
        for (j = 0; j <= N / 3 && f[j][s][t] > k; j ++);
        printf("%d\n", j <= N / 3 ? j : -1);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
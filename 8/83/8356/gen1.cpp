#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M, Q;
int dep[MAX_N], f[MAX_N][20];

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("datax.in", "w", stdout);

    N = 1e5;
    M = 1e5;
    Q = 1e5;
    printf("%d %d %d\n", N, M, Q);
    dep[1] = 1;
    for (int i = 2; i <= N; i ++) {
        int &j = f[i][0], j0 = 1;
        if (i % 10000 == 1) {
            j = 1, j0 = i;
        } else {
            j = i - 1 - rand() % 5;
            j = max(j, j0);
        }
        printf("%d %d\n", j, i);
        dep[i] = dep[j] + 1;
        for (int k = 1; k <= 17; k ++) {
            f[i][k] = f[f[i][k - 1]][k - 1];
        }
    }
    for (int i = 1; i <= M; i ++) {
        int x = (rand() << 15 | rand()) % N + 1;
        int y = x;
        int d = (rand() << 15 | rand()) % min(dep[i], 100) + 1;
        d = dep[i] - d;
        for (int j = 17; j >= 0; j --) {
            if (d >> j & 1) y = f[y][j];
        }
        y = (rand() << 15 | rand()) % N + 1;
        int c = rand() % 6;
        printf("%d %d %d\n", y, x, c);
    }
    for (int i = 1; i <= Q; i ++) {
        int x = (rand() << 15 | rand()) % N + 1;
        int y = (rand() << 15 | rand()) % N + 1;
        printf("%d %d\n", x, y);
    }
    return 0;
}
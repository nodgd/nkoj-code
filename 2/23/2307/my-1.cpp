#include <cstdio>

using namespace std;

const int MAX_N = 1024 + 5;

int K, N, X, Y, id;
int a[MAX_N][MAX_N];
int new_id[MAX_N * MAX_N];

void solve(int k, int x, int y, int dir) {
    int m = 1 << k - 1;
    int d = dir >= 0 ? dir : (X >= x + m) * 2 + (Y >= y + m);
    if (k == 1) {
        ++ id;
        if (d != 0) a[x][y] = id;
        if (d != 1) a[x][y + 1] = id;
        if (d != 2) a[x + 1][y] = id;
        if (d != 3) a[x + 1][y + 1] = id;
    } else {
        if (d != 0) solve(k - 1, x, y, 3);
        if (d != 1) solve(k - 1, x, y + m, 2);
        if (d != 2) solve(k - 1, x + m, y, 1);
        if (d != 3) solve(k - 1, x + m, y + m, 0);
        solve(k - 1, x + m / 2, y + m / 2, d);
        if (dir < 0) {
            if (d == 0) solve(k - 1, x, y, -1);
            if (d == 1) solve(k - 1, x, y + m, -1);
            if (d == 2) solve(k - 1, x + m, y, -1);
            if (d == 3) solve(k - 1, x + m, y + m, -1);
        }
    }
}

int main() {
    scanf("%d%d%d", &K, &X, &Y);
    N = 1 << K;
    id = 0;
    solve(K, 1, 1, -1);
    id = 0;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            if (a[i][j] && !new_id[a[i][j]]) {
                new_id[a[i][j]] = ++ id;
            }
            printf("%d%c", new_id[a[i][j]], j < N ? ' ' : '\n');
        }
    }
    return 0;
}
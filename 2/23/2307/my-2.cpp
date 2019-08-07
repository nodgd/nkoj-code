#include <cstdio>

using namespace std;

const int MAX_N = 1024 + 5;

int K, N, X, Y, id;
int a[MAX_N][MAX_N];
int new_id[MAX_N * MAX_N];

int dx[4] = {0, 0, 1, 1}, dy[4] = {0, 1, 0, 1};

void solve(int k, int x, int y, int dir) {
    int m = 1 << k - 1;
    int d = dir >= 0 ? dir : (X >= x + m) * 2 + (Y >= y + m);
    if (k == 1) {
        ++ id;
        for (int i = 0; i < 4; i ++)
            if (d != i)
                a[x + dx[i]][y + dy[i]] = id;
    } else {
        for (int i = 0; i < 4; i ++)
            if (d != i)
                solve(k - 1, x + dx[i] * m, y + dy[i] * m, 3 - i);
        solve(k - 1, x + m / 2, y + m / 2, d);
        if (dir < 0) 
            solve(k - 1, x + dx[d] * m, y + dy[d] * m, -1);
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
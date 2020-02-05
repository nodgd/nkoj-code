#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 700 + 5;

int N, M, n, K;
char m[MAX_N][MAX_N], vis[MAX_N];
bool f[2][MAX_N];

void dfs(int u, int color) {
    vis[u] = color;
    color == 1 ? n ++ : n --;
    for (int v = 1; v <= N; v ++) {
        if (u != v && !m[u][v]) {
            if (vis[v] == color) {
                printf("-1\n");
                exit(0);
            } else if (!vis[v]) {
                dfs(v, color ^ 3);
            }
        }
    }
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        m[x][y] = 1;
        m[y][x] = 1;
    }
    f[0][0] = 1;
    for (int i = 1; i <= N; i ++) {
        if (!vis[i]) {
            n = 0;
            K ^= 1;
            dfs(i, 1);
            n = abs(n);
            for (int j = 0; j <= N; j ++) {
                f[K][j] = f[K ^ 1][abs(j - n)] || (j + n <= N ? f[K ^ 1][j + n] : 0);
            }
        }
    }
    for (n = 0; !f[K][n]; n ++);
    n = N + n >> 1;
    N = N - n;
    M = n * (n - 1) + N * (N - 1) >> 1;
    printf("%d\n", M);
    return 0;
}
#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 14 + 5;
const int MAX_V = 100 + 5;

int N, K, ans;
int id[MAX_N][MAX_N], n1, n2;
int lin[MAX_V], vis[MAX_V];
char e[MAX_V][MAX_V];

int hungary(int u, int now) {
    for (int v = 1; v <= n2; v ++) {
        if (e[u][v] && vis[v] != now) {
            vis[v] = now;
            if (!lin[v] || hungary(lin[v], now)) {
                lin[v] = u;
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    scanf("%d%d\n", &N, &K);
    for (int i = 1; i <= K; i ++) {
        char x;
        int y;
        scanf("%c%d\n", &x, &y);
        id[x - 'A' + 1][y] = -1;
    }
    for (int i = 1; i <= N + N; i ++) {
        for (int j = 1, j_max = i <= N ? N + N : N; j <= j_max; j ++) {
            if (!id[i][j]) {
                id[i][j] = i + j & 1 ? ++ n1 : ++ n2;
            }
        }
    }
    for (int i = 1; i <= N + N; i ++) {
        for (int j = 1; j <= N + N; j ++) {
            int x = id[i][j];
            if ((i + j & 1) && x > 0) {
                static int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};
                for (int d = 0; d < 4; d ++) {
                    int y = id[i + dx[d]][j + dy[d]];
                    if (y > 0) {
                        e[x][y] = 1;
                    }
                }
            }
        }
    }
    for (int i = 1; i <= n1; i ++) {
        ans += hungary(i, i);
    }
    printf("%d\n", ans);
    return 0;
}
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200 + 5;

int N, M;
int d[MAX_N][MAX_N];
int c[MAX_N], ok;

void dfs(int u, int c_) {
    c[u] = c_;
    for (int v = 1; v <= N; v ++) {
        if (d[u][v] == 1 || d[u][v] == -1) {
            if (!c[v]) {
                dfs(v, c_ ^ 1);
            } else if (c[u] == c[v]) {
                ok = false;
            }
        }
    }
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            d[i][j] = 9999;
        }
        d[i][i] = 0;
    }
    for (int i = 1; i <= M; i ++) {
        int x, y, z;
        scanf("%d%d%d", &x, &y, &z);
        d[x][y] = 1, d[y][x] = z ? -1 : 1;
    }
    ok = 1;
    dfs(1, 2);
    if (!ok) {
        printf("NO\n");
        return 0;
    }
    for (int k = 1; k <= N; k ++) {
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
                d[i][j] = max(d[i][j], -9999);
            }
        }
    }
    for (int k = 1; k <= N; k ++) {
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                if (d[i][j] > d[i][k] + d[k][j]) {
                    printf("NO\n");
                    return 0;
                }
            }
        }
    }
    int x = 0, ans = 0, t = 0;
    for (int i = 1; i <= N; i ++) {
        int t0 = 9999, t1 = -9999;
        for (int j = 1; j <= N; j ++) {
            t0 = min(t0, d[i][j]);
            t1 = max(t1, d[i][j]);
        }
        if (ans < t1 - t0) {
            ans = t1 - t0, x = i, t = t0;
        }
    }
    printf("YES\n");
    printf("%d\n", ans);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", d[x][i] - t, i < N ? ' ' : '\n');
    }
    return 0;
}
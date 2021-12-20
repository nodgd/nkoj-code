#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;
const int INF32 = 1e9;

int N, M, K, S, T;
int c[MAX_N], a[MAX_N][MAX_N];
int e[MAX_N][MAX_N], d[MAX_N][MAX_N];
int l[MAX_N], ans;

void dfs(int u, int dis) {
    if (u == T) {
        ans = min(ans, dis);
        return;
    }
    if (dis + d[u][T] >= ans) {
        return;
    }
    l[c[u]] = 1;
    for (int v = 1; v <= N; v ++) {
        if (e[u][v] == INF32) continue;
        int ok = 1;
        for (int i = 1; i <= K && ok; i ++) {
            if (l[i] && a[c[v]][i]) {
                ok = 0;
            }
        }
        if (ok) {
            dfs(v, dis + e[u][v]);
        }
    }
    l[c[u]] = 0;
}

int main() {
    scanf("%d%d%d%d%d", &N, &K, &M, &S, &T);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &c[i]);
    }
    for (int i = 1; i <= K; i ++) {
        for (int j = 1; j <= K; j ++) {
            scanf("%d", &a[i][j]);
        }
        a[i][i] = 1;
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            e[i][j] = d[i][j] = INF32;
        }
        d[i][i] = 0;
    }
    for (int i = 1; i <= M; i ++) {
        int x, y, z;
        scanf("%d%d%d", &x, &y, &z);
        if (e[x][y] > z) {
            if (!a[c[y]][c[x]]) e[x][y] = d[x][y] = z;
            if (!a[c[x]][c[y]]) e[y][x] = d[y][x] = z;
        }
    }
    for (int k = 1; k <= N; k ++) {
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
            }
        }
    }
    if (d[S][T] == INF32) {
        printf("-1\n");
        return 0;
    }
    ans = INF32;
    dfs(S, 0);
    printf("%d\n", ans == INF32 ? -1 : ans);
    return 0;
}
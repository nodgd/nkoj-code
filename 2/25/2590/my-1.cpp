#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500 + 5;
const int MAX_V = 250000 + 5; 

int n, m;
int V, E, ans;
char mp[MAX_N][MAX_N];
int vid[MAX_N][MAX_N], pos[MAX_V], vlast[MAX_N];
int elast[MAX_V], vis[MAX_V], Vis;
int lin_x[MAX_V], lin_y[MAX_V];
char mkx[MAX_V], mky[MAX_V];
struct Edge {
    int x, y, next;
} e[MAX_V];

int hungary(int u) {
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (vis[v] != Vis) {
            vis[v] = Vis;
            if (!lin_y[v] || hungary(lin_y[v])) {
                lin_y[v] = u;
                lin_x[u] = v;
                return 1;
            }
        }
    }
    return 0;
}
void dfs_mark(int u) {
    mkx[u] = 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (lin_y[v] && !mky[v]) {
            mky[v] = 1;
            dfs_mark(lin_y[v]);
        }
    }
}

int main() {
    srand(12345);
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i ++) {
        scanf("%s", mp[i] + 1);
        for (int j = 1; j <= m; j ++) {
            if (mp[i][j] == '1') {
                vlast[j] = vid[i][j] = ++ V;
                pos[V] = i << 10 | j;
            } else {
                e[++ E].x = V;
                e[E].y = vlast[j];
                e[E].next = elast[V];
                elast[V] = E;
            }
        }
    }
    static int p[MAX_V];
    for (int i = 1; i <= V; i ++) {
        int j = rand() % i + 1;
        p[i] = p[j];
        p[j] = i;
    }
    for (int i = 1; i <= V; i ++) {
        Vis = p[i];
        ans += hungary(Vis);
    }
    for (int i = 1; i <= V; i ++) {
        if (!lin_x[i]) {
            dfs_mark(i);
        }
    }
    printf("%d\n", ans);
    for (int i = 1; i <= V; i ++) {
        if (!mkx[i]) {
            printf("%d %d DESNO\n", pos[i] >> 10, pos[i] & 511);
        }
    }
    for (int i = 1; i <= V; i ++) {
        if (mky[i]) {
            printf("%d %d DOLJE\n", pos[i] >> 10, pos[i] & 511);
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
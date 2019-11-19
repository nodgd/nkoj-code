#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_M = 600000 + 5;
const int MAX_LOG = 20;

int N, M, LOG;
int ey[MAX_M], enext[MAX_M], elast[MAX_N];
int eat[MAX_N], dis[MAX_N], depth[MAX_N], f[MAX_N][MAX_LOG];
int ans1[MAX_N], ans2[MAX_N];

void set_fath(int i, int fa) {
    depth[i] = depth[fa] + 1;
    f[i][0] = fa;
    for (int j = 1; ; j ++) {
        f[i][j] = f[f[i][j - 1]][j - 1];
        if (!f[i][j]) {
            LOG = LOG < j - 1 ? j - 1 : LOG;
            break;
        }
    }
}

int get_lca(int u, int v) {
    if (depth[u] < depth[v]) {
        swap(u, v);
    }
    for (int j = LOG; j >= 0; j --) {
        if (depth[f[u][j]] >= depth[v]) {
            u = f[u][j];
        }
    }
    if (u == v) {
        return u;
    }
    for (int j = LOG; j >= 0; j --) {
        if (f[u][j] != f[v][j]) {
            u = f[u][j];
            v = f[v][j];
        }
    }
    return f[u][0];
}

void topsort() {
    queue<int> q;
    for (int i = 1; i <= N; i ++) {
        if (!eat[i]) {
            q.push(i);
            dis[i] = 1;
        }
    }
    depth[N + 1] = 1;
    while (q.size()) {
        int u = q.front();
        q.pop();
        for (int j = elast[u]; j; j = enext[j]) {
            int v = -ey[j];
            if (v > 0) {
                dis[v] = max(dis[v], dis[u] + 1);
                if (!-- eat[v]) {
                    q.push(v);
                }
            }
        }
        int fa = -1;
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v > 0) {
                fa = fa == -1 ? v : get_lca(fa, v);
            }
        }
        fa = fa == -1 ? N + 1 : fa;
        set_fath(u, fa);
    }
}

void dfs(int u) {
    ans1[u] = 1;
    ans2[u] = dis[u];
    for (int v = elast[u]; v; v = ey[v]) {
        dfs(v);
        ans1[u] += ans1[v];
        ans2[u] = max(ans2[u], ans2[v]);
    }
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1, j = 1; i <= M; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = -x;
        enext[j] = elast[y];
        elast[y] = j ++;
        eat[x] ++;
    }
    topsort();
    for (int i = 1; i <= N; i ++) {
        elast[i] = 0;
    }
    for (int i = 1; i <= N; i ++) {
        int fa = f[i][0];
        assert(fa != 0);
        ey[i] = elast[fa];
        elast[fa] = i;
    }
    dfs(N + 1);
    for (int i = 1; i <= N; i ++) {
        printf("%d %d\n", ans1[i], ans2[i] - dis[i] + 1);
    }
    return 0;
}

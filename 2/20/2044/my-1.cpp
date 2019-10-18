#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;
const int MAX_LOG = 19;

int N, K, R, LOG;
int son[MAX_N], bro[MAX_N];
int depth[MAX_N], f[MAX_N][MAX_LOG];
int a[MAX_N], dpa[MAX_N], ans[MAX_N];

void dfs(int u, int fa) {
    depth[u] = depth[fa] + 1;
    f[u][0] = fa;
    for (int j = 1; ; j ++) {
        f[u][j] = f[f[u][j - 1]][j - 1];
        if (!f[u][j]) {
            LOG = LOG < j - 1 ? j - 1 : LOG;
            break;
        }
    }
    for (int v = son[u]; v; v = bro[v]) {
        if (v != fa) {
            dfs(v, u);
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

int main() {
    scanf("%d%d", &N, &K);
    for (int i = 1, fa; i <= N; i ++) {
        scanf("%d%d", &a[i], &fa);
        if (fa) {
            bro[i] = son[fa];
            son[fa] = i;
        } else {
            R = i;
        }
    }
    dfs(R, 0);
    for (int i = 1; i <= N; i ++) {
        if (depth[dpa[a[i]]] < depth[i]) {
            dpa[a[i]] = i;
        }
    }
    for (int i = 1; i <= N; i ++) {
        int j = dpa[a[i]];
        int k = get_lca(i, j);
        int d = depth[i] + depth[j] - depth[k] * 2;
        ans[a[i]] = ans[a[i]] < d ? d : ans[a[i]];
    }
    for (int i = 1; i <= K; i ++) {
        printf("%d\n", ans[i]);
    }
    return 0;
}
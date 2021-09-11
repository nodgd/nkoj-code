#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50000 + 5;
const int MAX_E = 200000 + 5;
const int INF32 = 1e9;

int N, M;
int elast[MAX_N], ey[MAX_E], enext[MAX_E];
int dfn[MAX_N], dfn_, low[MAX_N], s[MAX_N], s_top;
int K, son[MAX_N << 1], bro[MAX_N << 1], fath[MAX_N << 1];
int n, p[MAX_N], q[MAX_N], qh, qt;
int f[MAX_N << 1], fl[MAX_N], fr[MAX_N], ans;

void new_dcc(int u, int fa) {
    int x = N + ++ K, v;
    bro[x] = son[fa], son[fa] = x;
    do {
        v = s[s_top --];
        bro[v] = son[x], son[x] = v; 
    } while (v != u);
}
void dfs_tarjan(int u, int jfa) {
    low[u] = dfn[u] = ++ dfn_, s[++ s_top] = u;
    for (int j = elast[u], v; j; j = enext[j]) {
        if (!dfn[v = ey[j]]) {
            dfs_tarjan(v, j);
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u]) new_dcc(v, u);
        } else if (j ^ jfa ^ 1) {
            low[u] = min(low[u], dfn[v]);
        }
    }
}
void dfs_dp(int u) {
    for (int v = son[u]; v; v = bro[v]) {
        dfs_dp(v);
    }
    if (u <= N) {
        for (int v = son[u]; v; v = bro[v]) {
            ans = max(ans, f[u] + f[v]);
            f[u] = max(f[u], f[v]);
        }
    } else {
        n = 1;
        for (int v = son[u]; v; v = bro[v]) {
            fl[n] = max(fl[n - 1], f[v] + n);
            p[n ++] = v;
        }
        qh = qt = 0;
        for (int i = n - 1, fr = 0; i >= 1; i --) {
            f[u] = max(f[u], f[p[i]] + min(i, n - i));
            fr = max(fr, f[p[i]] + n - i);
            if (1 + n - i <= n >> 1) ans = max(ans, fl[i - n + (n >> 1)] + fr);
            for (; qh != qt && q[qh] - i > n >> 1; qh ++);
            if (qh != qt) ans = max(ans, f[p[q[qh]]] + q[qh] + f[p[i]] - i);
            for (; qh != qt && f[p[q[qt - 1]]] - q[qt - 1] < f[p[i]] - i; qt --);
            q[qt ++] = i;
        }
    }
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1, j = 2; i <= M; i ++) {
        int k, x, y;
        for (scanf("%d%d", &k, &x); --k; x = y) {
            scanf("%d", &y);
            ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
            ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
        }
    }
    dfs_tarjan(1, 0);
    dfs_dp(1);
    printf("%d\n", ans);
    return 0;
}
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 200000 + 5;

int N, M;
int ey[MAX_N << 1], ez[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int E, J, f[MAX_N], vis[MAX_N];
int qx[MAX_N], qy[MAX_N];
int fath[MAX_N], siz[MAX_N], dep[MAX_N], son[MAX_N], anc[MAX_N];
i64 ans, ans_now;

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa;
    siz[u] = 1;
    dep[u] = dep[fa] + 1;
    son[u] = 0;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa && j >> 1 != J) {
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_;
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
    }
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fath[u] && v != son[u] && j >> 1 != J) {
            dfs_tcp_2(v, v);
        }
    }
}
int get_lca(int u, int v) {
    while (anc[u] != anc[v]) {
        if (dep[anc[u]] > dep[anc[v]]) {
            u = fath[anc[u]];
        } else {
            v = fath[anc[v]];
        }
    }
    return dep[u] < dep[v] ? u : v;
}
void dfs(int u) {
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fath[u] && j >> 1 != J) {
            dfs(v);
            if (f[v]) {
                ans_now += ez[j];
            }
            f[u] += f[v];
        }
    }
}

int main() {
    scanf("%d%d", &N, &M);
    E = 2;
    for (int i = 1; i <= N; i ++) {
        int x = i, y, z;
        scanf("%d%d", &y, &z);
        ey[E] = y, ez[E] = z, enext[E] = elast[x], elast[x] = E ++;
        ey[E] = x, ez[E] = z, enext[E] = elast[y], elast[y] = E ++;
    }
    for (int i = 1, u = 1; i <= N * 2; i ++) {
        vis[u] ++, u = ey[u << 1];
    }
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d", &qx[i], &qy[i]);
    }
    ans = 1e18;
    for (J = 1; J <= N; J ++) {
        if (vis[J] < 2)  {
            continue;
        }
        dfs_tcp_1(1, 0);
        dfs_tcp_2(1, 1);
        for (int i = 1; i <= M; i ++) {
            int x = qx[i], y = qy[i];
            int z = get_lca(x, y);
            f[x] ++, f[y] ++, f[z] -= 2;
        }
        ans_now = 0;
        dfs(1);
        ans = min(ans, ans_now);
        for (int i = 1; i <= N; i ++) {
            f[i] = 0;
        }
    }
    printf("%d\n", ans);
    return 0;
}

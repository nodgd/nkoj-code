#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

typedef long long i64;
const int MAX_N = 100000 + 5;
const int MAX_E = 400000 + 5;
const i64 INF64 = 1e18;

int N, M, Q;
int elast[MAX_N], ey[MAX_E], ez[MAX_E], enext[MAX_E];
int dfn[MAX_N], dfn_, low[MAX_N], s[MAX_N], s_top;
int K, son[MAX_N << 1], bro[MAX_N << 1], fath[MAX_N << 1], dep[MAX_N << 1];
int pfa[MAX_N], pmo[MAX_N], LG, f[MAX_N << 1][20];
i64 cl[MAX_N], cr[MAX_N], dis[MAX_N << 1];

void dfs_tarjan(int u, int jfa) {
    low[u] = dfn[u] = ++ dfn_, s[++ s_top] = u, pfa[u] = jfa ^ 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if (!dfn[v = ey[j]]) {
            dfs_tarjan(v, j);
            low[u] = min(low[u], low[v]);
        } else if (dfn[u] > dfn[v] && (j ^ jfa ^ 1)) {
            low[u] = min(low[u], dfn[v]);
            pmo[u] = j;
        }
    }
    if (u == 1 || low[u] < dfn[ey[pfa[u]]]) return;
    int x = N + ++ K, v = ey[pfa[u]];
    bro[x] = son[v], son[v] = x, fath[x] = v;
    i64 t = pmo[v = s[s_top]] ? ez[pmo[v]] : INF64;
    do {
        v = s[s_top --];
        cr[v] = t, t += ez[pfa[v]];
        bro[v] = son[x], son[x] = v, fath[v] = x;
    } while (v != u);
    for (v = son[x], t = 0; v; v = bro[v]) {
        cl[v] = t += ez[pfa[v]];
    }
}
void dfs_init(int u) {
    dep[u] = dep[fath[u]] + 1;
    if (u <= N) dis[u] = dis[fath[fath[u]]] + min(cl[u], cr[u]);
    f[u][0] = fath[u];
    for (int j = 1; ; j ++) {
        f[u][j] = f[f[u][j - 1]][j - 1];
        if (!f[u][j]) break;
        LG = max(LG, j);
    }
    for (int v = son[u]; v; v = bro[v]) {
        dfs_init(v);
    }
}
i64 query(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    int u_ = u, v_ = v;
    for (int j = LG; j >= 0; j --) {
        if (dep[u] - (1 << j) >= dep[v]) {
            u = f[u][j];
        }
    }
    if (u == v) return dis[u_] - dis[u];
    for (int j = LG; j >= 0; j --) {
        if (f[u][j] != f[v][j]) {
            u = f[u][j], v = f[v][j];
        }
    }
    if (fath[u] <= N) {
        return dis[u_] + dis[v_] - dis[fath[u]] * 2;
    } else {
        if (cl[u] > cl[v]) swap(u, v);
        i64 c1 = cl[v] - cl[u], c2 = cl[u] + cr[v];
        return dis[u_] + dis[v_] - dis[u] - dis[v] + min(c1, c2);
    }
}

int main() {
    N = read_int(), M = read_int(), Q = read_int();
    for (int i = 1, j = 2; i <= M; i ++) {
        int x = read_int(), y = read_int(), z = read_int();
        ey[j] = y, ez[j] = z, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, ez[j] = z, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs_tarjan(1, 0);
    dfs_init(1);
    for (; Q --; ) {
        int u = read_int(), v = read_int();
        printf("%lld\n", query(u, v));
    }
    return 0;
}
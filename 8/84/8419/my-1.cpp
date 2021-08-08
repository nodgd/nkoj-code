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

const int MAX_N = 300000 + 5;

int N, M, Q, K;
int E, elast[MAX_N], ex[MAX_N << 1], ey[MAX_N << 1], enext[MAX_N << 1];
int dfn[MAX_N], low[MAX_N], dfn_, st[MAX_N], st_top, ins[MAX_N];
int S, scc[MAX_N], ssz[MAX_N], trs[MAX_N], trb[MAX_N], sfz[MAX_N];
int fath[MAX_N], dep[MAX_N], siz[MAX_N], son[MAX_N], anc[MAX_N], dfi[MAX_N], dfi_;
int n, v[20], vtf[MAX_N], vis[MAX_N];

void add_edge(int x, int y, int ty = 1) {
    ex[++ E] = x, ey[E] = y, enext[E] = elast[x], elast[x] = E, vtf[y] = ty * x;
}
void dfs_tarjan(int u) {
    dfn[u] = low[u] = ++ dfn_, st[++ st_top] = u, ins[u] = 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if (!dfn[v = ey[j]]) dfs_tarjan(v), low[u] = min(low[u], low[v]);
        else if (ins[v]) low[u] = min(low[u], dfn[v]);
    }
    if (dfn[u] == low[u]) for (int v = !++ S; v != u; ins[v = st[st_top --]] = 0, ssz[scc[v] = S] ++);
}
void dfs_tcp_1(int u) {
    siz[u] = 1, dep[u] = dep[fath[u]] + 1, sfz[u] = sfz[fath[u]] + ssz[u];
    for (int v = trs[u]; v; v = trb[v]) {
        dfs_tcp_1(v), siz[u] += siz[v];
        son[u] = siz[son[u]] < siz[v] ? v : son[u];
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_, dfi[u] = ++ dfi_;
    if (son[u]) dfs_tcp_2(son[u], anc_);
    for (int v = trs[u]; v; v = trb[v]) if (v != son[u]) dfs_tcp_2(v, v);
}
int get_lca(int u, int v) {
    for (; anc[u] != anc[v]; dep[anc[u]] > dep[anc[v]] ? u = fath[anc[u]] : v = fath[anc[v]]);
    return dep[u] < dep[v] ? u : v;
}
void dfs_vis(int u, int f) {
    vis[u] |= f;
    for (int j = elast[u]; j; j = enext[j]) if (~vis[ey[j]] & f) dfs_vis(ey[j], f);
}
int main() {
    N = read_int(), M = read_int(), Q = read_int(), K = read_int();
    for (int i = 1, x, y; i <= M; i ++) x = read_int(), y = read_int(), add_edge(x, y, 0);
    for (int i = 1; i <= N; i ++) if (!dfn[i]) dfs_tarjan(i);
    for (int i = 1, x, y; i <= M; i ++) if ((x = scc[ex[i]]) != (y = scc[ey[i]])) fath[y] = !fath[y] ? x : min(fath[y], x);
    for (int i = 1; i <= S; i ++) trb[i] = trs[fath[i]], trs[fath[i]] = i;
    dfs_tcp_1(S), dfs_tcp_2(S, S);
    for (int i = 1; i <= N; i ++) elast[i] = 0;
    for (int ss, tt, res; Q --; ) {
        n = res = E = 0, v[++ n] = ss = scc[read_int()], v[++ n] = tt = scc[read_int()];
        for (int i = 1, x, y; i <= K; i ++) v[++ n] = x = scc[read_int()], v[++ n] = y = scc[read_int()], add_edge(x, y, 0);
        sort(v + 1, v + 1 + n, [] (int i, int j) { return dfi[i] < dfi[j]; });
        n = unique(v + 1, v + 1 + n) - v - 1, st[st_top = 1] = v[1];
        for (int i = 2, x, y, n_ = n; i <= n_; i ++) {
            x = 0, y = get_lca(st[st_top], v[i]);
            for (int z; st_top && dfi[y] < dfi[z = st[st_top]]; x = z, st_top --) if (x) add_edge(z, x);
            if (x) add_edge(y, x);
            if (!st_top || st[st_top] != y) st[++ st_top] = y, v[++ n] = y;
            st[++ st_top] = v[i];
        }
        for (int x = st[st_top]; -- st_top; add_edge(st[st_top], x), x = st[st_top]);
        dfs_vis(ss, 1);
        for (int i = 1; i <= n; i ++) elast[v[i]] = 0;
        for (int i = 1; i <= E; i ++) swap(ex[i], ey[i]), enext[i] = elast[ex[i]], elast[ex[i]] = i;
        dfs_vis(tt, 2);
        for (int i = 1, x, y; i <= n; i ++) if (vis[x = v[i]] == 3) y = vtf[x], res += y && vis[y] == 3 ? sfz[x] - sfz[y] : ssz[x];
        printf("%d\n", res);
        for (int i = 1; i <= n; i ++) elast[v[i]] = vtf[v[i]] = vis[v[i]] = 0;
    }
    return 0;
}
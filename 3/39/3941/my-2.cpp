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

char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_int(int x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}

const int MAX_N = 300000 + 5;
const int INF32 = 1e9;

int N, Q;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int fath[MAX_N], siz[MAX_N], dep[MAX_N], son[MAX_N], anc[MAX_N];
int dfn[MAX_N][2], dfn_, id[MAX_N];
int K, K_, ver[MAX_N], ver_[MAX_N], col[MAX_N];
int fa[MAX_N], sz[MAX_N], s[MAX_N], s_top, ans[MAX_N];
struct Pair {
    int d, v;
    Pair() : d(0), v(0) {}
    Pair(int d_, int v_) : d(d_), v(v_) {}
    inline Pair operator + (int t) const { return Pair(d + t, v); }
    inline bool operator < (const Pair &t) const { return d < t.d || d == t.d && v < t.v; }
} g[MAX_N];

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa, siz[u] = 1, dep[u] = dep[fa] + 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_, id[dfn[u][0] = ++ dfn_] = u;
    if (son[u]) dfs_tcp_2(son[u], anc_);
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
    dfn[u][1] = dfn_;
}
inline int get_anc(int u, int d) {
    for (d = dep[u] - d; dep[anc[u]] > d; u = fath[anc[u]]);
    return id[dfn[u][0] - dep[u] + d];
}
inline int get_lca(int u, int v) {
    for (; anc[u] != anc[v]; dep[anc[u]] > dep[anc[v]] ? u = fath[anc[u]] : v = fath[anc[v]]);
    return dep[u] < dep[v] ? u : v;
}
inline bool cmp_by_dfn(int u, int v) {
    return dfn[u][0] < dfn[v][0];
}

int main() {
    N = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs_tcp_1(1, 0), dfs_tcp_2(1, 1);
    for (Q = read_int(); Q --; K = K_ = 0) {
        K_ = K = read_int();
        for (int i = 1; i <= K; i ++) col[ver_[i] = ver[i] = read_int()] = 1;
        sort(ver + 1, ver + 1 + K, cmp_by_dfn);
        s[s_top = 1] = ver[1];
        for (int i = 2; i <= K; s[++ s_top] = ver[i ++]) {
            int x = get_lca(ver[i], ver[i - 1]), y = 0;
            for (; s_top && dfn[s[s_top]][1] < dfn[x][1]; y = s[s_top --]) if (y) fa[y] = s[s_top];
            if (y) fa[y] = x;
            if (!s_top || s[s_top] != x) s[++ s_top] = x, ver[++ K_] = x;
        }
        for (int x = 0; s_top; x = s[s_top --]) if (x) fa[x] = s[s_top];
        sort(ver + 1, ver + 1 + K_, cmp_by_dfn);
        for (int i = 1, v; i <= K_; i ++) v = ver[i], g[v] = col[v] ? Pair(0, v) : Pair(INF32, 0), sz[v] = siz[v];
        for (int i = K_, v; i >= 2; i --) v = ver[i], g[fa[v]] = min(g[fa[v]], g[v] + (dep[v] - dep[fa[v]]));
        for (int i = 2, v; i <= K_; i ++) v = ver[i], g[v] = min(g[v], g[fa[v]] + (dep[v] - dep[fa[v]]));
        for (int i = 2; i <= K_; i ++) {
            int v = ver[i], u = fa[v], d = dep[v] - dep[u], y = get_anc(v, d - 1);
            int h = min(g[u].d - g[v].d + d - (g[u].v < g[v].v) >> 1, d - 1), x = get_anc(v, h);
            sz[u] -= siz[y], ans[g[v].v] += siz[x] - siz[v], ans[g[u].v] += siz[y] - siz[x];
        }
        for (int i = 1, v; i <= K_; i ++) v = ver[i], ans[g[v].v] += sz[v];
        if (ver[1] != 1) ans[g[ver[1]].v] += N - siz[ver[1]];
        for (int i = 1; i <= K; i ++) write_int(ans[ver_[i]]), write_char(i < K ? ' ' : '\n');
        for (int i = 1, v; i <= K_; i ++) v = ver[i], ans[v] = 0, col[v] = 0;
    }
    write_flush();
    return 0;
}
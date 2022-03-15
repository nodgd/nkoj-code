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
const int INF32 = 1e9;

int N, Q;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int siz[MAX_N], dep[MAX_N], dfn[MAX_N][2], dfn_;
int LG, fa[MAX_N][20], fs[MAX_N][20];
int K, K_, ver[MAX_N], ver_[MAX_N], col[MAX_N];
int son[MAX_N], bro[MAX_N], s[MAX_N], s_top;
struct Pair {
    int d, v;
    Pair() : d(0), v(0) {}
    Pair(int d_, int v_) : d(d_), v(v_) {}
    inline Pair operator + (int t) const {
        return Pair(d + t, v);
    }
    inline bool operator < (const Pair &t) const {
        return d < t.d || d == t.d && v < t.v;
    }
} g[MAX_N];
int ans[MAX_N];

void dfs_init_1(int u, int fa_) {
    siz[u] = 1, dep[u] = dep[fa_] + 1;
    dfn[u][0] = ++ dfn_;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa_) {
            dfs_init_1(v, u);
            siz[u] += siz[v];
        }
    }
    dfn[u][1] = dfn_;
}
void dfs_init_2(int u, int fa_) {
    fa[u][0] = fa_, fs[u][0] = siz[fa_] - siz[u];
    for (int j = 1; ; j ++) {
        int v = fa[u][j - 1];
        fa[u][j] = fa[v][j - 1];
        if (!fa[u][j]) break;
        fs[u][j] = fs[u][j - 1] + fs[v][j - 1];
        LG = max(LG, j);
    }
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa_) {
            dfs_init_2(v, u);
        }
    }
}
inline bool is_anc(int u, int v) {
    return dfn[u][0] <= dfn[v][0] && dfn[v][0] <= dfn[u][1];
}
inline int get_anc(int u, int d) {
    for (int j = 0; d; j ++) {
        if (d & 1 << j) {
            d ^= 1 << j, u = fa[u][j];
        }
    }
    return u;
}
inline int get_lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    u = get_anc(u, dep[u] - dep[v]);
    if (u == v) return u;
    for (int j = LG; j >= 0; j --) {
        if (fa[u][j] != fa[v][j]) {
            u = fa[u][j], v = fa[v][j];
        }
    }
    return fa[u][0];
}
inline int get_channel_size(int u, int v) {
    int d = dep[u] - dep[v], res = 0;
    for (int j = 0; d; j ++) {
        if (d & 1 << j) {
            d ^= 1 << j;
            res += fs[u][j];
            u = fa[u][j];
        }
    }
    return res;
}

inline void connect(int u, int v) {
    bro[v] = son[u], son[u] = v;
}
void dp_1(int u) {
    g[u] = col[u] ? Pair(0, u) : Pair(INF32, 0);
    for (int v = son[u]; v; v = bro[v]) {
        dp_1(v);
        g[u] = min(g[u], g[v] + (dep[v] - dep[u]));
    }
}
void dp_2(int u) {
    for (int v = son[u]; v; v = bro[v]) {
        g[v] = min(g[v], g[u] + (dep[v] - dep[u]));
        dp_2(v);
    }
}
void dfs_3(int u) {
    int szu = siz[u];
    for (int v = son[u]; v; v = bro[v]) {
        int d = dep[v] - dep[u];
        int y = get_anc(v, d - 1);
        szu -= siz[y];
        int h = g[u].d - g[v].d + d - (g[u].v < g[v].v) >> 1;
        h = min(h, d - 1);
        int x = get_anc(v, h);
        int sv = get_channel_size(v, x);
        int su = get_channel_size(x, y);
        ans[g[v].v] += sv;
        ans[g[u].v] += su;
        dfs_3(v);
    }
    ans[g[u].v] += szu;
}
void clear() {
    for (int i = 1; i <= K_; i ++) {
        int v = ver[i];
        col[v] = 0, son[v] = 0, bro[v] = 0, ans[v] = 0;
    }
    K = K_ = 0;
}

int main() {
    N = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs_init_1(1, 0);
    siz[0] = siz[1];
    dfs_init_2(1, 0);
    for (Q = read_int(); Q --; ) {
        K_ = K = read_int();
        for (int i = 1; i <= K; i ++) {
            ver_[i] = ver[i] = read_int();
            col[ver[i]] = 1;
        }
        sort(ver + 1, ver + 1 + K, [] (int i, int j) {
            return dfn[i][0] < dfn[j][0];
        });
        s[s_top = 1] = ver[1];
        for (int i = 2; i <= K; i ++) {
            int x = get_lca(ver[i], ver[i - 1]), y = 0;
            for (; s_top && !is_anc(s[s_top], x); y = s[s_top --]) {
                if (y) connect(s[s_top], y);
            }
            if (y) connect(x, y);
            if (!s_top || s[s_top] != x) s[++ s_top] = x, ver[++ K_] = x;
            s[++ s_top] = ver[i];
        }
        int x = 0;
        for (; s_top; x = s[s_top --]) {
            if (x) connect(s[s_top], x);
        }
        dp_1(x);
        dp_2(x);
        dfs_3(x);
        if (x != 1) ans[g[x].v] += N - siz[x];
        for (int i = 1; i <= K; i ++) {
            printf("%d%c", ans[ver_[i]], i < K ? ' ' : '\n');
        }
        clear();
    }
    return 0;
}
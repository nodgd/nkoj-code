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
const int MAX_N = 250000 + 5;
const int INF32 = 1e9;

int N;
int elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];
int dep[MAX_N], dfn[MAX_N][2], dfn_;
int LG, f[MAX_N][20], fm[MAX_N][20];
int M, K, K_, ver[MAX_N], s[MAX_N], s_top;
int col[MAX_N], bro[MAX_N], son[MAX_N], cof[MAX_N];
i64 g[MAX_N];

void dfs(int u, int fa) {
    dep[u] = dep[fa] + 1;
    dfn[u][0] = ++ dfn_;
    for (int j = 1; ; j ++) {
        int v = f[u][j - 1];
        f[u][j] = f[v][j - 1];
        if (!f[u][j]) break;
        fm[u][j] = min(fm[u][j - 1], fm[v][j - 1]);
        LG = max(LG, j);
    }
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) != fa) {
            f[v][0] = u, fm[v][0] = e[j].z;
            dfs(v, u);
        }
    }
    dfn[u][1] = dfn_;
}
inline int get_lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    int d = dep[u] - dep[v];
    for (int j = 0; d; j ++) {
        if (d & 1 << j) {
            d ^= 1 << j, u = f[u][j];
        }
    }
    if (u == v) return u;
    for (int j = LG; j >= 0; j --) {
        if (f[u][j] != f[v][j]) {
            u = f[u][j], v = f[v][j];
        }
    }
    return f[u][0];
}
inline int query_min(int u, int v) {
    int d = dep[v] - dep[u], res = INF32;
    for (int j = 0; d; j ++) {
        if (d & 1 << j) {
            res = min(res, fm[v][j]);
            d ^= 1 << j, v = f[v][j];
        }
    }
    return res;
}
inline bool is_ancestor(int u, int v) {
    return dfn[u][0] <= dfn[v][0] && dfn[v][0] <= dfn[u][1];
}
inline void connect(int u, int v) {
    bro[v] = son[u], son[u] = v;
    cof[v] = query_min(u, v);
}
void dp(int u) {
    g[u] = 0;
    for (int v = son[u]; v; v = bro[v]) {
        dp(v), g[u] += g[v];
    }
    if (col[u]) g[u] = cof[u];
    else if (u != 1 && g[u] > cof[u]) g[u] = cof[u];
}
void clear() {
    for (int i = 1; i <= K_; i ++) {
        int u = ver[i];
        bro[u] = 0, son[u] = 0;
        col[u] = 0, cof[u] = 0;
        ver[i] = 0;
    }
    K_ = K = 0;
}

int main() {
    N = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int(), z = read_int();
        e[j].y = y, e[j].z = z, e[j].next = elast[x], elast[x] = j ++;
        e[j].y = x, e[j].z = z, e[j].next = elast[y], elast[y] = j ++;
    }
    dfs(1, 0);
    for (M = read_int(); M --; ) {
        K = read_int();
        for (int i = 1; i <= K; i ++) {
            col[ver[i] = read_int()] = 1;
        }
        ver[++ K] = 1;
        sort(ver + 1, ver + 1 + K, [] (int i, int j) {
            return dfn[i][0] < dfn[j][0];
        });
        K_ = K = unique(ver + 1, ver + 1 + K) - ver - 1;
        s[s_top = 1] = ver[1];
        for (int i = 2; i <= K; i ++) {
            int x = get_lca(ver[i - 1], ver[i]), y = 0;
            for (; s_top && !is_ancestor(s[s_top], x); y = s[s_top --]) {
                if (y) connect(s[s_top], y);
            }
            if (y) connect(x, y);
            if (s[s_top] != x) s[++ s_top] = x, ver[++ K_] = x;
            s[++ s_top] = ver[i];
        }
        for (int y = 0; s_top; y = s[s_top --]) {
            if (y) connect(s[s_top], y);
        }
        dp(1);
        printf("%lld\n", g[1]);
        clear();
    }
    return 0;
}
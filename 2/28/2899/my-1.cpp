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

const int MAX_N = 500000 + 5;

int N, Q;
int a[MAX_N], c[MAX_N];
int elast[MAX_N];
int fath[MAX_N], depth[MAX_N], siz[MAX_N];
int son[MAX_N], anc[MAX_N], dfn[MAX_N][2], dfn_;
struct Edge {
    int y, next;
} e[MAX_N << 1];

void dfs_tcp_1(int u, int fa) {
    siz[u] = 1;
    fath[u] = fa;
    depth[u] = depth[fa] + 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_;
    dfn[u][0] = ++ dfn_;
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
    }
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
    dfn[u][1] = dfn_ + 1;
}
int get_lca(int u, int v) {
    while (anc[u] != anc[v]) {
        if (depth[anc[u]] > depth[anc[v]]) {
            u = fath[anc[u]];
        } else {
            v = fath[anc[v]];
        }
    }
    return depth[u] < depth[v] ? u : v;
}

void bit__init() {
    for (register int i = 1; i <= N; i ++) {
        c[dfn[i][0]] ^= a[i];
        c[dfn[i][1]] ^= a[i];
    }
    c[N + 1] = 0;
    for (register int i = 1; i <= N; i ++) {
        c[i] ^= c[i - 1];
    }
    for (register int i = N; i >= 1; i --) {
        c[i] ^= c[i & i - 1];
    }
}
void bit__modify(int pos, int val) {
    for (register int j = pos; j <= N; j += j & -j) {
        c[j] ^= val;
    }
}
int bit__query(int pos) {
    int res = 0;
    for (register int j = pos; j >= 1; j -= j & -j) {
        res ^= c[j];
    }
    return res;
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        e[j].y = y;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    bit__init();
    Q = read_int();
    while (Q --) {
        char op = read_char();
        for (; op < 'C'; op = read_char());
        int u = read_int();
        int v = read_int();
        if (op == 'C') {
            bit__modify(dfn[u][0], v ^ a[u]);
            bit__modify(dfn[u][1], v ^ a[u]);
            a[u] = v;
        } else {
            int w = get_lca(u, v), res = 0;
            res ^= bit__query(dfn[u][0]);
            res ^= bit__query(dfn[v][0]);
            res ^= bit__query(dfn[w][0]);
            res ^= fath[w] ? bit__query(dfn[fath[w]][0]) : 0;
            printf(res ? "Yes\n" : "No\n");
        }
    }
    return 0;
}
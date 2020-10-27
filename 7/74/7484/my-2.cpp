//树剖 + 打表

#include <bits/stdc++.h>

using namespace std;

typedef unsigned int u32;

const u32 BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline u32 read_u32() {
    u32 x = 0;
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

const u32 MAX_N = 100000 + 5;

u32 N, M, K;
u32 ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
u32 fath[MAX_N], dep[MAX_N], siz[MAX_N];
u32 son[MAX_N], anc[MAX_N], dfn[MAX_N], dfn_, id[MAX_N];
u32 f[MAX_N][85];

void dfs_tcp_1(u32 u, u32 fa) {
    fath[u] = fa;
    f[u][0] = u;
    for (register u32 k = 1, *fu = f[u], *fv = f[fath[u]]; k < K && k < 83; k ++) {
        fu[k] = fv[k - 1];
    }
    siz[u] = 1;
    dep[u] = dep[fa] + 1;
    for (u32 j = elast[u]; j; j = enext[j]) {
        u32 v = ey[j];
        if (v != fa) {
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(u32 u, u32 anc_) {
    anc[u] = anc_;
    dfn[u] = ++ dfn_;
    id[dfn_] = u;
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
    }
    for (u32 j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
}

int main() {
    register const u32 s1 = read_u32();
    register const u32 s2 = read_u32();
    N = read_u32();
    M = read_u32();
    K = read_u32();
    for (u32 i = 1, j = 1; i < N; i ++) {
        u32 x = read_u32();
        u32 y = read_u32();
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    register u32 ts = 0, ans = 0, mul = 1;
    if (K <= 83) {
        for (; M --; ) {
            register u32 x = (ts = (ts * s1 + s2) ^ ans) % N + 1;
            register u32 d = (ts = (ts * s1 + s2) ^ ans) % K;
            ans = ans + mul * f[x][d] + s2;
            mul *= s2;
        }
    } else {
        for (; M --; ) {
            register u32 x = (ts = (ts * s1 + s2) ^ ans) % N + 1;
            register u32 d = (ts = (ts * s1 + s2) ^ ans) % K, t;
            for (; x && (t = dfn[x] - dfn[anc[x]]) < d; d -= t + 1, x = fath[anc[x]]);
            t = x ? id[dfn[anc[x]] + t - d] : 0;
            ans = ans + mul * t + s2;
            mul *= s2;
        }
    }
    printf("%u\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
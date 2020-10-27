#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef __int128_t i128;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_i64() {
    i64 x = 0;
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

const int MAX_N = 200000 + 5;
const i64 INF64 = 1e18;

int N;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int fath[MAX_N], vis[MAX_N], siz[MAX_N], gc;
int nv, ver[MAX_N], nc, c[MAX_N];
i64 dis[MAX_N], p[MAX_N], q[MAX_N], len[MAX_N], f[MAX_N];

inline int check_cross(int i, int j, int k) {
    i128 tmp = (i128)(dis[j] - dis[i]) * (f[k] - f[i]) - (i128)(dis[k] - dis[i]) * (f[j] - f[i]);
    return tmp > 0 ? 1 : tmp < 0 ? -1 : 0;
}
inline int check_slope(int i, int j, i64 k) {
    i128 tmp = (f[j] - f[i]) - (i128)(dis[j] - dis[i]) * k;
    return tmp > 0 ? 1 : tmp < 0 ? -1 : 0;
}
void dfs_init(int u, int fa) {
    dis[u] += dis[fa];
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dfs_init(v, u);
        }
    }
}
void dfs_find_gc(int u, int fa, int n) {
    int ms = 0;
    siz[u] = 1;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (!vis[v] && v != fa) {
            dfs_find_gc(v, u, n);
            siz[u] += siz[v];
            ms = ms < siz[v] ? siz[v] : ms;
        }
    }
    ms = ms < n - siz[u] ? n - siz[u] : ms;
    gc = ms << 1 <= n ? u : gc;
}
void dfs_collect(int u, int fa) {
    ver[++ nv] = u;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (!vis[v] && v != fa) {
            dfs_collect(v, u);
        }
    }
}
void conq_solve(int u, int n, int anc) {
    if (n == 1) {
        return;
    }
    gc = 0, dfs_find_gc(u, 0, n);
    u = gc, vis[u] = 1;
    if (fath[u] && !vis[fath[u]]) {
        conq_solve(fath[u], siz[fath[u]] < siz[u] ? siz[fath[u]] : n - siz[u], anc);
        for (int v = fath[u]; v != anc && dis[u] - dis[v] <= len[u]; v = fath[v]) {
            f[u] = min(f[u], f[v] + (dis[u] - dis[v]) * p[u] + q[u]);
        }
    }
    nv = 0;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (!vis[v] && v != fath[u]) {
            dfs_collect(v, u);
        }
    }
    sort(ver + 1, ver + 1 + nv, [&] (int i, int j) {
        return dis[i] - len[i] > dis[j] - len[j];
    });
    nc = 0;
    for (int i = 1, v = u; i <= nv; i ++) {
        int vi = ver[i];
        for (; v != anc && dis[vi] - dis[v] <= len[vi]; v = fath[v]) {
            for (; nc > 1 && check_cross(v, c[nc], c[nc - 1]) <= 0; nc --);
            c[++ nc] = v;
        }
        if (nc) {
            int l = 1, r = nc;
            while (l < r) {
                int mid = l + r >> 1;
                if (check_slope(c[mid + 1], c[mid], p[vi]) < 0) {
                    r = mid;
                } else {
                    l = mid + 1;
                }
            }
            int vj = c[l];
            f[vi] = min(f[vi], f[vj] + (dis[vi] - dis[vj]) * p[vi] + q[vi]);
        }
    }
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (!vis[v] && v != fath[u]) {
            conq_solve(v, siz[v] < siz[u] ? siz[v] : n - siz[u], u);
        }
    }
}

int main() {
    N = read_i64();
    read_i64();
    for (int i = 2, j = 1; i <= N; i ++) {
        fath[i] = read_i64();
        dis[i] = read_i64();
        ey[j] = i;
        enext[j] = elast[fath[i]];
        elast[fath[i]] = j ++;
        ey[j] = fath[i];
        enext[j] = elast[i];
        elast[i] = j ++;
        p[i] = read_i64();
        q[i] = read_i64();
        len[i] = read_i64();
        f[i] = INF64;
    }
    dfs_init(1, 0);
    conq_solve(1, N, 0);
    for (int i = 2; i <= N; i ++) {
        printf("%lld\n", f[i]);
    }
    return 0;
}
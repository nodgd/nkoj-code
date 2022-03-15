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

int N;
int a[MAX_N], elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];
int gc, siz[MAX_N], vis[MAX_N], nu, nd; 
i64 wu[MAX_N], wd[MAX_N], ans;

void dfs_find_gc(int u, int fa, int n) {
    int ms = 0;
    siz[u] = 1;
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) != fa && !vis[v]) {
            dfs_find_gc(v, u, n);
            siz[u] += siz[v];
            ms = max(ms, siz[v]);
        }
    }
    ms = max(ms, n - siz[u]);
    if (ms << 1 <= n) gc = u;
}
void dfs_collect(int u, int fa, i64 su, i64 tu, i64 sd, i64 td) {
    if (!su) wu[++ nu] = tu;
    wd[++ nd] = sd;
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) != fa && !vis[v]) {
            i64 z = e[j].z, av = a[v];
            i64 nsu = max(su + z - av, 0ll), ntu = tu - z + av;
            i64 nsd = max(sd, -td + z), ntd = td - z + av;
            dfs_collect(v, u, nsu, ntu, nsd, ntd);
        }
    }
}
void update_answer(int ty) {
    sort(wu + 1, wu + 1 + nu);
    sort(wd + 1, wd + 1 + nd);
    long long res = 0;
    for (int i = 1, j = 1; i <= nu; i ++) {
        for (; j <= nd && wu[i] >= wd[j]; j ++);
        res += j - 1;
    }
    ans += ty * res;
}
void solve(int u, int n) {
    gc = 0, dfs_find_gc(u, 0, n);
    vis[u = gc] = 1;
    nu = nd = 0, dfs_collect(u, 0, 0, a[u], 0, 0);
    update_answer(1);
    for (int j = elast[u], v; j; j = e[j].next) {
        if (!vis[v = e[j].y]) {
            i64 z = e[j].z, av = a[v];
            i64 nsu = max(0 + z - av, 0ll), ntu = a[u] - z + av;
            i64 nsd = z, ntd = 0 - z + av;
            nu = nd = 0, dfs_collect(v, u, nsu, ntu, nsd, ntd);
            update_answer(-1);
            solve(v, siz[v] < siz[u] ? siz[v] : n - siz[u]);
        }
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int(), z = read_int();
        e[j].y = y, e[j].z = z, e[j].next = elast[x], elast[x] = j ++;
        e[j].y = x, e[j].z = z, e[j].next = elast[y], elast[y] = j ++;
    }
    solve(1, N);
    printf("%lld\n", ans - N);
    return 0;
}
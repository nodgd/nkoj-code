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

const int MAX_N = 100000 + 5;
const int INF32 = 999999999 + 999;

int N, K;
int c[MAX_N], f[MAX_N], ans[MAX_N];
int elast[MAX_N], vis[MAX_N], size[MAX_N], gc;
struct Edge {
    int y, z, next;
} e[MAX_N << 1];

void dfs_find_gc(int u, int fa, int n) {
    int ms = 0;
    size[u] = 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v] && v != fa) {
            dfs_find_gc(v, u, n);
            size[u] += size[v];
            ms = max(ms, size[v]);
        }
    }
    ms = max(ms, n - size[u]);
    gc = ms << 1 <= n ? u : gc;
}
void dfs_collect(int u, int fa, int dis, int ty) {
    int cu = c[u] ? c[u] : K;
    if (ty == 0) {
        f[cu] = min(f[cu], dis);
    } else if (ty == 1) {
        ans[u] = min(ans[u], f[c[u] + 1] + dis);
    } else {
        f[cu] = INF32;
    }
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v] && v != fa) {
            dfs_collect(v, u, dis + e[j].z, ty);
        }
    }
}
void solve(int u, int n) {
    dfs_find_gc(u, 0, n);
    vis[u = gc] = 1;
    dfs_collect(u, 0, 0, 0);
    dfs_collect(u, 0, 0, 1);
    dfs_collect(u, 0, 0, 2);
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v]) {
            solve(v, size[v] < size[u] ? size[v] : n - size[u]);
        }
    }
}

int main() {
    N = read_int();
    K = read_int();
    for (int i = 1; i <= N; i ++) {
        c[i] = read_int();
        ans[i] = INF32;
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        e[j].y = y;
        e[j].z = z;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].z = z;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    for (int i = 0; i <= K; i ++) {
        f[i] = INF32;
    }
    solve(1, N);
    for (int i = 1; i <= N; i ++) {
        printf("%d\n", ans[i]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
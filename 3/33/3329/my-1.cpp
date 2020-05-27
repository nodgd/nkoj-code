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

const int MAX_N = 200000 + 5;
const int MAX_K = 1000000 + 5;
const int INF32 = 999999999;

int N, K, ans;
int elast[MAX_N], vis[MAX_N], size[MAX_N], gc;
int m, dis[MAX_N], step[MAX_N], f[MAX_K];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];
inline void add_edge(int &j, int x, int y, int z) {
    e[j].y = y;
    e[j].z = z;
    e[j].next = elast[x];
    elast[x] = j ++;
    e[j].y = x;
    e[j].z = z;
    e[j].next = elast[y];
    elast[y] = j ++;
}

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
void dfs_collect(int u, int fa, int d, int s) {
    if (d > K) {
        return;
    }
    ans = min(ans, f[K - d] + s);
    m ++, dis[m] = d, step[m] = s;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v] && v != fa) {
            dfs_collect(v, u, d + e[j].z, s + 1);
        }
    }
}

void solve(int u, int n) {
    dfs_find_gc(u, 0, n);
    vis[u = gc] = 1;
    m = 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v]) {
            int mm = m;
            dfs_collect(v, u, e[j].z, 1);
            for (int k = mm + 1; k <= m; k ++) {
                f[dis[k]] = min(f[dis[k]], step[k]);
            }
        }
    }
    for (int i = 2; i <= m; i ++) {
        f[dis[i]] = INF32;
    }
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
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int() + 1;
        int y = read_int() + 1;
        int z = read_int();
        add_edge(j, x, y, z);
    }
    ans = N + 1;
    for (int i = 1; i <= K; i ++) {
        f[i] = INF32;
    }
    solve(1, N);
    printf("%d\n", ans > N ? -1 : ans);
    return 0;
}
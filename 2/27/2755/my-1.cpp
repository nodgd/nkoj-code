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

const int MAX_N = 30000 + 5;

int N, K, ans;
int elast[MAX_N], vis[MAX_N], size[MAX_N], g;
int A, a[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];

void add_edge(int &j, int x, int y, int z) {
    e[j].y = y;
    e[j].z = z;
    e[j].next = elast[x];
    elast[x] = j ++;
}
void clear_all() {
    for (int i = 1; i <= N; i ++) {
        elast[i] = 0;
        vis[i] = 0;
    }
    ans = 0;
}

void dfs_find_g(int u, int fa, int n) {
    size[u] = 1;
    int ms = 0;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v] && v != fa) {
            dfs_find_g(v, u, n);
            size[u] += size[v];
            ms = max(ms, size[v]);
        }
    }
    ms = max(ms, n - size[u]);
    g = ms << 1 <= n ? u : g;
}
void dfs_collect(int u, int fa, int dis) {
    a[++ A] = dis;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v] && v != fa) {
            dfs_collect(v, u, dis + e[j].z);
        }
    }
}
void solve(int u, int n) {
    g = 0, dfs_find_g(u, 0, n);
    vis[u = g] = 1;
    A = 0, dfs_collect(u, 0, 0);
    sort(a + 1, a + 1 + A);
    for (int i = 1, j = A; i < j; i ++) {
        for (; i < j && a[i] + a[j] > K; j --);
        ans += j - i;
    }
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v]) {
            A = 0, dfs_collect(v, u, e[j].z);
            sort(a + 1, a + 1 + A);
            for (int i = 1, j = A; i < j; i ++) {
                for (; i < j && a[i] + a[j] > K; j --);
                ans -= j - i;
            }
            solve(v, size[v] < size[u] ? size[v] : n - size[u]);
        }
    }
}

int main() {
    while (N = read_int()) {
        K = read_int();
        for (int i = 1, j = 1; i < N; i ++) {
            int x = read_int();
            int y = read_int();
            int z = read_int();
            add_edge(j, x, y, z);
            add_edge(j, y, x, z);
        }
        solve(1, N);
        printf("%d\n", ans);
        clear_all();
    }
    return 0;
}
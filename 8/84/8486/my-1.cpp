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
const int MAX_N = 1000000 + 5;

int N, go[MAX_N], goz[MAX_N];
int E, elast[MAX_N], ey[MAX_N << 1], ez[MAX_N << 1], enext[MAX_N << 1];
int n, p[MAX_N << 1], q[MAX_N << 1], qh, qt, vis[MAX_N], fath[MAX_N];
i64 f[MAX_N], g[MAX_N << 1], gs, ans, ans_sum;

void add_edge(int x, int y, int z) {
    ey[E] = y, ez[E] = z, enext[E] = elast[x], elast[x] = E ++;
    ey[E] = x, ez[E] = z, enext[E] = elast[y], elast[y] = E ++;
}
void dp(int u) {
    for (int j = elast[u], v; j; j = enext[j]) {
        if (!vis[v = ey[j]]) {
            vis[v] = 1, dp(v);
            ans = max(ans, f[u] + f[v] + ez[j]);
            f[u] = max(f[u], f[v] + ez[j]);
        }
    }
}
int main() {
    N = read_int(), E = 2;
    for (int i = 1; i <= N; i ++) {
        go[i] = read_int(), goz[i] = read_int();
        add_edge(i, go[i], goz[i]);
    }
    for (int i = 1, u, v; i <= N; i ++) {
        if (vis[i]) continue;
        for (u = i; !vis[u]; u = go[u]) vis[u] = 2;
        for (v = i; v != u; v = go[v]) vis[v] = 0;
        n = 0, ans = 0;
        do p[n ++] = v, v = go[v]; while (v != u);
        for (int j = 0; j < n; j ++) dp(p[j + n] = p[j]);
        for (int j = 0; j < n; j ++) g[j + 1] = g[j] + goz[p[j]];
        for (int j = 0; j < n; j ++) g[j + n + 1] = g[j + n] + goz[p[j]];
        qh = qt = 0;
        for (int j = 0; j < n + n; j ++) {
            for (; qh != qt && q[qh] == j - n; qh ++);
            if (qh != qt) ans = max(ans, f[p[j]] + g[j] + f[p[q[qh]]] - g[q[qh]]);
            for (; qh != qt && f[p[q[qt - 1]]] - g[q[qt - 1]] < f[p[j]] - g[j]; qt --);
            q[qt ++] = j;
        }
        ans_sum += ans;
    }
    printf("%lld\n", ans_sum);
    return 0;
}
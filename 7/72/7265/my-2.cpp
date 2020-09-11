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

int N, M;
int elast[MAX_N], qlast[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 1], q[MAX_N << 2];
int fath[MAX_N], d[MAX_N];
int f[MAX_N][2];
long long ans;

int get_fath(int u) {
    int v, t;
    for (v = fath[u]; v != fath[v]; v = fath[v]);
    for (t = fath[u]; u != v; fath[u] = v, u = t, t = fath[t]);
    return v;
}
void dfs_init(int u, int fa) {
    d[u] = d[fa] ^ 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dfs_init(v, u);
        }
    }
}
void dfs_tarjan(int u, int fa) {
    fath[u] = u;
    for (int j = qlast[u]; j; j = q[j].next) {
        int v = q[j].y;
        if (fath[v]) {
            v = get_fath(v);
            f[v][0] --;
            f[v][1] --;
        }
    }
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dfs_tarjan(v, u);
            fath[v] = u;
            ans += 1ll * v * f[v][0];
            f[u][1] += f[v][0];
            f[u][0] += f[v][1];
        }
    }
}

int main() {
    N = read_int();
    M = read_int();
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
    dfs_init(1, 0);
    for (int i = 1, j = 1; i <= M; i ++) {
        int u = read_int();
        int v = read_int();
        f[u][0] ++;
        f[v][d[u] ^ d[v] ^ 1] ++;
        q[j].y = v;
        q[j].next = qlast[u];
        qlast[u] = j ++;
        q[j].y = u;
        q[j].next = qlast[v];
        qlast[v] = j ++;
    }
    dfs_tarjan(1, 0);
    printf("%lld\n", ans);
    return 0;
}
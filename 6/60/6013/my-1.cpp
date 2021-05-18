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
const int P = 1000000007;

int N, M;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int fath[MAX_N], dep[MAX_N], siz[MAX_N], son[MAX_N], anc[MAX_N];
int deg[MAX_N], sdeg[MAX_N];
i64 udeg[MAX_N], ddeg[MAX_N];

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa, siz[u] = 1, dep[u] = dep[fa] + 1, sdeg[u] = deg[u];
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_tcp_1(v, u);
            sdeg[u] += sdeg[v];
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_;
    udeg[u] = sdeg[u] + udeg[fath[u]];
    ddeg[u] = (N << 1) - 2 - sdeg[u] + ddeg[fath[u]];
    if (son[u]) dfs_tcp_2(son[u], anc_);
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
}
int get_lca(int u, int v) {
    while (anc[u] != anc[v]) {
        if (dep[anc[u]] > dep[anc[v]]) {
            u = fath[anc[u]];
        } else {
            v = fath[anc[v]];
        }
    }
    return dep[u] < dep[v] ? u : v;
}

int main() {
    N = read_int(), M = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
        deg[x] ++, deg[y] ++;
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    for (int i = 1; i <= M; i ++) {
        int x = read_int(), y = read_int(), z = get_lca(x, y);
        i64 res = udeg[x] - udeg[z] + ddeg[y] - ddeg[z];
        printf("%lld\n", res % P);
    }
    return 0;
}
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

const int MAX_N = 1000000 + 5;

int N, Q;
int trs[MAX_N], trb[MAX_N], w[MAX_N], go[MAX_N];
int fath[MAX_N], siz[MAX_N], dep[MAX_N], son[MAX_N], anc[MAX_N];

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa, siz[u] = 1, dep[u] = dep[fa] + 1;
    for (int v = trs[u]; v; v = trb[v]) {
        dfs_tcp_1(v, u);
        siz[u] += siz[v];
        son[u] = siz[son[u]] < siz[v] ? v : son[u];
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_;
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
    }
    for (int v = trs[u]; v; v = trb[v]) {
        if (v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
}
inline int get_lca(int u, int v) {
    while (anc[u] != anc[v]) {
        if (dep[anc[u]] > dep[anc[v]]) {
            u = fath[anc[u]];
        } else {
            v = fath[anc[v]];
        }
    }
    return dep[u] < dep[v] ? u : v;
}
int gogo(int u) {
    return go[u] == u ? u : go[u] = gogo(go[u]);
}
bool gogogo(int u, int k, int d) {
    while (dep[u = gogo(u)] > d && k) {
        if (k >= w[u]) {
            k -= w[u], w[u] = 0, go[u] = fath[u];
        } else {
            w[u] -= k, k = 0;
        }
    }
    return dep[u] <= d;
}

int main() {
    N = read_int(), Q = read_int();
    dep[1] = 1;
    for (int i = 2; i <= N; i ++) {
        int fa = read_int();
        trb[i] = trs[fa];
        trs[fa] = i;
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    w[1] = INT_MAX;
    for (int i = 2; i <= N; i ++) {
        w[i] = read_int();
    }
    for (int i = 1; i <= N; i ++) {
        go[i] = i;
    }
    for (int i = 1; i <= Q; i ++) {
        int u = read_int();
        int v = read_int();
        int k = read_int();
        int d = dep[get_lca(u, v)];
        u = gogogo(u, k, d);
        v = gogogo(v, k, d);
        printf(u && v ? "Yes\n" : "No\n");
    }
    return 0;
}
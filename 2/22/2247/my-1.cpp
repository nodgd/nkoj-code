#include <stdio.h>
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

int N, M;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int fath[MAX_N], size[MAX_N], depth[MAX_N], son[MAX_N], anc[MAX_N];
int dfi[MAX_N][2], dfi_, s[MAX_N];

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa;
    size[u] = 1;
    depth[u] = depth[fa] + 1;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dfs_tcp_1(v, u);
            size[u] += size[v];
            son[u] = size[son[u]] < size[v] ? v : son[u];
        }
    }
}

void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_;
    dfi[u][0] = ++ dfi_;
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
    }
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != son[u] && v != fath[u]) {
            dfs_tcp_2(v, v);
        }
    }
    dfi[u][1] = dfi_;
}

int get_lca(int u, int v) {
    while (anc[u] != anc[v]) {
        if (depth[anc[u]] > depth[anc[v]]) {
            u = fath[anc[u]];
        } else {
            v = fath[anc[v]];
        }
    }
    return depth[u] < depth[v] ? u : v;
}

void modify_one(int u, int val) {
    for (int j = dfi[u][0]; j <= N; j += j & -j) {
        s[j] += val;
    }
}

void modify(int u, int v) {
    int w = get_lca(u, v);
    modify_one(u, 1);
    modify_one(v, 1);
    modify_one(w, -2);
}

int query(int u, int v) {
    if (fath[u] != v) {
        swap(u, v);
    }
    v = 0;
    for (int j = dfi[u][1]; j >= 1; j -= j & -j) {
        v += s[j];
    }
    for (int j = dfi[u][0] - 1; j >= 1; j -= j & -j) {
        v -= s[j];
    }
    return v;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    for (int i = 1; i <= M; i ++) {
        char op = read_char();
        while (op < 'A') {
            op = read_char();
        }
        int u = read_int();
        int v = read_int();
        if (op == 'P') {
            modify(u, v);
        } else {
            int res = query(u, v);
            printf("%d\n", res);
        }
    }
    return 0;
}
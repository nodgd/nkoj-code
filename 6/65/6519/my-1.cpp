#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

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

char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_int64(i64 x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}

const int MAX_N = 1000000 + 5;

int N, M;
int tr_son[MAX_N], tr_bro[MAX_N], a[MAX_N];
int fath[MAX_N], depth[MAX_N], size[MAX_N], son[MAX_N], anc[MAX_N];
int dfi[MAX_N][2], dfi_;
i64 s0[MAX_N], s[MAX_N][2];

void dfs_tcp_1(int u, int fa) {
    size[u] = 1;
    fath[u] = fa;
    depth[u] = depth[fa] + 1;
    for (int v = tr_son[u]; v; v = tr_bro[v]) {
        dfs_tcp_1(v, u);
        size[u] += size[v];
        son[u] = size[son[u]] < size[v] ? v : son[u];
    }
}

void dfs_tcp_2(int u, int anc_) {
    dfi[u][0] = ++ dfi_;
    anc[u] = anc_;
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
    }
    for (int v = tr_son[u]; v; v = tr_bro[v]) {
        if (v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
    dfi[u][1] = dfi_;
}

inline int get_lca(int u, int v) {
    while (anc[u] != anc[v]) {
        if (depth[anc[u]] > depth[anc[v]]) {
            u = fath[anc[u]];
        } else {
            v = fath[anc[v]];
        }
    }
    return depth[u] < depth[v] ? u : v;
}

//u到根链上每个节点+=x
void modify_one(int u, int x) {
    i64 y = 1ll * x * depth[u];
    for (int j = dfi[u][0]; j <= N; j += j & -j) {
        s[j][0] += x;
        s[j][1] += y;
    }
}

//u到v链上每个节点+=x
void modify(int u, int v, int x) {
    int lca = get_lca(u, v);
    modify_one(u, x);
    modify_one(v, x);
    modify_one(lca, -x);
    if (fath[lca]) {
        modify_one(fath[lca], -x);
    }
}

//查询u子树的权值和
i64 query(int u) {
    i64 res0 = 0, res1 = 0;
    for (int j = dfi[u][1]; j >= 1; j -= j & -j) {
        res0 += s[j][0];
        res1 += s[j][1];
    }
    for (int j = dfi[u][0] - 1; j >= 1; j -= j & -j) {
        res0 -= s[j][0];
        res1 -= s[j][1];
    }
    res1 -= res0 * (depth[u] - 1);
    res1 += s0[dfi[u][1]] - s0[dfi[u][0] - 1];
    return res1;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 2; i <= N; i ++) {
        int fa = read_int();
        tr_bro[i] = tr_son[fa];
        tr_son[fa] = i;
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    for (int i = 1; i <= N; i ++) {
        s0[dfi[i][0]] = a[i];
    }
    for (int i = 1; i <= N; i ++) {
        s0[i] += s0[i - 1];
    }
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        if (op == 1) {
            int u = read_int();
            int v = read_int();
            int x = read_int();
            modify(u, v, x);
        } else {
            int u = read_int();
            i64 res = query(u);
            write_int64(res);
            write_char('\n');
        }
    }
    write_flush();
    return 0;
}
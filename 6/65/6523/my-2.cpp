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
int fath[MAX_N], depth[MAX_N], size[MAX_N], son[MAX_N], anc[MAX_N], len[MAX_N];
int dfi[MAX_N], dfi_;
i64 s[MAX_N][2];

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
    anc[u] = anc_;
    len[anc_] ++;
    dfi[u] = ++ dfi_;
    s[dfi_][0] = a[u];
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
    }
    for (int v = tr_son[u]; v; v = tr_bro[v]) {
        if (v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
}

inline void modify_one(int b, int n, int l, int r, int x) {
    auto sb = s + -- b;
    l -= b;
    r -= b;
    register i64 xl = 1ll * x * l;
    register i64 xr = 1ll * x * (r + 1);
    for (register int j = l; j <= n; j += j & -j) {
        sb[j][0] += x;
        sb[j][1] += xl;
    }
    for (register int j = r + 1; j <= n; j += j & -j) {
        sb[j][0] -= x;
        sb[j][1] -= xr;
    }
}

//u,v链上每个节点权值+=x
void modify(int u, int v, int x) {
    while (anc[u] != anc[v]) {
        if (depth[anc[u]] < depth[anc[v]]) {
            swap(u, v);
        }
        modify_one(dfi[anc[u]], len[anc[u]], dfi[anc[u]], dfi[u], x);
        u = fath[anc[u]];
    }
    if (depth[u] < depth[v]) {
        swap(u, v);
    }
    modify_one(dfi[anc[u]], len[anc[u]], dfi[v], dfi[u], x);
}

inline i64 query_one(int b, int l, int r) {
    auto sb = s + -- b;
    l -= b;
    r -= b;
    i64 res = 0;
    register i64 res0 = 0, res1 = 0;
    for (register int j = r; j >= 1; j -= j & -j) {
        res0 += sb[j][0];
        res1 += sb[j][1];
    }
    res += res0 * (r + 1) - res1;
    res0 = res1 = 0;
    for (register int j = l - 1; j >= 1; j -= j & -j) {
        res0 += sb[j][0];
        res1 += sb[j][1];
    }
    res -= res0 * l - res1;
    return res;
}

//查询u到v链的权值和
i64 query(int u, int v) {
    i64 res = 0;
    while (anc[u] != anc[v]) {
        if (depth[anc[u]] < depth[anc[v]]) {
            swap(u, v);
        }
        res += query_one(dfi[anc[u]], dfi[anc[u]], dfi[u]);
        u = fath[anc[u]];
    }
    if (depth[u] < depth[v]) {
        swap(u, v);
    }
    res += query_one(dfi[anc[u]], dfi[v], dfi[u]);
    return res;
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
        if (anc[i] == i) {
            auto sb = s + dfi[i] - 1;
            int n = len[i];
            sb[1][1] = sb[1][0];
            for (int j = 2; j <= n; j ++) {
                sb[j][1] = sb[j - 1][1] + (sb[j][0] - sb[j - 1][0]) * j;
            }
            for (int j = n; j >= 2; j --) {
                if (j & j - 1) {
                    sb[j][0] -= sb[j & j - 1][0];
                    sb[j][1] -= sb[j & j - 1][1];
                }
            }
        }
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
            int v = read_int();
            i64 res = query(u, v);
            write_int64(res);
            write_char('\n');
        }
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
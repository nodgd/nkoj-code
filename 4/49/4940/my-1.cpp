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
const int MAX_SEG = 1 << 18 | 5;
const int INF32 = 1e9 + 1e3;

int N, M, Root;
int a[MAX_N], c[MAX_N][2], revc[MAX_N];

int fath[MAX_N], depth[MAX_N], siz[MAX_N];
int son[MAX_N], anc[MAX_N];
int dfn[MAX_N][2], dfn_, tid[MAX_N];

void dfs_tcp_1(int u) {
    siz[u] = 1;
    depth[u] = depth[fath[u]] + 1;
    for (int j = 0; j < 2; j ++) {
        int v = c[u][j];
        if (v) {
            dfs_tcp_1(v);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_;
    dfn[u][0] = ++ dfn_;
    tid[dfn_] = u;
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
    }
    for (int j = 0; j < 2; j ++) {
        int v = c[u][j];
        if (v && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
    dfn[u][1] = dfn_;
}

struct SegmentNode {
    int dd, du, ud, uu, lazy;
    inline void clear() {
        dd = ud = INF32;
        du = uu = -INF32;
    }
    inline void reset(int u) {
        clear();
        if (u == c[fath[u]][lazy ^ 0]) {
            ud = uu = a[fath[u]];
        } else if (u == c[fath[u]][lazy ^ 1]) {
            dd = du = a[fath[u]];
        }
    }
    inline void reverse() {
        swap(dd, ud);
        swap(du, uu);
        lazy ^= 1;
    }
} node[MAX_SEG], qres;
inline SegmentNode operator + (const SegmentNode &a, const SegmentNode &b) {
    SegmentNode c;
    c.dd = min(a.dd, b.dd);
    c.du = max(a.du, b.du);
    c.ud = min(a.ud, b.ud);
    c.uu = max(a.uu, b.uu);
    c.lazy = 0;
    return c;
}
inline void segment_update(int i) {
    node[i] = node[i << 1] + node[i << 1 | 1];
}
inline void segment_pushdown(int i) {
    node[i].lazy ^= 1;
    node[i << 1].reverse();
    node[i << 1 | 1].reverse();
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i].reset(tid[l]);
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
}
void segment_modify(int i, int l, int r, int pos) {
    if (l == r) {
        node[i].reset(tid[l]);
        return;
    }
    if (node[i].lazy) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1;
    if (pos <= mid) {
        segment_modify(i << 1, l, mid, pos);
    } else {
        segment_modify(i << 1 | 1, mid + 1, r, pos);
    }
    segment_update(i);  
}
void segment_reverse(int i, int l, int r, int ml, int mr) {
    if (ml <= l && r <= mr) {
        node[i].reverse();
        return;
    }
    if (node[i].lazy) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_reverse(i << 1, l, mid, ml, mr);
    }
    if (mid + 1 <= mr) {
        segment_reverse(i << 1 | 1, mid + 1, r, ml, mr);
    }
    segment_update(i);
}
void segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        qres = qres + node[i];
        return;
    }
    if (node[i].lazy) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1;
    if (ql <= mid) {
        segment_query(i << 1, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        segment_query(i << 1 | 1, mid + 1, r, ql, qr);
    }
}

void op_modify(int u, int v) {
    a[u] = v;
    if (v = c[u][0]) {
        segment_modify(1, 1, N, dfn[v][0]);
    }
    if (v = c[u][1]) {
        segment_modify(1, 1, N, dfn[v][0]);
    }
}
void op_reverse(int u) {
    if (dfn[u][0] < dfn[u][1]) {
        segment_reverse(1, 1, N, dfn[u][0] + 1, dfn[u][1]);
    }
}
int op_query(int u) {
    int au = a[u];
    qres.clear();
    while (u && qres.du < au && au < qres.ud) {
        segment_query(1, 1, N, dfn[anc[u]][0], dfn[u][0]);
        u = fath[anc[u]];
    }
    return qres.du < au && au < qres.ud;
}
int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        if (c[i][0] = read_int()) {
            fath[c[i][0]] = i;
        }
        if (c[i][1] = read_int()) {
            fath[c[i][1]] = i;
        }
    }
    for (Root = 1; fath[Root]; Root ++);
    dfs_tcp_1(Root);
    dfs_tcp_2(Root, Root);
    segment_build(1, 1, N);
    while (M --) {
        int op = read_int();
        int u = read_int();
        if (op == 1) {
            int x = read_int();
            op_modify(u, x);
        } else if (op == 2) {
            op_reverse(u);
        } else {
            int res = op_query(u);
            printf(res ? "YES\n" : "NO\n");
        }
    }
    return 0;
}
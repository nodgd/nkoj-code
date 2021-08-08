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

int N, M;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int fath[MAX_N], dep[MAX_N], siz[MAX_N], son[MAX_N];
int anc[MAX_N], dfn[MAX_N], dfn_;
void dfs_tcp_1(int u, int fa) {
    fath[u] = fa, dep[u] = dep[fa] + 1, siz[u] = 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_, dfn[u] = ++ dfn_;
    if (son[u]) dfs_tcp_2(son[u], anc_);
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
}

int color_;
struct SegmentNode {
    int cl, cr, cc, lz;
    void cover(int c) {
        cl = cr = lz = c, cc = 1;
    }
} node[MAX_SEG], zero_;
SegmentNode operator + (const SegmentNode &a, const SegmentNode &b) {
    SegmentNode c;
    c.cl = a.cl, c.cr = b.cr, c.lz = 0;
    c.cc = a.cc + b.cc - (a.cr == b.cl);
    return c;
}
void segment_pushdown(int i) {
    int lz = node[i].lz;
    node[i].lz = 0;
    node[i << 1].cover(lz);
    node[i << 1 | 1].cover(lz);
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i].cover(l);
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        node[i] = node[i << 1] + node[i << 1 | 1];
    }
}
void segment_modify(int i, int l, int r, int ml, int mr) {
    if (ml <= l && r <= mr) return node[i].cover(color_);
    if (node[i].lz) segment_pushdown(i);
    if (ml <= l + r >> 1) segment_modify(i << 1, l, l + r >> 1, ml, mr);
    if (l + r >> 1 < mr) segment_modify(i << 1 | 1, l + r + 2 >> 1, r, ml, mr);
    node[i] = node[i << 1] + node[i << 1 | 1];
}
void segment_query(int i, int l, int r, int ql, int qr, SegmentNode &qres) {
    if (ql <= l && r <= qr || node[i].lz) { qres = node[i] + qres; return; }
    if (l + r >> 1 < qr) segment_query(i << 1 | 1, l + r + 2 >> 1, r, ql, qr, qres);
    if (ql <= l + r >> 1) segment_query(i << 1, l, l + r >> 1, ql, qr, qres);
}

void op_modify(int u, int v) {
    for (color_ ++; anc[u] != anc[v]; u = fath[anc[u]]) {
        if (dep[anc[u]] < dep[anc[v]]) swap(u, v);
        segment_modify(1, 1, N, dfn[anc[u]], dfn[u]);
    }
    if (dep[u] < dep[v]) swap(u, v);
    segment_modify(1, 1, N, dfn[v], dfn[u]);
}
int op_query(int u, int v) {
    int dis = dep[u] + dep[v];
    SegmentNode ur = zero_, vr = zero_;
    while (anc[u] != anc[v]) {
        if (dep[anc[u]] > dep[anc[v]]) {
            segment_query(1, 1, N, dfn[anc[u]], dfn[u], ur);
            u = fath[anc[u]];
        } else {
            segment_query(1, 1, N, dfn[anc[v]], dfn[v], vr);
            v = fath[anc[v]];
        }
    }
    if (dep[u] > dep[v]) {
        segment_query(1, 1, N, dfn[v], dfn[u], ur);
        dis -= dep[v] << 1;
    } else {
        segment_query(1, 1, N, dfn[u], dfn[v], vr);
        dis -= dep[u] << 1;
    }
    swap(ur.cl, ur.cr), ur = ur + vr;
    return dis - (ur.cc - 2) - 1;
}
int main() {
    for (int T = read_int(); T --; ) {
        N = read_int(), M = read_int();
        for (int i = 1, j = 1; i < N; i ++) {
            int x = read_int(), y = read_int();
            ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
            ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
        }
        dfs_tcp_1(1, 0);
        dfs_tcp_2(1, 1);
        segment_build(1, 1, N);
        color_ = N;
        for (int i = 1; i <= M; i ++) {
            int op = read_int(), u = read_int(), v = read_int();
            if (op == 1) {
                op_modify(u, v);
            } else {
                int res = op_query(u, v);
                printf("%d\n", res);
                fflush(stdout);
            }
        }
        for (int i = 1; i <= N; i ++) elast[i] = 0;
        for (int i = 1; i <= N; i ++) son[i] = 0;
        dfn_ = 0;
    }
    return 0;
}

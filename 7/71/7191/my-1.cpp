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
const int MAX_SEG = 1 << 20 | 5;
const int INF32 = 1e9;

int N, M;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int fath[MAX_N], siz[MAX_N], dep[MAX_N], son[MAX_N], anc[MAX_N], dfn[MAX_N], dfn_;
struct SegmentNode {
    int uc, um, dm, lz;
    inline void modify(int v) {
        if (v == 1) um = lz, dm = -INF32, uc = 1;
        else if (v == -1) dm = lz, um = INF32, uc = 0;
        else if (v == 0) um = INF32, dm = -INF32, uc = 0;
    }
    inline void add(int v) {
        um += v, dm += v, lz += v;
    }
} node[MAX_SEG];

#define mid (l + r >> 1)
void segment_update(int i) {
    SegmentNode &a = node[i], &b = node[i << 1], &c = node[i << 1 | 1];
    a.uc = b.uc + c.uc;
    a.um = min(b.um, c.um) + a.lz;
    a.dm = max(b.dm, c.dm) + a.lz;
}
void segment_build(int i, int l, int r) {
    node[i].um = INF32, node[i].dm = -INF32;
    if (l == r) return;
    segment_build(i << 1, l, mid);
    segment_build(i << 1 | 1, mid + 1, r);
    segment_update(i);
}
void segment_modify(int i, int l, int r, int mp, int mv) {
    if (l == r) return node[i].modify(mv);
    mp <= mid ?
    segment_modify(i << 1, l, mid, mp, mv) :
    segment_modify(i << 1 | 1, mid + 1, r, mp, mv);
    segment_update(i);
}
void segment_add(int i, int l, int r, int ml, int mr, int mv) {
    if (ml <= l && r <= mr) return node[i].add(mv);
    if (ml <= mid) segment_add(i << 1, l, mid, ml, mr, mv);
    if (mid < mr) segment_add(i << 1 | 1, mid + 1, r, ml, mr, mv);
    segment_update(i);
}
int segment_uminpos(int i, int l, int r, int um) {
    for (; l < r; (um -= node[i].lz) == node[i << 1].um ? (i = i << 1, r = mid) : (i = i << 1 | 1, l = mid + 1));
    return l;
}
int segment_dmaxpos(int i, int l, int r, int dm) {
    for (; l < r; (dm -= node[i].lz) == node[i << 1].dm ? (i = i << 1, r = mid) : (i = i << 1 | 1, l = mid + 1));
    return l;
}
#undef mid

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa, siz[u] = 1, dep[u] = dep[fa] + 1;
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

int main() {
    N = read_int();
    for (int i = 1, j = 2; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    segment_build(1, 1, N);
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int op = 3 - 2 * read_int(), u = read_int();
        for (int v = u; v; v = fath[anc[v]]) {
            segment_add(1, 1, N, dfn[anc[v]], dfn[v], op);
        }
        segment_modify(1, 1, N, dfn[u], op == 1 ? -1 : 0);
        if (node[1].um < node[1].dm) {
            int p = segment_uminpos(1, 1, N, node[1].um);
            int q = segment_dmaxpos(1, 1, N, node[1].dm);
            segment_modify(1, 1, N, p, -1);
            segment_modify(1, 1, N, q, 1);
        }
        if (node[1].uc > node[1].dm && node[1].uc) {
            int p = segment_uminpos(1, 1, N, node[1].um);
            segment_modify(1, 1, N, p, -1);
        }
        if (node[1].uc < node[1].dm) {
            int q = segment_dmaxpos(1, 1, N, node[1].dm);
            segment_modify(1, 1, N, q, 1);
        }
        printf("%d\n", node[1].uc);
    }
    return 0;
}
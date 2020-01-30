#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long u64;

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
inline u64 read_u64() {
    u64 x = 0;
    char ch = read_char();
    while (ch < '0' || ch > '9') {
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return x;
}

const int MAX_N = 100000 + 5;
const int MAX_SEG = 1 << 18 | 5;

int N, M, K;
u64 a[MAX_N][2];
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int fath[MAX_N], size[MAX_N], depth[MAX_N];
int son[MAX_N], anc[MAX_N], dfi[MAX_N], dfi_, old_id[MAX_N];

struct SegmentNode {
    u64 lr[2], rl[2];
    SegmentNode() {
        lr[0] = 0;
        lr[1] = ~0ull;
        rl[0] = 0;
        rl[1] = ~0ull;
    }
};
SegmentNode node[MAX_SEG];

SegmentNode operator + (const SegmentNode &a, const SegmentNode &b) {
    SegmentNode c;
    c.lr[0] = a.lr[0] & b.lr[1] | ~a.lr[0] & b.lr[0];
    c.lr[1] = a.lr[1] & b.lr[1] | ~a.lr[1] & b.lr[0];
    c.rl[0] = b.rl[0] & a.rl[1] | ~b.rl[0] & a.rl[0];
    c.rl[1] = b.rl[1] & a.rl[1] | ~b.rl[1] & a.rl[0];
    return c;
}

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
    dfi[u] = ++ dfi_;
    old_id[dfi_] = u;
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
    }
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != son[u] && v != fath[u]) {
            dfs_tcp_2(v, v);
        }
    }
}

void segment_build(int i, int l, int r) {
    if (l == r) {
        int k = old_id[l];
        node[i].lr[0] = a[k][0];
        node[i].lr[1] = a[k][1];
        node[i].rl[0] = a[k][0];
        node[i].rl[1] = a[k][1];
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        node[i] = node[i << 1] + node[i << 1 | 1];
    }
//    printf("node[i=%d,l=%d,r=%d]=", i, l, r);
//    node[i].print();
//    printf("\n");
}

void segment_modify(int i, int l, int r, int pos) {
    if (l == r) {
        int k = old_id[l];
        node[i].lr[0] = a[k][0];
        node[i].lr[1] = a[k][1];
        node[i].rl[0] = a[k][0];
        node[i].rl[1] = a[k][1];
        return;
    }
    int mid = l + r >> 1;
    if (pos <= mid) {
        segment_modify(i << 1, l, mid, pos);
    } else {
        segment_modify(i << 1 | 1, mid + 1, r, pos);
    }
    node[i] = node[i << 1] + node[i << 1 | 1];
}

SegmentNode segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return node[i];
    }
    SegmentNode res;
    int mid = l + r >> 1;
    if (ql <= mid) {
        res = res + segment_query(i << 1, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        res = res + segment_query(i << 1 | 1, mid + 1, r, ql, qr);
    }
    return res;
}

u64 tcp_query(int x, int y, u64 z) {
    SegmentNode fx, fy;
    while (anc[x] != anc[y]) {
        if (depth[anc[x]] > depth[anc[y]]) {
            fx = segment_query(1, 1, N, dfi[anc[x]], dfi[x]) + fx;
            x = fath[anc[x]];
        } else {
            fy = segment_query(1, 1, N, dfi[anc[y]], dfi[y]) + fy;
            y = fath[anc[y]];
        }
    }
    if (depth[x] > depth[y]) {
        fx = segment_query(1, 1, N, dfi[y], dfi[x]) + fx;
    } else {
        fy = segment_query(1, 1, N, dfi[x], dfi[y]) + fy;
    }
    u64 f0 = fx.rl[0] & fy.lr[1] | ~fx.rl[0] & fy.lr[0];
    u64 f1 = fx.rl[1] & fy.lr[1] | ~fx.rl[1] & fy.lr[0];
    u64 res = 0;
    for (int i = K - 1; i >= 0; i --) {
        if (z >> i & 1) {
            res |= (f0 | f1) & 1ull << i;
            z = (f0 | ~f1) >> i & 1 ? ~0ull : z;
        } else {
            res |= f0 & 1ull << i;
        }
    }
    return res;
}

int main () {
    N = read_int();
    M = read_int();
    K = read_int();
    for (int i = 1; i <= N; i ++) {
        int op = read_int();
        u64 x = read_u64();
        if (op == 1) {
            a[i][0] = 0;
            a[i][1] = x;
        } else if (op == 2) {
            a[i][0] = x;
            a[i][1] = ~0ull;
        } else if (op == 3) {
            a[i][0] = x;
            a[i][1] = ~x;
        }
    }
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
    segment_build(1, 1, N);
    for (int i = 1; i <= M; i ++) {
        int q = read_int();
        if (q == 1) {
            int x = read_int();
            int y = read_int();
            u64 z = read_u64();
            u64 res = tcp_query(x, y, z);
            printf("%llu\n", res);
        } else {
            int x = read_int();
            int y = read_int();
            u64 z = read_u64();
            if (y == 1) {
                a[x][0] = 0;
                a[x][1] = z;
            } else if (y == 2) {
                a[x][0] = z;
                a[x][1] = ~0ull;
            } else {
                a[x][0] = z;
                a[x][1] = ~z;
            }
            segment_modify(1, 1, N, dfi[x]);
        }
    }
    return 0;
}
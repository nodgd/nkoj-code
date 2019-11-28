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

const int MAX_N = 200000 + 5;
const int MAX_SEG = 1 << 19 | 5;
const int INF32 = 999999999;

int N, Q;
int a0[MAX_N], a[MAX_N];
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int fath[MAX_N], size[MAX_N], depth[MAX_N], son[MAX_N], anc[MAX_N];
int lid[MAX_N], total_id;

struct SegmentNode {
    int mi, ma, lr, rl;
    void reset(int val) {
        if (val >= 0) {
            ma = val;
            mi = val;
            lr = 0;
            rl = 0;
        } else {
            ma = -INF32;
            mi = INF32;
            lr = 0;
            rl = 0;
        }
    }
};
SegmentNode node[MAX_SEG];

SegmentNode operator + (const SegmentNode &a, const SegmentNode &b) {
    SegmentNode c;
    c.mi = min(a.mi, b.mi);
    c.ma = max(a.ma, b.ma);
    c.lr = max(max(a.lr, b.lr), -a.mi + b.ma);
    c.rl = max(max(a.rl, b.rl), -b.mi + a.ma);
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
    lid[u] = ++ total_id;
    a[total_id] = a0[u];
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
    }
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
}

void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i].reset(a[l]);
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        node[i] = node[i << 1] + node[i << 1 | 1];
    }
}

void segment_modify(int i, int l, int r, int mp, int mv) {
    if (l == r) {
        node[i].ma = mv;
        node[i].mi = mv;
        node[i].lr = 0;
        node[i].rl = 0;
        return;
    }
    int mid = l + r >> 1;
    if (mp <= mid) {
        segment_modify(i << 1, l, mid, mp, mv);
    } else {
        segment_modify(i << 1 | 1, mid + 1, r, mp, mv);
    }
    node[i] = node[i << 1] + node[i << 1 | 1];
}

SegmentNode segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return node[i];
    }
    SegmentNode res;
    res.reset(-1);
    int mid = l + r >> 1;
    if (ql <= mid) {
        res = segment_query(i << 1, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        res = res + segment_query(i << 1 | 1, mid + 1, r, ql, qr);
    }
    return res;
}

int tcp_query(int x, int y) {
    SegmentNode res_x, res_y;
    res_x.reset(-1);
    res_y.reset(-1);
    while (anc[x] != anc[y]) {
        if (depth[anc[x]] > depth[anc[y]]) {
            res_x = segment_query(1, 1, N, lid[anc[x]], lid[x]) + res_x;
            x = fath[anc[x]];
        } else {
            res_y = segment_query(1, 1, N, lid[anc[y]], lid[y]) + res_y;
            y = fath[anc[y]];
        }
    }
    if (depth[x] > depth[y]) {
        res_x = segment_query(1, 1, N, lid[y], lid[x]) + res_x;
    } else {
        res_y = segment_query(1, 1, N, lid[x], lid[y]) + res_y;
    }
    return max(max(res_x.rl, res_y.lr), -res_x.mi + res_y.ma);
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a0[i] = read_int();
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
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        int op = read_int();
        int x = read_int();
        int y = read_int();
        if (op == 0) {
            segment_modify(1, 1, N, lid[x], y);
        } else {
            int res = tcp_query(x, y);
            printf("%d\n", res);
        }
    }
    return 0;
}
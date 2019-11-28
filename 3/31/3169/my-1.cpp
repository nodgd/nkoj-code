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

int N, Root, Q;
int a0[MAX_N];
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int fath[MAX_N], size[MAX_N], depth[MAX_N], son[MAX_N], anc[MAX_N];
int lid[MAX_N], rid[MAX_N], total_id, idu[MAX_N];

struct SegmentNode {
    int mi, ma, lr, rl, lazy;
    void reset(int val) {
        if (val >= 0) {
            ma = val;
            mi = val;
            lr = 0;
            rl = 0;
            lazy = val;
        } else {
            ma = -INF32;
            mi = INF32;
            lr = 0;
            rl = 0;
            lazy = -1;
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
    c.lazy = -1;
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
    idu[total_id] = u;
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
    }
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
    rid[u] = total_id;
}

void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i].reset(a0[idu[l]]);
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        node[i] = node[i << 1] + node[i << 1 | 1];
    }
}

inline void segment_pushdown(int i) {
    int ls = i << 1;
    int rs = i << 1 | 1;
    int lz = node[i].lazy;
    node[i].lazy = -1;
    node[ls].reset(lz);
    node[rs].reset(lz);
}

void segment_modify(int i, int l, int r, int ml, int mr, int mv) {
    if (ml <= l && r <= mr) {
        node[i].ma = mv;
        node[i].mi = mv;
        node[i].lr = 0;
        node[i].rl = 0;
        node[i].lazy = mv;
        return;
    }
    if (node[i].lazy != -1) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_modify(i << 1, l, mid, ml, mr, mv);
    }
    if (mid + 1 <= mr) {
        segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mv);
    }
    node[i] = node[i << 1] + node[i << 1 | 1];
}

SegmentNode segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return node[i];
    }
    if (node[i].lazy != -1) {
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

void tcp_path_modify(int x, int y, int v) {
    while (anc[x] != anc[y]) {
        if (depth[anc[x]] > depth[anc[y]]) {
            segment_modify(1, 1, N, lid[anc[x]], lid[x], v);
            x = fath[anc[x]];
        } else {
            segment_modify(1, 1, N, lid[anc[y]], lid[y], v);
            y = fath[anc[y]];
        }
    }
    if (depth[x] > depth[y]) {
        segment_modify(1, 1, N, lid[y], lid[x], v);
    } else {
        segment_modify(1, 1, N, lid[x], lid[y], v);
    }
}

void tcp_subtree_modify(int x, int v) {
    if (x == Root) {
        segment_modify(1, 1, N, 1, N, v);
    } else if (lid[x] <= lid[Root] && rid[Root] <= rid[x]) {
        int y = Root;
        while (y) {
            if (fath[anc[y]] == x) {
                y = anc[y];
                break;
            } else if (anc[y] == anc[x]) {
                y = idu[lid[x] + 1];
                break;
            } else {
                y = fath[anc[y]];
            }
        }
        if (1 < lid[y]) {
            segment_modify(1, 1, N, 1, lid[y] - 1, v);
        }
        if (rid[y] < N) {
            segment_modify(1, 1, N, rid[y] + 1, N, v);
        }
    } else {
        segment_modify(1, 1, N, lid[x], rid[x], v);
    }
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
    Root = read_int();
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
        if (op == 0) {
            int x = read_int();
            int y = read_int();
            int v = read_int();
            tcp_path_modify(x, y, v);
        } else if (op == 1) {
            int x = read_int();
            int v = read_int();
            tcp_subtree_modify(x, v);
        } else if (op == 2) {
            Root = read_int();
        } else {
            int x = read_int();
            int y = read_int();
            int res = tcp_query(x, y);
            printf("%d\n", res);
        }
    }
    return 0;
}
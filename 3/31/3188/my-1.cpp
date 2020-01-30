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

typedef unsigned int u32;

const int MAX_N = 100000 + 5;
const int MAX_SEG = 1 << 18 | 5;

int N, M;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int fath[MAX_N], size[MAX_N], depth[MAX_N], son[MAX_N], anc[MAX_N];
int dfi[MAX_N], dfi_;

struct SegmentNode {
    u32 cnt : 30;
    u32 lazy_h : 1;
    u32 lazy_l : 1;
};
SegmentNode node[MAX_SEG];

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

inline void segment_pushdown_heavy(int i, int l, int r) {
    int mid = l + r >> 1;
    node[i].lazy_h ^= 1;
    node[i << 1].cnt = mid - l + 1 - node[i << 1].cnt;
    node[i << 1].lazy_h ^= 1;
    node[i << 1 | 1].cnt = r - mid - node[i << 1 | 1].cnt;
    node[i << 1 | 1].lazy_h ^= 1;
}

void segment_modify_heavy(int i, int l, int r, int ml, int mr) {
    if (ml <= l && r <= mr) {
        node[i].cnt = r - l + 1 - node[i].cnt;
        node[i].lazy_h ^= 1;
        return;
    }
    if (node[i].lazy_h) {
        segment_pushdown_heavy(i, l, r);
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_modify_heavy(i << 1, l, mid, ml, mr);
    }
    if (mid + 1 <= mr) {
        segment_modify_heavy(i << 1 | 1, mid + 1, r, ml, mr);
    }
    node[i].cnt = node[i << 1].cnt + node[i << 1 | 1].cnt;
}

void segment_modify_light(int i, int l, int r, int ml, int mr) {
    if (ml <= l && r <= mr) {
        node[i].lazy_l ^= 1;
        return;
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_modify_light(i << 1, l, mid, ml, mr);
    }
    if (mid + 1 <= mr) {
        segment_modify_light(i << 1 | 1, mid + 1, r, ml, mr);
    }
}

int segment_query_heavy(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return node[i].cnt;
    }
    if (node[i].lazy_h) {
        segment_pushdown_heavy(i, l, r);
    }
    int mid = l + r >> 1, res = 0;
    if (ql <= mid) {
        res += segment_query_heavy(i << 1, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        res += segment_query_heavy(i << 1 | 1, mid + 1, r, ql, qr);
    }
    return res;
}

int segment_query_light(int pos) {
    int i = 1, l = 1, r = N, res = 0;
    while (l < r) {
        res ^= node[i].lazy_l;
        int mid = l + r >> 1;
        if (pos <= mid) {
            i = i << 1;
            r = mid;
        } else {
            i = i << 1 | 1;
            l = mid + 1;
        }
    }
    return res ^ node[i].lazy_l;
}

void modify_path(int u, int v) {
    while (anc[u] != anc[v]) {
        if (depth[anc[u]] < depth[anc[v]]) {
            swap(u, v);
        }
        segment_modify_heavy(1, 1, N, dfi[anc[u]], dfi[u]);
        u = fath[anc[u]];
    }
    if (u != v) {
        if (depth[u] < depth[v]) {
            swap(u, v);
        }
        segment_modify_heavy(1, 1, N, dfi[v] + 1, dfi[u]);
    }
}

void modify_neigh(int u, int v) {
    while (anc[u] != anc[v]) {
        if (depth[anc[u]] < depth[anc[v]]) {
            swap(u, v);
        }
        segment_modify_light(1, 1, N, dfi[anc[u]], dfi[u]);
        if (son[u]) {
            segment_modify_heavy(1, 1, N, dfi[son[u]], dfi[son[u]]);
        }
        segment_modify_heavy(1, 1, N, dfi[anc[u]], dfi[anc[u]]);
        u = fath[anc[u]];
    }
    if (depth[u] < depth[v]) {
        swap(u, v);
    }
    segment_modify_light(1, 1, N, dfi[v], dfi[u]);
    if (son[u]) {
        segment_modify_heavy(1, 1, N, dfi[son[u]], dfi[son[u]]);
    }
    if (fath[v]) {
        segment_modify_heavy(1, 1, N, dfi[v], dfi[v]);
    }
}

int query_path(int u, int v) {
    int res = 0;
    while (anc[u] != anc[v]) {
        if (depth[anc[u]] < depth[anc[v]]) {
            swap(u, v);
        }
        if (anc[u] != u) {
            res += segment_query_heavy(1, 1, N, dfi[anc[u]] + 1, dfi[u]);
        }
        u = anc[u];
        res += segment_query_heavy(1, 1, N, dfi[u], dfi[u])
             ^ segment_query_light(dfi[fath[u]]);
        u = fath[u];
    }
    if (u != v) {
        if (depth[u] < depth[v]) {
            swap(u, v);
        }
        res += segment_query_heavy(1, 1, N, dfi[v] + 1, dfi[u]);
    }
    return res;
}

int main() {
    N = read_int();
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
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        int a = read_int();
        int b = read_int();
        if (op == 1) {
            modify_path(a, b);
        } else if (op == 2) {
            modify_neigh(a, b);
        } else {
            int res = query_path(a, b);
            printf("%d\n", res);
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
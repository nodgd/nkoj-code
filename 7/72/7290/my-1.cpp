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

const int MAX_N = 50000 + 5;
const int MAX_SEG = 1 << 17 | 5;

int N, Q;
int elast[MAX_N], a0[MAX_N], a1[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 1];
int fath[MAX_N], siz[MAX_N], depth[MAX_N];
int son[MAX_N], anc[MAX_N], dfn[MAX_N], dfn_;

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa;
    siz[u] = 1;
    depth[u] = depth[fa] + 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_;
    dfn[u] = ++ dfn_;
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
    }
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
}

struct SegmentNode {
    int gcd, sum;
} node[MAX_SEG];
inline int get_gcd(int x, int y) {
    for (; x && y; (x %= y) ? y %= x : 0);
    return x + y;
}
inline void segment_update(int i) {
    node[i].sum = node[i << 1].sum + node[i << 1 | 1].sum;
    node[i].gcd = get_gcd(node[i << 1].gcd, node[i << 1 | 1].gcd);
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i].gcd = a1[l];
        node[i].sum = a1[l];
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
}
void segment_modify(int i, int l, int r, int mp, int mv) {
    if (l == r) {
        node[i].gcd += mv;
        node[i].sum += mv;
        return;
    }
    int mid = l + r >> 1;
    if (mp <= mid) {
        segment_modify(i << 1, l, mid, mp, mv);
    } else {
        segment_modify(i << 1 | 1, mid + 1 ,r, mp, mv);
    }
    segment_update(i);
}
int qres;
void segment_query_sum(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        qres += node[i].sum;
        return;
    }
    int mid = l + r >> 1;
    if (ql <= mid) {
        segment_query_sum(i << 1, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        segment_query_sum(i << 1 | 1, mid + 1, r, ql, qr);
    }
}
void segment_query_gcd(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        qres = get_gcd(qres, node[i].gcd);
        return;
    }
    int mid = l + r >> 1;
    if (ql <= mid) {
        segment_query_gcd(i << 1, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        segment_query_gcd(i << 1 | 1, mid + 1, r, ql, qr);
    }
}

int tcp_query(int u, int v) {
    qres = 0;
    while (anc[u] != anc[v]) {
        if (depth[anc[u]] < depth[anc[v]]) {
            swap(u, v);
        }
        segment_query_gcd(1, 1, N, dfn[anc[u]], dfn[u]);
        if (qres == 1 || qres == -1) {
            return 1;
        }
        u = fath[anc[u]];
    }
    if (depth[u] < depth[v]) {
        swap(u, v);
    }
    if (v == anc[u]) {
        segment_query_gcd(1, 1, N, dfn[v], dfn[u]);
        return abs(qres);
    } else {
        if (u != v) {
            segment_query_gcd(1, 1, N, dfn[v] + 1, dfn[u]);
            if (qres == 1 || qres == -1) {
                return 1;
            }
        }
        int res = qres;
        qres = 0, segment_query_sum(1, 1, N, dfn[anc[u]], dfn[v]);
        res = get_gcd(qres, res);
        return abs(res);
    }
}
void tcp_modify(int u, int v, int d) {
    while (anc[u] != anc[v]) {
        if (depth[anc[u]] < depth[anc[v]]) {
            swap(u, v);
        }
        if (son[u]) {
            segment_modify(1, 1, N, dfn[son[u]], -d);
        }
        segment_modify(1, 1, N, dfn[anc[u]], d);
        u = fath[anc[u]];
    }
    if (depth[u] < depth[v]) {
        swap(u, v);
    }
    if (son[u]) {
        segment_modify(1, 1, N, dfn[son[u]], -d);
    }
    segment_modify(1, 1, N, dfn[v], d);
}

int main() {
    N = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int() + 1;
        int y = read_int() + 1;
        e[j].y = y;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    for (int i = 1; i <= N; i ++) {
        a0[i] = read_int();
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    for (int i = 1; i <= N; i ++) {
        a1[dfn[i]] = son[fath[i]] == i ? a0[i] - a0[fath[i]] : a0[i];
    }
    segment_build(1, 1, N);
    Q = read_int();
    while (Q --) {
        char op = read_char();
        for (; op < 'A'; op = read_char());
        int u = read_int() + 1;
        int v = read_int() + 1;
        if (op == 'F') {
            int res = tcp_query(u, v);
            printf("%d\n", res);
        } else {
            int d = read_int();
            tcp_modify(u, v, d);
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
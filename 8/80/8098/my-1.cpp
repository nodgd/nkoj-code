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

typedef long long i64;

const int MAX_N = 500000 + 5;
const int MAX_SEG = 1 << 20 | 5;

int N, M;
i64 qx, qxx, qxi;
struct SegmentNode {
    i64 sx, sxx, sxi, lazy;
    inline void modify(int v, int l, int r) {
        sx = (r - l + 1ll) * v;
        sxx = (r - l + 1ll) * v * v;
        sxi = ((r - l + 1ll) * (l + r) >> 1) * v;
        lazy = v;
    }
} node[MAX_SEG];

inline void segment_update(int i) {
    node[i].sx = node[i << 1].sx + node[i << 1 | 1].sx;
    node[i].sxx = node[i << 1].sxx + node[i << 1 | 1].sxx;
    node[i].sxi = node[i << 1].sxi + node[i << 1 | 1].sxi;
}
inline void segment_pushdown(int i, int l, int r) {
    int lz = node[i].lazy, mid = l + r >> 1;
    node[i].lazy = 0;
    node[i << 1].modify(lz, l, mid);
    node[i << 1 | 1].modify(lz, mid + 1, r);
}
void segment_build(int i, int l, int r) {
    if (l == r) return node[i].modify(read_int(), l, r);
    int mid = l + r >> 1;
    segment_build(i << 1, l, mid);
    segment_build(i << 1 | 1, mid + 1, r);
    segment_update(i);
}
void segment_modify(int i, int l, int r, int ml, int mr, int mv) {
    if (ml <= l && r <= mr) return node[i].modify(mv, l, r);
    if (node[i].lazy) segment_pushdown(i, l, r);
    int mid = l + r >> 1;
    if (ml <= mid) segment_modify(i << 1, l, mid, ml, mr, mv);
    if (mid + 1 <= mr) segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mv);
    segment_update(i);
}
void segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {qx += node[i].sx, qxx += node[i].sxx, qxi += node[i].sxi;return;}
    if (node[i].lazy) segment_pushdown(i, l, r);
    int mid = l + r >> 1;
    if (ql <= mid) segment_query(i << 1, l, mid, ql, qr);
    if (mid + 1 <= qr) segment_query(i << 1 | 1, mid + 1, r, ql, qr);
}

int main() {
    N = read_int(), M = read_int();
    segment_build(1, 1, N);
    for (int i = 1; i <= M; i ++) {
        int op = read_int(), l = read_int(), r = read_int();
        if (op == 1) {
            segment_modify(1, 1, N, l, r, read_int());
        } else {
            qx = qxx = qxi = 0;
            segment_query(1, 1, N, l, r);
            double x = 1.0 * qxi / qx - 0.5, y = 0.5 * qxx / qx;
            printf("%.3lf %.3lf\n", x, y);
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
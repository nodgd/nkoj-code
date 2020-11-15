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

const int MAX_N = 200000 + 5;
const int MAX_SEG = 1 << 19 | 5;
const i64 INF64 = 1e12;

int N, M, a[MAX_N];
struct SegmentNode {
    i64 min[2], lazy;
} node[MAX_SEG];

inline void segment_update(int i) {
    node[i].min[0] = min(node[i << 1].min[0], node[i << 1 | 1].min[0]);
    node[i].min[1] = min(node[i << 1].min[1], node[i << 1 | 1].min[1]);
}
inline void segment_pushdown(int i) {
    i64 lz = node[i].lazy;
    node[i].lazy = 0;
    node[i << 1].min[0] += lz;
    node[i << 1].min[1] += lz;
    node[i << 1].lazy += lz;
    node[i << 1 | 1].min[0] += lz;
    node[i << 1 | 1].min[1] += lz;
    node[i << 1 | 1].lazy += lz;
}
void segment_build(int i, int l, int r) {
    node[i].min[0] = INF64;
    node[i].min[1] = INF64;
    if (l < r) {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
    }
}
void segment_modify(int i, int l, int r, int mp, i64 mv) {
    if (l == r) {
        node[i].min[0] = min(node[i].min[0], mv - l);
        node[i].min[1] = min(node[i].min[1], mv + l);
        return;
    }
    segment_pushdown(i);
    int mid = l + r >> 1;
    if (mp <= mid) {
        segment_modify(i << 1, l, mid, mp, mv);
    } else {
        segment_modify(i << 1 | 1, mid + 1, r, mp, mv);
    }
    segment_update(i);
}
i64 qres;
void segment_query(int i, int l, int r, int ql, int qr, int qk) {
    if (ql <= l && r <= qr) {
        qres = min(qres, node[i].min[qk]);
        return;
    }
    segment_pushdown(i);
    int mid = l + r >> 1;
    i64 res = INF64;
    if (ql <= mid) {
        segment_query(i << 1, l, mid, ql, qr, qk);
    }
    if (mid + 1 <= qr) {
        segment_query(i << 1 | 1, mid + 1, r, ql, qr, qk);
    }
}
void segment_collect(int i, int l, int r) {
    if (l == r) {
        qres = min(qres, node[i].min[0] + l);
    } else {
        int mid = l + r >> 1;
        segment_pushdown(i);
        segment_collect(i << 1, l, mid);
        segment_collect(i << 1 | 1, mid + 1, r);
    }
}

int main() {
    N = read_int();
    M = read_int();
    int x0 = read_int();
    int y0 = read_int();
    a[1] = read_int();
    segment_build(1, 1, N);
    segment_modify(1, 1, N, x0, abs(a[1] - y0));
    segment_modify(1, 1, N, y0, abs(a[1] - x0));
    for (int i = 2; i <= M; i ++) {
        a[i] = read_int();
        qres = INF64;
        segment_query(1, 1, N, 1, a[i], 0);
        i64 t = qres + a[i];
        qres = INF64;
        segment_query(1, 1, N, a[i], N, 1);
        t = min(t, qres - a[i]);
        node[1].lazy += abs(a[i] - a[i - 1]);
        segment_modify(1, 1, N, a[i - 1], t);
    }
    qres = INF64;
    segment_collect(1, 1, N);
    printf("%lld\n", qres);
    return 0;
}
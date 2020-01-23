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

typedef long long i64;

const int MAX_N = 200000 + 5;
const int MAX_SEG = 1 << 19 | 5;
const i64 INF64 = 999999999999999999ll;

int N, Q;

struct SegmentNode {
    i64 sum, min, lazy;
};
SegmentNode node[MAX_SEG];

inline void segment_update(int i) {
    node[i].sum = node[i << 1].sum + node[i << 1 | 1].sum;
    node[i].min = min(node[i << 1].min, node[i << 1 | 1].min);
}

inline void segment_pushdown(int i, int l, int r) {
    i64 lz = node[i].lazy;
    int mid = l + r >> 1;
    node[i].lazy = 0;
    node[i << 1].sum += (mid - l + 1) * lz;
    node[i << 1].min += lz;
    node[i << 1].lazy += lz;
    node[i << 1 | 1].sum += (r - mid) * lz;
    node[i << 1 | 1].min += lz;
    node[i << 1 | 1].lazy += lz;
}

void segment_build(int i, int l, int r) {
    if (l == r) {
        int x = read_int();
        node[i].sum = x;
        node[i].min = x;
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
}

void segment_add(int i, int l, int r, int al, int ar, int av) {
    if (al <= l && r <= ar) {
        node[i].sum += (r - l + 1ll) * av;
        node[i].min += av;
        node[i].lazy += av;
        return;
    }
    if (node[i].lazy) {
        segment_pushdown(i, l, r);
    }
    int mid = l + r >> 1;
    if (al <= mid) {
        segment_add(i << 1, l, mid, al, ar, av);
    }
    if (mid + 1 <= ar) {
        segment_add(i << 1 | 1, mid + 1, r, al, ar, av);
    }
    segment_update(i);
}

i64 segment_query_sum(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return node[i].sum;
    }
    if (node[i].lazy) {
        segment_pushdown(i, l, r);
    }
    int mid = l + r >> 1;
    i64 res = 0;
    if (ql <= mid) {
        res += segment_query_sum(i << 1, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        res += segment_query_sum(i << 1 | 1, mid + 1, r, ql, qr);
    }
    return res;
}

i64 segment_query_min(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return node[i].min;
    }
    if (node[i].lazy) {
        segment_pushdown(i, l, r);
    }
    int mid = l + r >> 1;
    i64 res = INF64;
    if (ql <= mid) {
        res = min(res, segment_query_min(i << 1, l, mid, ql, qr));
    }
    if (mid + 1 <= qr) {
        res = min(res, segment_query_min(i << 1 | 1, mid + 1, r, ql, qr));
    }
    return res;
}

int main() {
    N = read_int();
    Q = read_int();
    segment_build(1, 1, N);
    for (int i = 1; i <= Q; i ++) {
        char op = read_char();
        while (op < 'A') {
            op = read_char();
        }
        int a = read_int();
        int b = read_int();
        if (op == 'M') {
            i64 res = segment_query_min(1, 1, N, a, b);
            printf("%lld\n", res);
        } else if (op == 'P') {
            int c = read_int();
            segment_add(1, 1, N, a, b, c);
        } else {
            i64 res = segment_query_sum(1, 1, N, a, b);
            printf("%lld\n", res);
        }
    }
    return 0;
}
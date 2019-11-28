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

const int MAX_SEG = 1 << 18 | 5;
const int INF = 999999999;

int N, M;
struct SegmentNode {
    int max, lazy;
};
SegmentNode node[MAX_SEG];

inline void segment_update(int i) {
    node[i].max = max(node[i << 1].max, node[i << 1 | 1].max);
}

inline void segment_pushdown(int i) {
    int lz = node[i].lazy;
    node[i].lazy = 0;
    node[i << 1].max += lz;
    node[i << 1].lazy += lz;
    node[i << 1 | 1].max += lz;
    node[i << 1 | 1].lazy += lz;
}

void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i].max = read_int();
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
}

void segment_add(int i, int l, int r, int al, int ar, int av) {
    if (al <= l && r <= ar) {
        node[i].max += av;
        node[i].lazy += av;
        return;
    }
    if (node[i].lazy) {
        segment_pushdown(i);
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

int segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return node[i].max;
    }
    if (node[i].lazy) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1;
    int res = -INF;
    if (ql <= mid) {
        res = max(res, segment_query(i << 1, l, mid, ql, qr));
    }
    if (mid + 1 <= qr) {
        res = max(res, segment_query(i << 1 | 1, mid + 1, r, ql, qr));
    }
    return res;
}

int main() {
    N = read_int();
    segment_build(1, 1, N);
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        char op = read_char();
        while (op < 'D') {
            op = read_char();
        }
        if (op == 'D') {
            int l = read_int();
            int r = read_int();
            int v = read_int();
            segment_add(1, 1, N, l, r, v);
        } else {
            int l = read_int();
            int r = read_int();
            int res = segment_query(1, 1, N, l, r);
            printf("%d\n", res);
        }
    }
    return 0;
}
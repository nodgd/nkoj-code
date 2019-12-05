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

int N, Q, A;
int a[MAX_N], anext[MAX_N], alast[MAX_N], af[MAX_N], mex0[MAX_N];
int ql[MAX_N], qr[MAX_N], qnext[MAX_N], qlast[MAX_N], qans[MAX_N];
struct SegmentNode {
    int max, lazy;
};
SegmentNode node[MAX_SEG];

inline void segment_update(int i) {
    node[i].max = max(node[i << 1].max, node[i << 1 | 1].max);
}

inline void segment_pushdown(int i) {
    int ls = i << 1;
    int rs = i << 1 | 1;
    int lz = node[i].lazy;
    node[i].lazy = INF32;
    node[ls].max = min(node[ls].max, lz);
    node[ls].lazy = min(node[ls].lazy, lz);
    node[rs].max = min(node[rs].max, lz);
    node[rs].lazy = min(node[rs].lazy, lz);
}

void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i].max = mex0[l];
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
    node[i].lazy = INF32;
}

void segment_modify(int i, int l, int r, int ml, int mr, int mv) {
    if (ml <= l && r <= mr) {
        node[i].max = min(node[i].max, mv);
        node[i].lazy = min(node[i].lazy, mv);
        return;
    }
    if (node[i].lazy < INF32) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_modify(i << 1, l, mid, ml, mr, mv);
    }
    if (mid + 1 <= mr) {
        segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mv);
    }
    segment_update(i);
}

int segment_query(int i, int l, int r, int pos) {
    if (l == r) {
        return node[i].max;
    }
    if (node[i].lazy < INF32) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1;
    if (pos <= mid) {
        return segment_query(i << 1, l, mid, pos);
    } else {
        return segment_query(i << 1 | 1, mid + 1, r, pos);
    }
}

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        A = A < a[i] ? a[i] : A;
    }
    for (int i = 1; i <= Q; i ++) {
        ql[i] = read_int();
        qr[i] = read_int();
        qnext[i] = qlast[ql[i]];
        qlast[ql[i]] = i;
    }
    for (int i = 0; i <= A; i ++) {
        alast[i] = N + 1;
    }
    for (int i = N; i >= 1; i --) {
        anext[i] = alast[a[i]];
        alast[a[i]] = i;
    }
    for (int i = 1, j = 0; i <= N; i ++) {
        for (af[a[i]] = 1; af[j]; j ++);
        mex0[i] = j;
    }
    segment_build(1, 1, N);
    for (int i = 1; i <= N; i ++) {
        for (int j = qlast[i]; j; j = qnext[j]) {
            qans[j] = segment_query(1, 1, N, qr[j]);
        }
        segment_modify(1, 1, N, i, anext[i] - 1, a[i]);
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%d\n", qans[i]);
    }
    return 0;
}
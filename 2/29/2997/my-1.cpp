#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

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
inline i64 read_int64() {
    i64 x = 0;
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

int N, M;
struct SegmentNode {
    i64 max, sum;
};
SegmentNode node[MAX_SEG];

inline void segment_update(int i) {
    node[i].max = max(node[i << 1].max, node[i << 1 | 1].max);
    node[i].sum = node[i << 1].sum + node[i << 1 | 1].sum;
}

void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i].max = read_int64();
        node[i].sum = node[i].max;
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
}

void segment_modify(int i, int l, int r, int ml, int mr) {
    if (node[i].max <= 1) {
        return;
    }
    if (l == r) {
        node[i].max = sqrt(node[i].max);
        node[i].sum = node[i].max;
        return;
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_modify(i << 1, l, mid, ml, mr);
    }
    if (mid + 1 <= mr) {
        segment_modify(i << 1 | 1, mid + 1, r, ml, mr);
    }
    segment_update(i);
}

i64 segment_query(int i, int l, int r, int ql, int qr) {
    if (node[i].max == 1) {
        return min(qr, r) - max(ql, l) + 1;
    }
    if (ql <= l && r <= qr) {
        return node[i].sum;
    }
    int mid = l + r >> 1;
    i64 res = 0;
    if (ql <= mid) {
        res += segment_query(i << 1, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        res += segment_query(i << 1 | 1, mid + 1, r, ql, qr);
    }
    return res;
}

int main() {
    N = read_int();
    segment_build(1, 1, N);
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        int l = read_int();
        int r = read_int();
        if (op == 0) {
            segment_modify(1, 1, N, l, r);
        } else {
            i64 res = segment_query(1, 1, N, l, r);
            printf("%lld\n", res);
        }
    }
    return 0;
}
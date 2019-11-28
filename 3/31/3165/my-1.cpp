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

void segment_build(int i, int l, int r) {
    if (l == r) {
        int v = read_int();
        node[i].reset(v);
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

int main() {
    N = read_int();
    segment_build(1, 1, N);
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        int x = read_int();
        int y = read_int();
        int res;
        if (x <= y) {
            res = segment_query(1, 1, N, x, y).lr;
        } else {
            res = segment_query(1, 1, N, y, x).rl;
        }
        printf("%d\n", res);
    }
    return 0;
}
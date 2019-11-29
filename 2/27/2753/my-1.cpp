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

const int MAX_N = 100000 + 5;
const int MAX_SEG = 1 << 18 | 5;
int N, Q;
struct SegmentNode {
    int ml, mr, ma;
};
SegmentNode node[MAX_SEG];

inline void segment_update(int i, int l, int r) {
    int ls = i << 1;
    int rs = i << 1 | 1;
    int mid = l + r >> 1;
    node[i].ml = node[ls].ml < mid - l + 1 ? node[ls].ml : node[rs].ml + mid - l + 1;
    node[i].mr = node[rs].mr < r - mid ? node[rs].mr : node[ls].mr + r - mid;
    node[i].ma = max(max(node[ls].ma, node[rs].ma), node[ls].mr + node[rs].ml);
}

void segment_build(int i, int l, int r) {
    if (l == r) {
        int v = read_int();
        node[i].ml = v;
        node[i].mr = v;
        node[i].ma = v;
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i, l, r);
    }
}

int segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return node[i].ma;
    }
    int mid = l + r >> 1;
    int res = 0;
    if (ql <= mid) {
        res = max(res, segment_query(i << 1, l, mid, ql, qr));
    }
    if (mid + 1 <= qr) {
        res = max(res, segment_query(i << 1 | 1, mid + 1, r, ql, qr));
    }
    if (ql <= mid && mid + 1 <= qr) {
        res = max(res, min(mid - ql + 1, node[i << 1].mr) + min(qr - mid, node[i << 1 | 1].ml));
    }
    return res;
}

int main() {
    N = read_int();
    Q = read_int();
    segment_build(1, 1, N);
    for (int i = 1; i <= Q; i ++) {
        int l = read_int();
        int r = read_int();
        int res = segment_query(1, 1, N, l, r);
        printf("%d\n", res);
    }
    return 0;
}
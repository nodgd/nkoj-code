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

int N, M;
struct SegmentNode {
    int sum, lazy;
};
SegmentNode node[MAX_SEG];

inline void segment_update(int i) {
    node[i].sum = node[i << 1].sum + node[i << 1 | 1].sum;
}

inline void segment_pushdown(int i, int l, int r) {
    int ls = i << 1;
    int rs = i << 1 | 1;
    int mid = l + r >> 1;
    node[ls].sum = mid - l + 1 - node[ls].sum;
    node[ls].lazy ^= 1;
    node[rs].sum = r - mid - node[rs].sum;
    node[rs].lazy ^= 1;
    node[i].lazy = 0;
}

void segment_modify(int i, int l, int r, int ml, int mr) {
    if (ml <= l && r <= mr) {
        node[i].sum = r - l + 1 - node[i].sum;
        node[i].lazy ^= 1;
        return;
    }
    if (node[i].lazy) {
        segment_pushdown(i, l, r);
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

int segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return node[i].sum;
    }
    if (node[i].lazy) {
        segment_pushdown(i, l, r);
    }
    int mid = l + r >> 1;
    int res = 0;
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
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        int l = read_int();
        int r = read_int();
        if (op == 0) {
            segment_modify(1, 1, N, l, r);
        } else {
            int res = segment_query(1, 1, N, l, r);
            printf("%d\n", res);
        }
    }
    return 0;
}
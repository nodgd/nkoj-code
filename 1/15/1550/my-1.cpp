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

const int MAX_N = 50000 + 5;
const int MAX_SEG = 1 << 17 | 5;

int N, Q;
struct SegmentTree {
    int ml, mr, ma, lazy;
};
SegmentTree node[MAX_SEG];

inline void segment_update(int i, int l, int r) {
    int ls = i << 1;
    int rs = i << 1 | 1;
    int mid = l + r >> 1;
    node[i].ml = node[ls].ml < mid - l + 1 ? node[ls].ml : node[rs].ml + mid - l + 1;
    node[i].mr = node[rs].mr < r - mid ? node[rs].mr : node[ls].mr + r - mid;
    node[i].ma = max(max(node[ls].ma, node[rs].ma), node[ls].mr + node[rs].ml);
    node[i].lazy = -1;
}

inline void segment_pushdown(int i, int l, int r) {
    int ls = i << 1;
    int rs = i << 1 | 1;
    int mid = l + r >> 1;
    int lz = node[i].lazy;
    node[i].lazy = -1;
    int tmp = lz * (mid - l + 1);
    node[ls].ma = tmp;
    node[ls].ml = tmp;
    node[ls].mr = tmp;
    node[ls].lazy = lz;
    tmp = lz * (r - mid);
    node[rs].ma = tmp;
    node[rs].ml = tmp;
    node[rs].mr = tmp;
    node[rs].lazy = lz;
}

void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i].ml = 1;
        node[i].mr = 1;
        node[i].ma = 1;
        node[i].lazy = -1;
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i, l, r);
    }
}

void segment_modify(int i, int l, int r, int ml, int mr, int mv) {
    if (ml <= l && r <= mr) {
        int tmp = mv * (r - l + 1);
        node[i].ml = tmp;
        node[i].mr = tmp;
        node[i].ma = tmp;
        node[i].lazy = mv;
        return;
    }
    if (node[i].lazy != -1) {
        segment_pushdown(i, l, r);
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_modify(i << 1, l, mid, ml, mr, mv);
    }
    if (mid + 1 <= mr) {
        segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mv);
    }
    segment_update(i, l, r);
}

int segment_query(int i, int l, int r, int len) {
    int mid = l + r >> 1;
    if (node[i].ma < len) {
        return N + 1;
    } else if (node[i].ml >= len) {
        return l;
    }
    if (node[i].lazy != -1) {
        segment_pushdown(i, l, r);
    }
    if (node[i << 1].ma >= len) {
        return segment_query(i << 1, l, mid, len);
    } else if (node[i << 1].mr + node[i << 1 | 1].ml >= len) {
        return mid - node[i << 1].mr + 1;
    } else if (node[i << 1 | 1].ma >= len) {
        return segment_query(i << 1 | 1, mid + 1, r, len);
    } else {
        return N + 1;
    }
}

int main() {
    N = read_int();
    Q = read_int();
    segment_build(1, 1, N);
    for (int i = 1; i <= Q; i ++) {
        int op = read_int();
        if (op == 1) {
            int len = read_int();
            int pos = segment_query(1, 1, N, len);
            if (pos + len - 1 <= N) {
                printf("%d\n", pos);
                segment_modify(1, 1, N, pos, pos + len - 1, 0);
            } else {
                printf("0\n");
            }
        } else {
            int l = read_int();
            int r = read_int() + l - 1;
            segment_modify(1, 1, N, l, r, 1);
        }
    }
    return 0;
}
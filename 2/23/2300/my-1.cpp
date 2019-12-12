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

typedef unsigned int u32;

int N, M;
struct SegmentNode {
    u32 color:8;
    u32 lazy:24;
    inline void merge_lazy(u32 lz) {
        u32 color_ = 0, lazy_ = 0;
        for (int i = 0; i < 7; i ++) {
            color_ |= (color >> i & 1) << (lz >> i * 3 & 7);
            lazy_ |= (lz >> (lazy >> i * 3 & 7) * 3 & 7) << i * 3;
        }
        color = color_;
        lazy = lazy_;
    }
};
const u32 LAZY_NONE = 0 << 0 | 1 << 3 | 2 << 6 | 3 << 9 | 4 << 12 | 5 << 15 | 6 << 18;
const u32 LAZY_ALL  = 1 << 0 | 1 << 3 | 1 << 6 | 1 << 9 | 1 << 12 | 1 << 15 | 1 << 18;
SegmentNode node[1 << 19 | 5];

inline void segment_pushdown(int i) {
    u32 lz = node[i].lazy;
    node[i].lazy = LAZY_NONE;
    node[i << 1].merge_lazy(lz);
    node[i << 1 | 1].merge_lazy(lz);
}

void segment_build(int i, int l, int r) {
    node[i].color = 1u;
    node[i].lazy = LAZY_NONE;
    if (l < r) {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
    }
}

void segment_modify(int i, int l, int r, int ml, int mr, u32 mlazy) {
    if (ml <= l && r <= mr) {
        node[i].merge_lazy(mlazy);
        return;
    }
    if (node[i].lazy != LAZY_NONE) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_modify(i << 1, l, mid, ml, mr, mlazy);
    }
    if (mid + 1 <= mr) {
        segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mlazy);
    }
    node[i].color = node[i << 1].color | node[i << 1 | 1].color;
}

u32 segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return node[i].color;
    }
    if (node[i].lazy != LAZY_NONE) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1;
    u32 res = 0;
    if (ql <= mid) {
        res |= segment_query(i << 1, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        res |= segment_query(i << 1 | 1, mid + 1, r, ql, qr);
    }
    return res;
}

int main() {
    N = read_int();
    M = read_int();
    segment_build(1, 1, N);
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        int l = read_int();
        int r = read_int();
        if (op == 1) {
            int c = read_int() - 1;
            segment_modify(1, 1, N, l, r, LAZY_ALL * c);
        } else if (op == 2) {
            int c = read_int() - 1;
            int d = read_int() - 1;
            segment_modify(1, 1, N, l, r, LAZY_NONE ^ ((c ^ d) << c * 3));
        } else {
            u32 res = segment_query(1, 1, N, l, r);
            for (int i = 0; i < 7; i ++) {
                if (res >> i & 1) {
                    printf("%d ", i + 1);
                }
            }
            printf("\n");
        }
    }
    return 0;
}

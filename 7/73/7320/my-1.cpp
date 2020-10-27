#include <bits/stdc++.h>

using namespace std;

typedef unsigned long long i64;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_i64() {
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

const int MAX_M = 100000 + 5;
const int MAX_N = 200000 + 5;
const int MAX_SEG = 1 << 19 | 5;

int N, M;
i64 q[MAX_M][3];
i64 p[MAX_N];
struct SegmentNode {
    int left0, left1, lazy;
} node[MAX_SEG];

inline void segment_update(int i) {
    node[i].left0 = min(node[i << 1].left0, node[i << 1 | 1].left0);
    node[i].left1 = min(node[i << 1].left1, node[i << 1 | 1].left1);
}
inline void segment_pushdown(int i, int l, int r) {
    int mid = l + r >> 1;
    SegmentNode &a = node[i];
    SegmentNode &b = node[i << 1];
    SegmentNode &c = node[i << 1 | 1];
    if (a.lazy & 1) {   // = 0
        b = (SegmentNode) {l, N, 1};
        c = (SegmentNode) {mid + 1, N, 1};
    }
    if (a.lazy & 2) {   // = 1
        b = (SegmentNode) {N, l, 2};
        c = (SegmentNode) {N, mid + 1, 2};
    }
    if (a.lazy & 4) {   // ^= 1
        swap(b.left0, b.left1), b.lazy ^= 4;
        swap(c.left0, c.left1), c.lazy ^= 4;
    }
    a.lazy = 0;
}
void segment_build(int i, int l, int r) {
    node[i] = (SegmentNode) {l, N, 0};
    if (l < r) {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
    }
}
void segment_modify(int i, int l, int r, int ml, int mr, int mt) {
    if (ml <= l && r <= mr) {
        if (mt == 2) {          // = 1
            node[i] = (SegmentNode) {l, N, 1};
        } else if (mt == 1) {   // = 0
            node[i] = (SegmentNode) {N, l, 2};
        } else {                // ^= 1
            swap(node[i].left0, node[i].left1);
            node[i].lazy ^= 4;
        }
    } else {
        if (node[i].lazy) {
            segment_pushdown(i, l, r);
        }
        int mid = l + r >> 1;
        if (ml <= mid) {
            segment_modify(i << 1, l, mid, ml, mr, mt);
        }
        if (mid + 1 <= mr) {
            segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mt);
        }
        segment_update(i);
    }
}

int main() {
    M = read_i64();
    for (int i = 1; i <= M; i ++) {
        q[i][0] = read_i64();
        q[i][1] = read_i64();
        q[i][2] = read_i64();
        p[++ N] = q[i][1];
        p[++ N] = q[i][2] + 1;
    }
    p[++ N] = 1;
    sort(p + 1, p + 1 + N);
    N = unique(p + 1, p + 1 + N) - p - 1;
    segment_build(1, 1, N);
    for (int i = 1; i <= M; i ++) {
        int op = q[i][0];
        int l = lower_bound(p + 1, p + 1 + N, q[i][1]) - p;
        int r = upper_bound(p + 1, p + 1 + N, q[i][2]) - p - 1;
        segment_modify(1, 1, N, l, r, op);
        printf("%lld\n", p[node[1].left0]);
    }
    return 0;
}
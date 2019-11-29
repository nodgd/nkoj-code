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
int seg_max[MAX_SEG];

inline void segment_update(int i) {
    seg_max[i] = max(seg_max[i << 1], seg_max[i << 1 | 1]);
}

void segment_build(int i, int l, int r) {
    if (l == r) {
        seg_max[i] = read_int();
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
}

void segment_add(int i, int l, int r, int ap, int av) {
    if (l == r) {
        seg_max[i] += av;
        return;
    }
    int mid = l + r >> 1;
    if (ap <= mid) {
        segment_add(i << 1, l, mid, ap, av);
    } else {
        segment_add(i << 1 | 1, mid + 1, r, ap, av);
    }
    segment_update(i);
}

int segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return seg_max[i];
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
    M = read_int();
    segment_build(1, 1, N);
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        int x = read_int();
        int y = read_int();
        if (op == 1) {
            segment_add(1, 1, N, x, y);
        } else {
            int res = segment_query(1, 1, N, x, y);
            printf("%d\n", res);
        }
    }
    return 0;
}
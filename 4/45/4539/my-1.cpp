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

const int MAX_N = 150000 + 5;
const int MAX_SEG = 1 << 19 | 5;

int N, M, X, ans;
int a[MAX_N], b[MAX_N];
struct SegmentNode {
    int min, lza;
} node[MAX_SEG];

inline void segment_update(int i) {
    node[i].min = min(node[i << 1].min, node[i << 1 | 1].min) + node[i].lza;
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i].min = -l;
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
}
void segment_add(int i, int l, int r, int ml, int mr, int mv) {
    if (ml <= l && r <= mr) {
        node[i].min += mv;
        node[i].lza += mv;
        return;
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_add(i << 1, l, mid, ml, mr, mv);
    }
    if (mid + 1 <= mr) {
        segment_add(i << 1 | 1, mid + 1, r, ml, mr, mv);
    }
    segment_update(i);
}

int main() {
    N = read_int();
    M = read_int();
    X = read_int();
    for (int i = 1; i <= M; i ++) {
        b[i] = read_int();
    }
    sort(b + 1, b + 1 + M);
    segment_build(1, 1, M);
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        a[i] = lower_bound(b + 1, b + 1 + M, X - a[i]) - b;
        if (a[i] <= M) {
            segment_add(1, 1, M, a[i], M, 1);
        }
        if (i > M && a[i - M] <= M) {
            segment_add(1, 1, M, a[i - M], M, -1);
        }
        ans += node[1].min >= 0;
    }
    printf("%d\n", ans);
    return 0;
}
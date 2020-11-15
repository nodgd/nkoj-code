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

const int MAX_N = 500000 + 5;
const int MAX_SEG = 1 << 20 | 5;

int N, M;
int a[MAX_N], b[MAX_N], c[MAX_N];
struct Segment {
    int min, lazy;
} node[MAX_SEG];

inline void segment_update(int i) {
    node[i].min = min(node[i << 1].min, node[i << 1 | 1].min);
}
inline void segment_pushdown(int i) {
    int lz = node[i].lazy;
    node[i].lazy = 0;
    node[i << 1].min += lz;
    node[i << 1].lazy += lz;
    node[i << 1 | 1].min += lz;
    node[i << 1 | 1].lazy += lz;
}
void segment_modify(int i, int l, int r, int ml, int mr, int mv) {
    if (ml <= l && r <= mr) {
        node[i].min += mv;
        node[i].lazy += mv;
        return;
    }
    if (node[i].lazy) {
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
int segment_query(int i, int l, int r) {
    if (l == r) {
        return l;
    }
    if (node[i].lazy) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1;
    if (node[i].min == node[i << 1].min) {
        return segment_query(i << 1, l, mid);
    } else {
        return segment_query(i << 1 | 1, mid + 1, r);
    }
}

int main() {
    N = read_int();
    M = read_int();
    if (M == 1) {
        for (int i = 1; i <= N; i ++) {
            printf("%d\n", i);
        }
        return 0;
    }
    for (int i = 1; i <= N; i ++) {
        a[read_int()] = i;
    }
    for (int i = 1; i <= N; i ++) {
        int cnt = 0;
        for (int j = min(a[i] + M - 1, N); j >= 1; j -= j & -j) {
            cnt += c[j];
        }
        for (int j = max(a[i] - M, 0); j >= 1; j -= j & -j) {
            cnt -= c[j];
        }
        for (int j = a[i]; j <= N; j += j & -j) {
            c[j] ++;
        }
        segment_modify(1, 1, N, a[i], a[i], cnt);
    }
    for (int i = 1; i <= N; i ++) {
        int x = segment_query(1, 1, N);
        a[x] = i;
        segment_modify(1, 1, N, x, x, N + 1);
        segment_modify(1, 1, N, max(x - M + 1, 1), min(x + M - 1, N), -1);
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d\n", a[i]);
    }
    return 0;
}
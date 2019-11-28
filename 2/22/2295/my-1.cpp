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

const int MAX_SEG = 1 << 19 | 5;

int N = 200000, M;
int seg_col[MAX_SEG];

inline void segment_pushdown(int i) {
    seg_col[i << 1] = seg_col[i];
    seg_col[i << 1 | 1] = seg_col[i];
    seg_col[i] = -1;
}

void segment_paint(int i, int l, int r, int pl, int pr, int pc) {
    if (pl <= l && r <= pr) {
        seg_col[i] = pc;
        return;
    }
    if (seg_col[i] != -1) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1;
    if (pl <= mid) {
        segment_paint(i << 1, l, mid, pl, pr, pc);
    }
    if (mid + 1 <= pr) {
        segment_paint(i << 1 | 1, mid + 1, r, pl, pr, pc);
    }
}

int segment_counting(int i, int l, int r) {
    if (seg_col[i] != -1) {
        return seg_col[i] ? r - l + 1 : 0;
    } else {
        int mid = l + r >> 1;
        int res = 0;
        res += segment_counting(i << 1, l, mid);
        res += segment_counting(i << 1 | 1, mid + 1, r);
        return res;
    }
}

int main() {
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int c = read_int();
        int l = read_int();
        int r = read_int() - 1;
        segment_paint(1, 1, N, l, r, c);
    }
    int ans = segment_counting(1, 1, N);
    printf("%d\n", ans);
    return 0;
}
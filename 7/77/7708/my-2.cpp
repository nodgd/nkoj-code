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

int N, M;
int b[MAX_N];
pair<int,int> c[MAX_N];
int seg[MAX_SEG][2];

inline void segment_update(int i) {
    seg[i][0] = max(seg[i << 1][0], seg[i << 1 | 1][0]);
    seg[i][1] = max(seg[i << 1][1], seg[i << 1 | 1][1]);
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        seg[i][0] = 0 - l + b[l];
        seg[i][1] = 0 - b[l];
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
}
int qres;
void segment_query(int i, int l, int r, int ql, int qr, int qk) {
    if (ql <= l && r <= qr) {
        qres = max(qres, seg[i][qk]);
        return;
    }
    int mid = l + r >> 1;
    if (ql <= mid) {
        segment_query(i << 1, l, mid, ql, qr, qk);
    }
    if (mid + 1 <= qr) {
        segment_query(i << 1 | 1, mid + 1, r, ql, qr, qk);
    }
}
void segment_modify(int i, int l, int r, int pos, int val) {
    if (l == r) {
        seg[i][0] = max(seg[i][0], val - l + b[l]);
        seg[i][1] = max(seg[i][1], val - b[l]);
        return;
    }
    int mid = l + r >> 1;
    if (pos <= mid) {
        segment_modify(i << 1, l, mid, pos, val);
    } else {
        segment_modify(i << 1 | 1, mid + 1, r, pos, val);
    }
    segment_update(i);
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        b[i] = read_int();
        b[i] += b[i - 1];
    }
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        c[i].first = read_int();
        c[i].second = read_int();
    }
    sort(c + 1, c + 1 + M);
    segment_build(1, 0, N);
    for (int i = 1; i <= M; i ++) {
        int l = c[i].first, r = c[i].second;
        qres = -1e9;
        segment_query(1, 0, N, 0, l - 1, 0);
        int fr = qres + l - 1 - b[l - 1] + b[r] - b[l - 1];
        qres = -1e9;
        segment_query(1, 0, N, l, r, 1);
        fr = max(fr, qres + b[r]);
        segment_modify(1, 0, N, r, fr);
    }
    qres = seg[1][0] + N - b[N];
    printf("%d\n", N - qres);
    return 0;
}
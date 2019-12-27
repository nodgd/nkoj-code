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

const int MAX_N = 200000 + 15;
const int MAX_SEG = 1 << 19 | 5;
const int INF32 = 999999999;

int N, M, A;
int a[MAX_N], anext[MAX_N], alast[MAX_N], amex[MAX_N][2];
int qr[MAX_N], qnext[MAX_N], qlast[MAX_N], qans[MAX_N][2];

struct Matrix {
    int a, b, c;
    Matrix() {
        reset();
    }
    Matrix(int a_, int b_, int c_) : a(a_), b(b_), c(c_) {

    }
    inline void reset() {
        a = INF32;
        b = INF32;
        c = INF32;
    }
    inline void multi(const Matrix &m) {
        c = min(c, min(m.c, a + m.b));
        b = min(b, m.b);
        a = min(a, m.a);
    }
};

struct SegmentNode {
    int max;
    Matrix mat;
    bool lazy;
};

SegmentNode node[MAX_SEG];

inline void segment_update(int i) {
    node[i].max = max(node[i << 1].max, node[i << 1 | 1].max);
}

inline void segment_pushdown(int i) {
    int ls = i << 1, rs = i << 1 | 1;
    node[ls].max = min(node[ls].max, node[i].mat.a);
    node[ls].mat.multi(node[i].mat);
    node[ls].lazy = true;
    node[rs].max = min(node[rs].max, node[i].mat.a);
    node[rs].mat.multi(node[i].mat);
    node[rs].lazy = true;
    node[i].mat.reset();
    node[i].lazy = false;
}

void segment_init(int i, int l, int r) {
    if (l == r) {
        node[i].max = amex[l][0];
        node[i].mat.a = amex[l][0];
        node[i].mat.c = amex[l][1];
    } else {
        int mid = l + r >> 1;
        segment_init(i << 1, l, mid);
        segment_init(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
}

void segment_query(int i, int l, int r, int pos, int ans[]) {
    if (l == r) {
        ans[0] = node[i].mat.a;
        ans[1] = node[i].mat.c;
        return;
    }
    if (node[i].lazy) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1;
    if (pos <= mid) {
        segment_query(i << 1, l, mid, pos, ans);
    } else {
        segment_query(i << 1 | 1, mid + 1, r, pos, ans);
    }
}

int segment_upper_bound(int i, int l, int r, int val) {
    if (l == r) {
        return l;
    }
    if (node[i].max < val) {
        return r + 1;
    }
    if (node[i].lazy) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1;
    if (node[i << 1].max > val) {
        return segment_upper_bound(i << 1, l, mid, val);
    } else {
        return segment_upper_bound(i << 1 | 1, mid + 1, r, val);
    }
}

void segment_modify(int i, int l, int r, int ml, int mr, const Matrix &mm) {
    if (ml <= l && r <= mr) {
        node[i].mat.multi(mm);
        node[i].max = min(node[i].max, mm.a);
        node[i].lazy = true;
        return;
    }
    if (node[i].lazy) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_modify(i << 1, l, mid, ml, mr, mm);
    }
    if (mid + 1 <= mr) {
        segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mm);
    }
    segment_update(i);
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        A = A < a[i] ? a[i] : A;
    }
    for (int i = 1; i <= M; i ++) {
        int l = read_int();
        qr[i] = read_int();
        qnext[i] = qlast[l];
        qlast[l] = i;
    }
    A += 2;
    for (int i = N; i >= 1; i --) {
        anext[i] = alast[a[i]];
        anext[i] = anext[i] ? anext[i] : N + 1;
        alast[a[i]] = i;
    }
    for (int i = 1; i <= A; i ++) {
        if (!alast[i]) {
            if (!amex[N][0]) {
                amex[N][0] = i;
            } else {
                amex[N][1] = i;
                break;
            }
        }
    }
    for (int i = N; i >= 2; i --) {
        amex[i - 1][0] = amex[i][0];
        amex[i - 1][1] = amex[i][1];
        if (i == alast[a[i]]) {
            if (a[i] < amex[i - 1][0]) {
                amex[i - 1][1] = amex[i - 1][0];
                amex[i - 1][0] = a[i];
            } else if (a[i] < amex[i - 1][1]) {
                amex[i - 1][1] = a[i];
            }
        }
    }
    segment_init(1, 1, N);
    for (int l = 1; l <= N; l ++) {
        for (int j = qlast[l]; j; j = qnext[j]) {
            segment_query(1, 1, N, qr[j], qans[j]);
        }
        int pos = segment_upper_bound(1, 1, N, a[l]);
        pos = pos <= l ? l + 1 : pos;
        if (pos <= anext[l] - 1) {
            segment_modify(1, 1, N, pos, anext[l] - 1, Matrix(a[l], 0, INF32));
            
        }
        pos = min(pos, anext[l]) - 1;
        if (l <= pos) {
            segment_modify(1, 1, N, l, pos, Matrix(INF32, INF32, a[l]));
        }
    }
    for (int i = 1; i <= M; i ++) {
        printf("%d %d\n", qans[i][0], qans[i][1]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
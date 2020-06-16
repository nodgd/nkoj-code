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

const int MAX_N = 100000 + 5;
const int MAX_SEG = 1 << 18 | 5;
const int INF32 = 5e8;

int N, M, Q, T;
int a[MAX_N];
struct SegmentNode {
    int s, l, r, m;
    int lr, lm, mr, mm;
    int lmr, lmm, mmr, mmm;
    void reset(int x) {
        s = l = r = m = x;
        lr = lm = mr = mm = -INF32;
        lmr = lmm = mmr = mmm = -INF32;
    }
} node[MAX_SEG], qres;

inline int get_max(int a, int b) {
    return a > b ? a : b;
}
template<typename ... Ty>
inline int get_max(int a, int b, Ty... args) {
    return get_max(a > b ? a : b, args...);
}
SegmentNode operator + (const SegmentNode &a, const SegmentNode &b) {
    SegmentNode c;
    c.s = a.s + b.s;
    c.l = get_max(a.l, a.s + b.l);
    c.r = get_max(a.r + b.s, b.r);
    c.m = get_max(a.m, a.r + b.l, b.m);
    c.lr = get_max(a.lr + b.s, a.l + b.r, a.s + b.lr);
    c.lm = get_max(a.lm, a.lr + b.l, a.l + b.m, a.s + b.lm);
    c.mr = get_max(a.mr + b.s, a.m + b.r, a.r + b.lr, b.mr);
    c.mm = get_max(a.mm, a.mr + b.l, a.m + b.m, a.r + b.lm, b.mm);
    c.lmr = get_max(a.lmr + b.s, a.lm + b.r, a.lr + b.lr, a.l + b.mr, a.s + b.lmr);
    c.lmm = get_max(a.lmm, a.lmr + b.l, a.lm + b.m, a.lr + b.lm, a.l + b.mm, a.s + b.lmm);
    c.mmr = get_max(a.mmr + b.s, a.mm + b.r, a.mr + b.lr, a.m + b.mr, a.r + b.lmr, b.mmr);
    c.mmm = get_max(a.mmm, a.mmr + b.l, a.mm + b.m, a.mr + b.lm, a.m + b.mm, a.r + b.lmm, b.mmm);
    return c;
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i].reset(a[l]);
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        node[i] = node[i << 1] + node[i << 1 | 1];
    }
}
void segment_modify(int i, int l, int r, int pos) {
    if (l == r) {
        node[i].reset(a[l]);
        return;
    }
    int mid = l + r >> 1;
    if (pos <= mid) {
        segment_modify(i << 1, l, mid, pos);
    } else {
        segment_modify(i << 1 | 1, mid + 1, r, pos);
    }
    node[i] = node[i << 1] + node[i << 1 | 1];
}
void segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        qres = qres + node[i];
        return;
    }
    int mid = l + r >> 1;
    if (ql <= mid) {
        segment_query(i << 1, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        segment_query(i << 1 | 1, mid + 1, r, ql, qr);
    }
}

int main() {
    N = read_int();
    M = read_int();
    Q = read_int();
    T = min(N + Q, 100000);
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    segment_build(1, 1, T);
    while (Q --) {
        int op = read_int();
        if (op <= 1) {
            int k = op ? read_int() : ++ N;
            a[k] = read_int();
            segment_modify(1, 1, T, k);
        } else {
            int l = read_int();
            int r = read_int();
            int m = read_int();
            qres.reset(-INF32);
            segment_query(1, 1, T, l, r);
            printf("%d\n", m == 1 ? qres.m : m == 2 ? qres.mm : qres.mmm);
        }
    }
    return 0;
}
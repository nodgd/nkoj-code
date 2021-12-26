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
const int INF32 = 1e9;

int N, M;
inline int max(int a, int b, int c) {
    return a > b ? a > c ? a : c : b > c ? b : c;
}
struct Mat {
    int s, c, l, lc, r, rc, m, cm, mc;
    inline Mat() {
        s = c = lc = rc = cm = mc = 0;
        l = r = m = -INF32; 
    }
    inline Mat(int v) { 
        s = l = r = m = v;
        c = lc = rc = 1;
        cm = mc = 0;
    }
} qres;
inline Mat operator * (const Mat &a, const Mat &b) {
    Mat c;
    c.s = a.s + b.s, c.c = a.c + b.c;
    if (a.l >= a.s + b.l) c.l = a.l, c.lc = a.lc;
    else c.l = a.s + b.l, c.lc = a.c + b.lc;
    if (b.r >= a.r + b.s) c.r = b.r, c.rc = b.rc;
    else c.r = a.r + b.s, c.rc = a.rc + b.c;
    c.m = max(max(a.m, b.m), a.r + b.l);
    if (c.m == a.m) c.cm = a.cm, c.mc = a.mc + b.c;
    else if (c.m == b.m) c.cm = a.c + b.cm, c.mc = b.mc;
    else c.cm = a.c - a.rc, c.mc = b.c - b.lc;
    return c;
}
int root, total;
struct Node {
    int ls, rs, lz;
    Mat po, ne;
    inline void modify(int v) {
        lz = 0, po = Mat(v), ne = Mat(-v);
    }
    inline void flip() {
        lz ^= 1, swap(po, ne);
    }
} node[MAX_N * 3];

#define mid (l + r >> 1)
inline void segment_update(int i) {
    int ls = node[i].ls, rs = node[i].rs;
    node[i].po = node[ls].po * node[rs].po;
    node[i].ne = node[ls].ne * node[rs].ne;
}
inline void segment_pushdown(int i) {
    int &ls = node[i].ls, &rs = node[i].rs;
    node[++ total] = node[ls];
    node[ls = total].flip();
    node[++ total] = node[rs];
    node[rs = total].flip();
    node[i].lz = 0;
}
void segment_build(int &i, int l, int r) {
    i = ++ total;
    if (l == r) return node[i].modify(read_int());
    segment_build(node[i].ls, l, mid);
    segment_build(node[i].rs, mid + 1, r);
    segment_update(i);
}
void segment_modify(int i, int l, int r, int mp, int mv) {
    if (l == r) return node[i].modify(mv);
    mp <= mid ? 
    segment_modify(node[i].ls, l, mid, mp, mv) : 
    segment_modify(node[i].rs, mid + 1, r, mp, mv);
    segment_update(i);
}
void segment_flip(int &i, int l, int r, int fl, int fr) {
    node[++ total] = node[i], i = total;
    if (fl <= l && r <= fr) return node[i].flip();
    if (node[i].lz) segment_pushdown(i);
    if (fl <= mid) segment_flip(node[i].ls, l, mid, fl, fr);
    if (mid < fr) segment_flip(node[i].rs, mid + 1, r, fl, fr);
    segment_update(i);
}
void segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return qres = qres * node[i].po, (void)0;
    if (node[i].lz) segment_pushdown(i);
    if (ql <= mid) segment_query(node[i].ls, l, mid, ql, qr);
    if (mid < qr) segment_query(node[i].rs, mid + 1, r, ql, qr);
}
#undef mid

int main() {
    N = read_int();
    segment_build(root, 1, N);
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        if (read_int() == 0) {
            int k = read_int(), x = read_int();
            segment_modify(root, 1, N, k, x);
        } else {
            int root_ = root, total_ = total, res = 0;
            int ql = read_int(), qr = read_int(), qk = read_int();
            for (int k = 1; k <= qk; k ++) {
                qres = Mat(), segment_query(root, 1, N, ql, qr);
                if (qres.m < 0) break;
                res += qres.m, segment_flip(root, 1, N, ql + qres.cm, qr - qres.mc);
            }
            printf("%d\n", res);
            root = root_, total = total_;
        }
    }
    return 0;
}
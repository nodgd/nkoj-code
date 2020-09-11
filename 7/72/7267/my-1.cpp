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

typedef long long i64;

const int MAX_N = 100000 + 5;
const int MAX_SEG = 1 << 18 | 5;
const int INF32 = 1e9;

inline i64 get_max(i64 a, i64 b, i64 c = -1e18) {
    a = a < b ? b : a;
    a = a < c ? c : a;
    return a;
}

int N, M;
struct Matrix {
    i64 a, b, c, d;
    void operator += (const Matrix &mt) {
        d = get_max(d, mt.d, b + mt.c);
        c = get_max(c, a + mt.c);
        b = get_max(b + mt.a, mt.b);
        a += mt.a;
    }
};
struct SegmentNode {
    i64 ma, mb;
    Matrix lazy;
    void modify(const Matrix &mt) {
        mb = get_max(mb, ma + mt.c, mt.d);
        ma = get_max(ma + mt.a, mt.b);
        lazy += mt;
    }
} node[MAX_SEG];

inline void segment_pushdown(int i, int l, int r) {
    Matrix &mt = node[i].lazy;
    node[i << 1].modify(mt);
    node[i << 1 | 1].modify(mt);
    mt = (Matrix) {0, -INF32, 0, -INF32};
}
inline void segment_update(int i) {
    node[i].ma = get_max(node[i << 1].ma, node[i << 1 | 1].ma);
    node[i].mb = get_max(node[i << 1].mb, node[i << 1 | 1].mb);
}
void segment_modify(int i, int l, int r, int ml, int mr, const Matrix &mt) {
    if (ml <= l && r <= mr) {
        node[i].modify(mt);
        return;
    }
    segment_pushdown(i, l, r);
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_modify(i << 1, l, mid, ml, mr, mt);
    }
    if (mid + 1 <= mr) {
        segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mt);
    }
    segment_update(i);
}
int segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return node[i].mb;
    }
    segment_pushdown(i, l, r);
    int mid = l + r >> 1, res = 0;
    if (ql <= mid) {
        res = get_max(res, segment_query(i << 1, l, mid, ql, qr));
    }
    if (mid + 1 <= qr) {
        res = get_max(res, segment_query(i << 1 | 1, mid + 1, r, ql, qr));
    }
    return res;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        int l = read_int();
        int r = read_int();
        if (op == 1) {
            segment_modify(1, 1, N, l, r, (Matrix) {1, -INF32, 1, -INF32});
            if (1 < l) {
                segment_modify(1, 1, N, 1, l - 1, (Matrix) {-INF32, 0, -INF32, 0});
            }
            if (r < N) {
                segment_modify(1, 1, N, r + 1, N, (Matrix) {-INF32, 0, -INF32, 0});
            }
        } else {
            int res = segment_query(1, 1, N, l, r);
            printf("%d\n", res);
        }
    }
    return 0;
}
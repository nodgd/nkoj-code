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
const int INF32 = 999999999;

int N, M, Q, a[MAX_N];
int T, K;

struct Matrix {
    int x[7][7];
    inline void clear(int ty) {
        for (int i = 0; i <= K; i ++) {
            for (int j = 0; j <= K; j ++) {
                x[i][j] = -INF32;
            }
        }
        if (ty == 1) {
            for (int i = 0; i <= K; i ++) {
                x[i][i] = 0;
            }
        }
    }
    inline void reset(int val) {
        clear(0);
        for (int i = 0; i < M; i ++) {
            x[i << 1][i << 1] = val;
            x[i << 1][i ? i - 1 << 1 | 1 : K] =  val;
            x[i << 1 | 1][i << 1 | 1] = 0;
            x[i << 1 | 1][i << 1] = val;
            x[i << 1 | 1][i ? i - 1 << 1 | 1 : K] = val;
        }
        x[K][K] = 0;
    }
} node[MAX_SEG], qres;
void matrix_multi(Matrix &c, const Matrix &a, const Matrix &b) {
    static int x[11][11];
    for (int i = 0; i <= K; i ++) {
        for (int k = 0; k <= K; k ++) {
            for (int j = 0; j <= K; j ++) {
                x[i][j] = max(x[i][j], a.x[i][k] + b.x[k][j]);
            }
        }
    }
    for (int i = 0; i <= K; i ++) {
        for (int j = 0; j <= K; j ++) {
            c.x[i][j] = x[i][j];
            x[i][j] = -INF32;
        }
    }
}

void segment_build(int i, int l, int r) {
    if (l == r) {
        int x = l <= N ? read_int() : 0;
        node[i].reset(x);
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        matrix_multi(node[i], node[i << 1 | 1], node[i << 1]);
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
    matrix_multi(node[i], node[i << 1 | 1], node[i << 1]);
}
void segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        matrix_multi(qres, node[i], qres);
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
    K = M << 1;
    matrix_multi(qres, qres, qres); //multi首次调用会算错
    segment_build(1, 1, T);
    while (Q --) {
        int op = read_int();
        if (op <= 1) {
            int k = op ? read_int() : ++ N;
            int x = read_int();
            a[k] = x;
            segment_modify(1, 1, T, k);
        } else {
            int l = read_int();
            int r = read_int();
            int m = read_int();
            qres.clear(1);
            segment_query(1, 1, T, l, r);
            printf("%d\n", qres.x[m - 1 << 1 | 1][K]);
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
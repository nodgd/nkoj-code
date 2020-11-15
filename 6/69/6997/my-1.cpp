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

const int MAX_N = 5;
const int MAX_2N = 1 << 5 | 5;
const int MAX_M = 200000 + 5;
const int MAX_SEG = 1 << 19 | 5;
const int INF32 = 1e7;

int N, M, Q;
struct Matrix {
    int x[MAX_N][MAX_N];
};

int val[MAX_M];
Matrix mt[MAX_2N], node[MAX_SEG], qres;

inline void matrix_reset(Matrix &a) {
    for (int i = 0; i < N; i ++) {
        register *ai = a.x[i];
        for (register int j = 0; j < N; j ++) {
            ai[j] = INF32;
        }
        ai[i] = 0;
    }
}
inline void matrix_multi(Matrix &a, const Matrix &b, const Matrix &c) {
    for (int i = 0; i < N; i ++) {
        register int *ai = a.x[i];
        for (register int j = 0; j < N; j ++) {
            ai[j] = INF32;
        }
    }
    for (int i = 0; i < N; i ++) {
        for (int k = 0; k < N; k ++) {
            register int *ai = a.x[i];
            register int bik = b.x[i][k];
            register const int *ck = c.x[k];
            for (register int j = 0; j < N; j ++) {
                ai[j] = min(ai[j], bik + ck[j]);
            }
        }
    }
}
inline void matrix_muleq(Matrix &a, const Matrix &b) {
    static int x[MAX_N][MAX_N];
    for (int i = 0; i < N; i ++) {
        register int *ai = a.x[i];
        register int *xi = x[i];
        for (int j = 0; j < N; j ++) {
            xi[j] = ai[j];
            ai[j] = INF32;
        }
    }
    for (int i = 0; i < N; i ++) {
        for (int k = 0; k < N; k ++) {
            register int *ai = a.x[i];
            register int xik = x[i][k];
            register const int *bk = b.x[k];
            for (register int j = 0; j < N; j ++) {
                ai[j] = min(ai[j], xik + bk[j]);
            }
        }
    }
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i] = mt[val[l]];
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        matrix_multi(node[i], node[i << 1], node[i << 1 | 1]);
    }
}
void segment_modify(int i, int l, int r, int mp) {
    if (l == r) {
        node[i] = mt[val[l]];
        return;
    }
    int mid = l + r >> 1;
    if (mp <= mid) {
        segment_modify(i << 1, l, mid, mp);
    } else {
        segment_modify(i << 1 | 1, mid + 1, r, mp);
    }
    matrix_multi(node[i], node[i << 1], node[i << 1 | 1]);
}
void segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        matrix_muleq(qres, node[i]);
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
    for (int i = 0; i < N; i ++) {
        for (int j = 1; j <= M; j ++) {
            val[j] |= read_int() << i;
        }
    }
    for (int x = 0; x < 1 << N; x ++) {
        for (int i = 0; i < N; i ++) {
            for (int j = i; j < N; j ++) {
                int xij = ~x >> i & (1 << j - i + 1) - 1;
                mt[x].x[j][i] = mt[x].x[i][j] = xij ? INF32 : j - i;
            }
        }
    }
    segment_build(1, 1, M);
    while (Q --) {
        int op = read_int();
        int a = read_int() - 1;
        int b = read_int();
        if (op == 1) {
            val[b] ^= 1 << a;
            segment_modify(1, 1, M, b);
        } else {
            int c = read_int() - 1;
            int d = read_int();
            if (b > d) {
                printf("-1\n");
            } else {
                matrix_reset(qres);
                segment_query(1, 1, M, b, d);
                if (qres.x[a][c] < INF32) {
                    printf("%d\n", qres.x[a][c] + d - b);
                } else {
                    printf("-1\n");
                }
            }
        }
    }
    return 0;
}
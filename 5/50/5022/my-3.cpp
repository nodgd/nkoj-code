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

const int MAX_N = 300000 + 5;

int N, M, Q;
int ey[MAX_N << 1], ez[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int xsum[MAX_N], a[MAX_N];
int ql[MAX_N], qz[MAX_N], qnext[MAX_N], qlast[MAX_N];
struct LinearBasis {
    int n, bx[31], bp[31];
    inline int query(int x, int p) {
        for (int i = 0; i < n && bp[i] >= p && x; i ++) {
            x = min(x, x ^ bx[i]);
        }
        return x;
    }
    inline void push(int x, int p) {
        for (int i = 0; i < n && x; i ++) {
            swap(x, bx[i]);
            swap(p, bp[i]);
            for (int j = 0; j <= i; j ++) {
                if (x > (x ^ bx[j])) {
                    x ^= bx[j];
                }
            }
        }
        if (x) {
            bx[n] = x;
            bp[n] = p;
            n ++;
        }
    }
} lb;

void dfs_xsum(int u, int fa) {
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            xsum[v] = xsum[u] ^ ez[j];
            dfs_xsum(v, u);
        }
    }
}
int main() {
    N = read_int();
    M = read_int();
    Q = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        ey[j] = y;
        ez[j] = z;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        ez[j] = z;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    dfs_xsum(1, 0);
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        a[i] = z ^ xsum[x] ^ xsum[y];
    }
    for (int i = 1; i <= Q; i ++) {
        int x = read_int();
        int y = read_int();
        ql[i] = read_int();
        int r = read_int();
        qz[i] = xsum[x] ^ xsum[y];
        qnext[i] = qlast[r];
        qlast[r] = i;
    }
    for (int r = 1; r <= M; r ++) {
        lb.push(a[r], r);
        for (int i = qlast[r]; i; i = qnext[i]) {
            qz[i] = lb.query(qz[i], ql[i]);
        }
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%d\n", qz[i]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
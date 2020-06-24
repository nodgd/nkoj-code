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

char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_int(int x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}

const int MAX_N = 300000 + 5;
const int K = 29;

int N, M, Q;
int ey[MAX_N << 1], ez[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int xsum[MAX_N], a[MAX_N];
int ql[MAX_N], qz[MAX_N], qnext[MAX_N], qlast[MAX_N];
struct LinearBasis {
    int bx[32], bp[32];
    inline int query(int x, int p) {
        for (register int i = K; i >= 0 && x; i --) {
            if (bp[i] >= p && x > (x ^ bx[i])) {
                x ^= bx[i];
            }
        }
        return x;
    }
    inline void push(register int x, register int p) {
        for (register int i = K; i >= 0 && x; i --) {
            if (x >> i & 1) {
                if (bx[i] == 0) {
                    bx[i] = x;
                    bp[i] = p;
                    break;
                }
                if (bp[i] < p) {
                    swap(x, bx[i]);
                    swap(p, bp[i]);
                }
                x ^= bx[i];
            }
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
        write_int(qz[i]);
        write_char('\n');
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_i64() {
    i64 x = 0;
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
inline void write_i64(i64 x) {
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

const int MAX_N = 20 + 5;
const int MAX_2N = 1 << 20 | 5;

int n, N;
i64 T, P;
i64 f[MAX_2N], g[MAX_2N];

struct Matrix {
    int x[MAX_N][MAX_N];
    Matrix(int v) {
        for (int i = 0; i <= n; i ++) {
            for (int j = 0; j <= n; j ++) {
                x[i][j] = 0;
            }
            x[i][i] = v;
        }
    }
    void operator *= (const Matrix &b) {
        static int y[MAX_N][MAX_N];
        for (int i = 0; i <= n; i ++) {
            for (int k = 0; k <= n; k ++) {
                for (int j = 0; j <= n; j ++) {
                    y[i][j] = (y[i][j] + 1ll * x[i][k] * b.x[k][j]) % P;
                }
            }
        }
        for (int i = 0; i <= n; i ++) {
            for (int j = 0; j <= n; j ++) {
                x[i][j] = y[i][j], y[i][j] = 0;
            }
        }
    }
    void power(i64 n) {
        Matrix c(1);
        for (; n; n >>= 1) {
            if (n & 1) c *= *this;
            *this *= *this;
        }
        *this = c;
    }
};

inline i64 multi_mod(i64 a, i64 b) {
    i64 t = (long double) a * b / P + 0.5;
    i64 c = a * b - t * P;
    return c >= 0 ? c : c + P;
}
void fwt(i64 a[], int n, int ty) {
    for (int m = 1; m < n; m <<= 1) {
        for (int k = 0; k < n; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                i64 t0 = a[i], t1 = a[i + m];
                a[i] = t0 + t1;
                a[i] -= a[i] >= P ? P : 0;
                a[i + m] = t0 - t1;
                a[i + m] += a[i + m] < 0 ? P : 0;
            }
        }
    }
    if (ty == 1) return;
    for (int i = 0; i < n; i ++) {
        a[i] /= n;
    }
}

int main() {
    N = read_i64();
    T = read_i64();
    P = read_i64();
    for (n = 0; 1 << n < N; n ++);
    Matrix a(0);
    for (int i = 1; i <= n; i ++) {
        a.x[i - 1][i] = n - i + 1;
        a.x[i][i - 1] = i;
    }
    a.power(T);
    for (int i = 1; i < N; i ++) {
        g[i] = g[i >> 1] + (i & 1);
    }
    for (int i = 0; i < N; i ++) {
        f[i] = read_i64();
        g[i] = a.x[g[i]][0];
    }
    P *= N;
    fwt(f, N, 1);
    fwt(g, N, 1);
    for (int i = 0; i < N; i ++) {
        f[i] = multi_mod(f[i], g[i]);
    }
    fwt(f, N, -1);
    for (int i = 0; i < N; i ++) {
        write_i64(f[i]), write_char('\n');
    }
    write_flush();
    return 0;
}
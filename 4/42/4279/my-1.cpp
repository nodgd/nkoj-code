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

const int MAX_N = 1000 + 5;
const int P = 1000000007;

int N, T;
struct Matrix {
    int x[MAX_N][MAX_N];
    Matrix(int v = 0) {
        clear(v);
    }
    void clear(int v) {
        memset(x, 0, sizeof(x));
        for (int i = 1; i <= N; i ++) {
            x[i][i] = v;
        }
    }
    void operator *= (const Matrix &b) {
        static int y[MAX_N][MAX_N];
        for (int i = 1; i <= N; i ++) {
            for (int k = 1; k <= N; k ++) {
                for (int j = 1; j <= N; j ++) {
                    y[i][j] = (y[i][j] + 1ll * x[i][k] * b.x[k][j]) % P;
                }
            }
        }
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                x[i][j] = y[i][j];
                y[i][j] = 0;
            }
        }
    }
    void power(int b) {
        static Matrix c;
        c.clear(1);
        for (; b; b >>= 1) {
            if (b & 1) {
                c *= *this;
            }
            *this *= *this;
        }
        *this = c;
    }
} a;
int f1[MAX_N], ans;

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

int main() {
    N = read_int();
    T = read_int();
    for (int i = 1; i <= N; i ++) {
        f1[i] = read_int();
    }
    for (int i = 1; i <= N; i ++) {
        int c = 0;
        for (int j = 1; j <= N; j ++) {
            c += a.x[i][j] = read_int();
        }
        assert(c);
        c = power_mod(c, P - 2);
        for (int j = 1; j <= N; j ++) {
            a.x[i][j] *= c;
        }
    }
    if (T > 1) {
        a.power(T);
    }
    for (int i = 1; i <= N; i ++) {
        int g1 = 0, g2 = 0;
        for (int j = 1, x; j <= N; j ++) {
            if (x = a.x[i][j]) {
                int xf = 1ll * x * f1[j] % P;
                int xf2 = (1ll * xf * xf + (P + 1ll - x) * xf) % P;
                g2 = (g2 + 2ll * g1 * xf + xf2) % P;
                g1 += xf, g1 -= g1 >= P ? P : 0;
                printf("i=%d, j=%d, x=%d, xf=%d, xf2=%d g1=%d, g2=%d\n", i, j, x, xf, xf2, g1, g2);
            }
        }
        g2 -= g1, g2 += g2 < 0 ? P : 0;
        g2 += g2 & 1 ? P : 0, g2 >>= 1;
        ans += g2, ans -= ans >= P ? P : 0;
        printf("g2=%d, ans=%d\n", g2, ans);
    }
    printf("%d\n", ans);
    return 0;
}
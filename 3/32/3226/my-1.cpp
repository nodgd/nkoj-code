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
inline void write_string(const char* s) {
    for (; *s; write_char(*s ++));
}

const int MAX_NTT = 1 << 18 | 5;
const int P = 998244353, g = 3;

int power_mod(int a, int b) {
    int c = 1;
    for (; b; a = 1ll * a * a % P, b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
    }
    return c;
}

namespace Poly {
    const int* ntt_get_rev(int n) {
        static int* rev[MAX_NTT];
        if (!rev[n]) {
            register int* rn = new int [n];
            rn[0] = 0;
            for (register int i = 0, j = 0; i < n; i ++) {
                rn[i] = i < j ? j : i;
                for (register int k = n >> 1; (j ^= k) < k; k >>= 1);
            }
            rev[n] = rn;
        }
        return rev[n];
    }
    const int* ntt_get_omega(int m) {
        static int *w[MAX_NTT];
        if (!w[m]) {
            register int* wm = new int[m];
            register int w0 = power_mod(g, (P - 1 >> 1) / m);
            wm[0] = 1;
            if (m > 1) {
                register const int* wk = ntt_get_omega(m >> 1);
                for (register int i = 0; i < m; i += 2) wm[i + 1] = 1ll * (wm[i] = wk[i >> 1]) * w0 % P;
            }
            w[m] = wm;
        }
        return w[m];
    }
    void ntt(int a[], int n, int ty) {
        const int* rev = ntt_get_rev(n);
        register int t0, t1;
        for (int i = 0; i < n; i ++) t0 = a[i], a[i] = a[rev[i]], a[rev[i]] = t0;
        for (int m = 1; m < n; m <<= 1) {
            const int *w = ntt_get_omega(m);
            for (register int k = 0; k < n; k += m << 1) {
                for (register int i = k; i < k + m; i ++) {
                    t0 = a[i];
                    t1 = 1ll * a[i + m] * w[i - k] % P;
                    a[i] = t0 + t1 - (t0 + t1 >= P ? P : 0);
                    a[i + m] = t0 - t1 + (t0 - t1 < 0 ? P : 0);
                }
            }
        }
        if (ty == 1) return;
        for (register int i = 1; i < n - i; i ++) t0 = a[i], a[i] = a[n - i], a[n - i] = t0;
        t0 = power_mod(n, P - 2);
        for (register int i = 0; i < n; i ++) a[i] = 1ll * a[i] * t0 % P;
    }
    void inv(const int a[], int b[], int c[], int n) {
        if (n <= 64) {
            b[0] = power_mod(a[0], P - 2);
            for (register int i = 1, t; i < n; i ++) {
                for (int j = t = 0; j < i; j ++) t = (t + 1ll * b[j] * a[i - j]) % P;
                b[i] = ((long long) P - t) * b[0] % P;
            }
        } else {
            inv(a, b, c, n >> 1);
            for (register int i = 0; i < n; i ++) c[i] = a[i];
            ntt(b, n << 1, 1);
            ntt(c, n << 1, 1);
            for (register int i = 0; i < n << 1; i ++) b[i] = b[i] * (2 - 1ll * b[i] * c[i] % P + P) % P;
            ntt(b, n << 1, -1);
            memset(b + n, 0, sizeof(int) * n);
        }
    }
}

int main() {
    static int N, M, n;
    static int a[MAX_NTT], b[MAX_NTT], c[MAX_NTT];
    while ((N = read_int()) >= 0 && (M = read_int()) >= 0) {
        for (register int i = 0; i <= N; i ++) a[i] = read_int();
        if (a[0] == 0) {
            write_string("stQ nodgd Orz\n");
        } else {
            for (n = 1; n <= M; n <<= 1);
            Poly::inv(a, b, c, n);
            for (register int i = 0; i <= M; i ++) write_int(b[i]), write_char(i < M ? ' ' : '\n');
            memset(b, 0, sizeof(int) * n);
            memset(c, 0, sizeof(int) * n * 2);
        }
        memset(a, 0, sizeof(int) * (N + 1));
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
#include <stdio.h>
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
inline int read_string(char* s) {
    char* s0 = s;
    for (char ch = read_char(); ch > ' '; ch = read_char()) {
        *s ++ = ch;
    }
    return s - s0;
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

typedef unsigned long long u64;
typedef double f64;

struct c64 {
    f64 re, im;
    inline c64 operator + (const c64 &b) const { return (c64){re + b.re, im + b.im}; }
    inline c64 operator - (const c64 &b) const { return (c64){re - b.re, im - b.im}; }
    inline c64 operator * (const c64 &b) const { return (c64){re * b.re - im * b.im, im * b.re + re * b.im}; }
};

const int MAX_N = 100000 + 5;
const int MAX_FFT = 1 << 18;
const f64 PI = 3.1415926535897932384626433832795;

c64 a[MAX_FFT], b[MAX_FFT], w[MAX_FFT];
int rev[MAX_FFT], aa[MAX_N], bb[MAX_N], ans[MAX_N << 1];
char buf[MAX_N];
int A, B, Q, n;


int main() {
    A = read_int();
    B = read_int();
    read_string(buf);
    for (register int i = 0; i < A; i ++) a[i].re = aa[i + 1] = buf[i] - '0';
    read_string(buf);
    for (register int i = 0; i < B; i ++) b[B - 1 - i].re = bb[i + 1] = buf[i] - '0';

    for (n = 1; n <= A + B - 2; n <<= 1);
    for (register int i = 0, j = 0; i < n; rev[++ i] = j) 
    for (register int k = n >> 1; (j ^= k) < k; k >>= 1);
    //fft(a, n, 1), fft(b, n, 1);
    register c64 c;
    w[0].re = 1;
    for (register int i = 0; i < n; i ++) if (i < rev[i]) c = a[i], a[i] = a[rev[i]], a[rev[i]] = c;
    for (register int i = 0; i < n; i ++) if (i < rev[i]) c = b[i], b[i] = b[rev[i]], b[rev[i]] = c;
    for (register int m = 1; m < n; m <<= 1) {
        c.re = cos(PI / m), c.im = sin(PI / m);
        for (register int i = m - 1; i >= 0; i --) w[i << 1 | 1] = c * (w[i << 1] = w[i]);
        for (register int k = 0; k < n; k += m << 1)
        for (register int i = k; i < k + m; i ++) c = a[i + m] * w[i - k], a[i + m] = a[i] - c, a[i] = a[i] + c;
        for (register int k = 0; k < n; k += m << 1)
        for (register int i = k; i < k + m; i ++) c = b[i + m] * w[i - k], b[i + m] = b[i] - c, b[i] = b[i] + c;
    }

    for (register int i = 0; i < n; i ++) a[i] = a[i] * b[i];
    //fft(q, n, -1);
    for (register int i = 0; i < n; i ++) if (i < rev[i]) c = a[i], a[i] = a[rev[i]], a[rev[i]] = c;
    for (register int m = 1; m < n; m <<= 1) {
        c.re = cos(PI / m), c.im = -sin(PI / m);
        for (register int i = m - 1; i >= 0; i --) w[i << 1 | 1] = (w[i << 1] = w[i]) * c;
        for (register int k = 0; k < n; k += m << 1)
        for (register int i = k; i < k + m; i ++) c = a[i + m] * w[i - k], a[i + m] = a[i] - c, a[i] = a[i] + c;
    }

    c.re = 1.0 / n;
    for (register int i = 0; i <= A + B - 2; i ++) ans[i] = (int) (a[i].re * c.re + 0.5);
    for (register int i = 1; i <= A; i ++) aa[i] += aa[i - 1];
    for (register int i = 1; i <= B; i ++) bb[i] += bb[i - 1];
    for (register int d = 0; d < A; d ++) ans[B - 1 + d] = min(B, A - d) - (aa[min(A, B + d)] - aa[d]) - bb[min(B, A - d)] + ans[B - 1 + d] * 2;
    for (register int d = 1; d < B; d ++) ans[B - 1 - d] = min(A, B - d) - aa[min(A, B - d)] - (bb[min(B, A + d)] - bb[d]) + ans[B - 1 - d] * 2;
    Q = read_int();
    while (Q --) {
        register int i = read_int();
        register int j = read_int();
        write_int(ans[B - 1 + i - j]);
        write_char('\n');
    }
    write_flush();
    return 0;
}
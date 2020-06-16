#include <bits/stdc++.h>

using namespace std;

typedef double f64;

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
inline f64 read_f64() {
    f64 x = 0;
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
    if (ch == '.') {
        f64 y = 0.1;
        for (ch = read_char(); ch >= '0' && ch <= '9'; ch = read_char(), y *= 0.1) {
            x += y * (ch - '0');
        }
    }
    return flag ? -x : x;
}

struct c64 {
    f64 re, im;
    inline c64 operator + (const c64 &b) const { return (c64){re + b.re, im + b.im}; }
    inline c64 operator - (const c64 &b) const { return (c64){re - b.re, im - b.im}; }
    inline c64 operator * (const c64 &b) const { return (c64){re * b.re - im * b.im, im * b.re + re * b.im}; }
};

const int MAX_FFT = 1 << 18;
const f64 PI = 3.1415926535897932384626433832795;

int rev[MAX_FFT];
c64 q[MAX_FFT], d[MAX_FFT], w[MAX_FFT];

int main() {
    register int N = read_int(), n;
    register c64 c;
    for (n = 1; n <= N * 2; n <<= 1);
    for (register int i = 1; i <= N; i ++) q[i].re = read_f64();
    for (register int i = 1; i <= N; i ++) d[i].re = 1.0 / (1.0 * i * i);
    for (register int i = 1; i <= N; i ++) d[N - i].im = -1.0 / (1.0 * i * i);
    for (register int i = 0, j = 0; i < n; rev[++ i] = j) 
    for (register int k = n >> 1; (j ^= k) < k; k >>= 1);

    //fft(q, n, 1), fft(d, n, 1);
    w[0].re = 1;
    for (register int i = 0; i < n; i ++) if (i < rev[i]) c = q[i], q[i] = q[rev[i]], q[rev[i]] = c;
    for (register int i = 0; i < n; i ++) if (i < rev[i]) c = d[i], d[i] = d[rev[i]], d[rev[i]] = c;
    for (register int m = 1; m < n; m <<= 1) {
        c.re = cos(PI / m), c.im = sin(PI / m);
        for (register int i = m - 1; i >= 0; i --) w[i << 1 | 1] = c * (w[i << 1] = w[i]);
        for (register int k = 0; k < n; k += m << 1)
        for (register int i = k; i < k + m; i ++) c = q[i + m] * w[i - k], q[i + m] = q[i] - c, q[i] = q[i] + c;
        for (register int k = 0; k < n; k += m << 1)
        for (register int i = k; i < k + m; i ++) c = d[i + m] * w[i - k], d[i + m] = d[i] - c, d[i] = d[i] + c;
    }

    for (register int i = 0; i < n; i ++) q[i] = q[i] * d[i];
    //fft(q, n, -1);
    for (register int i = 0; i < n; i ++) if (i < rev[i]) c = q[i], q[i] = q[rev[i]], q[rev[i]] = c;
    for (register int m = 1; m < n; m <<= 1) {
        c.re = cos(PI / m), c.im = -sin(PI / m);
        for (register int i = m - 1; i >= 0; i --) w[i << 1 | 1] = (w[i << 1] = w[i]) * c;
        for (register int k = 0; k < n; k += m << 1)
        for (register int i = k; i < k + m; i ++) c = q[i + m] * w[i - k], q[i + m] = q[i] - c, q[i] = q[i] + c;
    }

    c.re = 1.0 / n;
    for (register int i = 1; i <= N; i ++) printf("%.2lf\n", (q[i].re + q[N + i].im) * c.re);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
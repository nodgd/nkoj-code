#include <bits/stdc++.h>

using namespace std;

typedef double f64;

struct c64 { f64 re, im; };
inline void c64_add(register c64 &c, register const c64 &a, register const c64 &b) {
    c.re = a.re + b.re, c.im = a.im + b.im;
}
inline void c64_sub(register c64 &c, register const c64 &a, register const c64 &b) {
    c.re = a.re - b.re, c.im = a.im - b.im;
}
inline void c64_mul(register c64 &c, register const c64 &a, register const c64 &b) {
    c.re = a.re * b.re - a.im * b.im, c.im = a.re * b.im + a.im * b.re;
}
inline void c64_muleq(register c64 &a, register const c64 &b) {
    register const f64 re = a.re * b.re - a.im * b.im, im = a.re * b.im + a.im * b.re;
    a.re = re, a.im = im;
}

const int MAX_FFT = 1 << 18 | 5;
const f64 PI = 3.1415926535897932384626433832795;

int N, n;
c64 q[MAX_FFT], d[MAX_FFT];

const c64* fft_get_omega(int m) {
    static c64 w_[MAX_FFT];
    static c64* wh = w_;
    static map<int,c64*> w;
    if (!w.count(m)) {
        wh[0].re = 1;
        const f64 theta = PI / m;
        register c64 wn = c64{cos(theta), sin(theta)};
        for (int i = 1; i < m; i ++) {
            c64_mul(wh[i], wh[i - 1], wn);
        }
        w[m] = wh;
        wh += m;
    }
    return w[m];
}

void fft(c64 a[], int n, int ty) {
    register c64 tmp;
    for (int i = 0, j = 0; i < n; i ++) {
        if (i < j) tmp = a[i], a[i] = a[j], a[j] = tmp;
        for (int k = n >> 1; (j ^= k) < k; k >>= 1);
    }
    for (int m = 1; m < n; m <<= 1) {
        const c64* w = fft_get_omega(m);
        for (register int k = 0; k < n; k += m << 1) {
            for (register int i = k; i < k + m; i ++) {
                c64_mul(tmp, a[i + m], w[i - k]);
                c64_sub(a[i + m], a[i], tmp);
                c64_add(a[i], a[i], tmp);
            }
        }
    }
    if (ty == -1) {
        f64 t = 1.0 / n;
        a[0].re *= t, a[0].im *= t;
        for (register int i = 1, j = n - 1; i < j; i ++, j --) {
            tmp = a[i];
            a[i].re = a[j].re * t;
            a[i].im = a[j].im * t;
            a[j].re = tmp.re * t;
            a[j].im = tmp.im * t;
        }
        a[n >> 1].re *= t, a[n >> 1].im *= t;
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%lf", &q[i].re);
        f64 t = 1.0 / (1ll * i * i);
        d[i].re = t;
        d[N - i].im = -t;
    }
    for (n = 1; n <= N * 2; n <<= 1);
    fft(q, n, 1);
    fft(d, n, 1);
    for (int i = 0; i < n; i ++) printf("q[%d]= %13.2lf + %13.2lfI\n", i, q[i].re, q[i].im);
    for (int i = 0; i < n; i ++) printf("d[%d]= %13.2lf + %13.2lfI\n", i, d[i].re, d[i].im);
    for (int i = 0; i < n; i ++) {
        c64_muleq(d[i], q[i]);
    }
    fft(d, n, -1);
    for (int i = 1; i <= N; i ++) {
        f64 t = d[i].re + d[N + i].im;
        printf("%.2lf\n", t);
    }
    return 0;
}

#include <bits/stdc++.h>

using namespace std;

typedef double f64;

struct c64 {
    f64 re, im;
    inline c64() {}
    inline c64(f64 re_, f64 im_) : re(re_), im(im_) {}
    inline const c64 operator + (register const c64 &b) const { return move(c64(re + b.re, im + b.im)); }
    inline const c64 operator - (register const c64 &b) const { return move(c64(re - b.re, im - b.im)); }
    inline const c64 operator * (register const c64 &b) const { return move(c64(re * b.re - im * b.im, im * b.re + re * b.im)); }
};

const int MAX_FFT = 1 << 18 | 5;
const f64 PI = 3.1415926535897932384626433832795;

int N, n;
c64 q[MAX_FFT], dl[MAX_FFT], dr[MAX_FFT];

const c64* fft_get_omega(int m) {
    static c64 w_[MAX_FFT];
    static c64* wh = w_;
    static map<int,c64*> w;
    if (!w.count(m)) {
        wh[0].re = 1;
        const f64 theta = PI / m;
        register c64 wn = c64(cos(theta), sin(theta));
        for (int i = 1; i < m; i ++) {
            wh[i] = wh[i - 1] * wn;
        }
        w[m] = wh;
        wh += m;
    }
    return w[m];
}


void fft(c64 a[], int n, int ty) {
    for (int i = 0, j = 0; i < n; i ++) {
        if (i < j) {
            register const c64 tmp = a[i];
            a[i] = a[j], a[j] = tmp;
        }
        for (int k = n >> 1; (j ^= k) < k; k >>= 1);
    }
    for (int m = 1; m < n; m <<= 1) {
        const c64* w = fft_get_omega(m);
        for (register int k = 0; k < n; k += m << 1) {
            for (register int i = k; i < k + m; i ++) {
                register c64 t = a[i + m] * w[i - k];
                a[i + m] = a[i] - t;
                a[i] = a[i] + t;
            }
        }
    }
    if (ty == -1) {
        f64 t = 1.0 / n;
        a[0].re *= t, a[0].im *= t;
        for (register int i = 1, j = n - 1; i < j; i ++, j --) {
            register const c64 tmp = a[i];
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
        dl[i].re = t;
        dr[N - i].re = -t;
    }
    for (n = 1; n <= N * 2; n <<= 1);
    fft(q, n, 1);
    fft(dl, n, 1);
    fft(dr, n, 1);
    for (int i = 0; i < n; i ++) {
        dl[i] = q[i] * dl[i];
        dr[i] = q[i] * dr[i];
    }
    fft(dl, n, -1);
    fft(dr, n, -1);
    for (int i = 1; i <= N; i ++) {
        f64 t = dl[i].re + dr[N + i].re;
        printf("%.2lf\n", t);
    }
    return 0;
}

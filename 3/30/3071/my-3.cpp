#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef double f64;

struct c64 {
    f64 re, im;
    c64() {}
    c64(f64 re_, f64 im_) : re(re_), im(im_) {}
    inline const c64 operator + (register const c64 &b) const { return c64(re + b.re, im + b.im); }
    inline const c64 operator - (register const c64 &b) const { return c64(re - b.re, im - b.im); }
    inline const c64 operator * (register const c64 &b) const { return c64(re * b.re - im * b.im, re * b.im + im * b.re); }
};

const int MAX_N = 1 << 18 | 5;
const f64 PI = 3.1415926535897932384626433832795;

inline int upto2(int n) {
    int m = 1;
    while (m < n) {
        m <<= 1;
    }
    return m;
}

int read_bigint(c64 a[]) {
    static char s[MAX_N << 2];
    gets(s);
    int len = strlen(s);
    for (int i = len - 1; i >= 0; i --) {
        a[i >> 1].re = a[i >> 1].re * 10 + (s[len - 1 - i] - '0');
    }
    return (len - 1 >> 1) + 1;
}

const int* fft_get_rev(int n) {
    static int rev[MAX_N];
    if (!rev[1]) {
        for (int i = 0, j = 0; i < n; i ++) {
            rev[i] = j;
            for (int k = n >> 1; (j ^= k) < k; k >>= 1);
        }
    }
    return rev;
}

const c64* fft_get_omega(int m) {
    static c64 w_[MAX_N];
    static c64* w[32];
    static c64* wh = w_;
    int logm = log2(m) + 0.5;
    if (!w[logm]) {
        const f64 theta = PI / m;
        register c64 w0 = c64(cos(theta), sin(theta));
        wh[0].re = 1;
        for (register int i = 1; i < m; i ++) {
            wh[i] = wh[i - 1] * w0;
        }
        w[logm] = wh;
        wh += m;
    }
    return w[logm];
}

void fft_core(c64 a[], int n) {
    const int* rev = fft_get_rev(n);
    for (int i = 0; i < n; i ++) {
        if (i < rev[i]) {
            swap(a[i], a[rev[i]]);
        }
    }
    for (int m = 1; m < n; m <<= 1) {
        register const c64* w = fft_get_omega(m);
        for (register int k = 0; k < n; k += m << 1) {
            for (register int i = k; i < k + m; i ++) {
                register c64 t1 = a[i + m] * w[i - k];
                a[i + m] = a[i] - t1;
                a[i] = a[i] + t1;
            }
        }
    }
}

void fft(c64 a[], int n, int ty) {
    fft_core(a, n);
    if (ty == -1) {
        reverse(a + 1, a + n);
        f64 t = 1.0 / n;
        for (int i = 0; i < n; i ++) {
            a[i].re *= t;
            a[i].im *= t;
        }
    }
}

int main() {
    static c64 a[MAX_N], b[MAX_N];
    static int c[MAX_N];
    int na = read_bigint(a);
    int nb = read_bigint(b);
    int n = upto2(na + nb - 1);
    fft(a, n, 1);
    fft(b, n, 1);
    for (int i = 0; i < n; i ++) {
        a[i] = a[i] * b[i];
    }
    fft(a, n, -1);
    register i64 ov = 0;
    for (int i = 0; i <= n; i ++) {
        ov += a[i].re + 0.5;
        c[i] = ov % 100;
        ov /= 100;
    }
    register int sc = 0;
    for (int i = n; i >= 0; i --) {
        if ((sc += c[i]) > 0) {
            printf(sc == c[i] ? "%d" : "%02d", c[i]);
        }
    }
    if (sc == 0) {
        printf("%d", 0);
    }
    printf("\n");
    return 0;
}
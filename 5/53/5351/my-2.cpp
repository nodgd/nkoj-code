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

typedef long long i64;
typedef double f64;
const int MAX_FFT = 1 << 19 | 5;
const f64 PI = 3.1415926535897932384626433832795;

struct c64 {
    f64 re, im;
};
inline c64 operator + (register const c64 &a, register const c64 &b) {
    return (c64) {a.re + b.re, a.im + b.im};
}
inline c64 operator - (register const c64 &a, register const c64 &b) {
    return (c64) {a.re - b.re, a.im - b.im};
}
inline c64 operator * (register const c64 &a, register const c64 &b) {
    return (c64) {a.re * b.re - a.im * b.im, a.re * b.im + a.im * b.re};
}

int N, P;
inline int power_mod(int a, int b) {
    int c = 1;
    while (b) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
        b >>= 1;
    }
    return c;
}
namespace Poly {
    const int* fft_get_rev(int n) {
        static int* rev[MAX_FFT];
        if (!rev[n]) {
            register int* rn = new int[n];
            for (int i = 0, j = 0; i < n; i ++) {
                rn[i] = max(i, j);
                for (int k = n >> 1; (j ^= k) < k; k >>= 1);
            }
            rev[n] = rn;
        }
        return rev[n];
    }
    const c64* fft_get_omega(int m) {
        static c64* w[MAX_FFT];
        if (!w[m]) {
            register c64* wm = new c64[m];
            if (m == 1) {
                wm[0].re = 1, wm[0].im = 0;
            } else {
                register const c64* wl = fft_get_omega(m >> 1);
                register c64 ww = (c64) {cos(PI / m), sin(PI / m)};
                for (int i = m - 2; i >= 0; i -= 2) {
                    wm[i + 1] = (wm[i] = wl[i >> 1]) * ww;
                }
            }
            w[m] = wm;
        }
        return w[m];
    }
    void fft(c64 a[], int n, int ty) {
        register const int* rev = fft_get_rev(n);
        register c64 t0, t1;
        for (register int i = 0; i < n; i ++) t0 = a[i], a[i] = a[rev[i]], a[rev[i]] = t0;
        for (register int m = 1; m < n; m <<= 1) {
            register const c64* wm = fft_get_omega(m);
            for (register int k = 0; k < n; k += m << 1) {
                for (register int i = k; i < k + m; i ++) {
                    t0 = a[i];
                    t1 = a[i + m] * wm[i - k];
                    a[i] = t0 + t1;
                    a[i + m] = t0 - t1;
                }
            }
        }
        if (ty == 1) return;
        for (register int i = 1; i << 1 < n; i ++) t0 = a[i], a[i] = a[n - i], a[n - i] = t0;
        register const f64 t = 1.0 / n;
        for (register int i = 0; i < n; i ++) a[i].re *= t, a[i].im *= t;
    }
    void mtt(const int a[], int na, const int b[], int nb, int c[], int &nc) {
        static c64 aa[MAX_FFT], bb[MAX_FFT], cc[MAX_FFT], dd[MAX_FFT];
        nc = na + nb - 1;
        int n;
        for (n = 1; n < nc; n <<= 1);
        for (register int i = 0; i < na; i ++) aa[i].re = a[i] & 0x7fff, aa[i].im = a[i] >> 15;
        for (register int i = 0; i < nb; i ++) bb[i].re = b[i] & 0x7fff, bb[i].im = b[i] >> 15;
        fft(aa, n, 1), fft(bb, n, 1);
        for (register int i = 0; i < n; i ++) {
            register int j = i ? n - i : 0;
            cc[i] = bb[i] * (c64) {(aa[i].re + aa[j].re) * 0.5, (aa[i].im - aa[j].im) * 0.5};
            dd[i] = bb[i] * (c64) {(aa[i].im + aa[j].im) * 0.5, (-aa[i].re + aa[j].re) * 0.5};
        }
        fft(cc, n, -1), fft(dd, n, -1);
        for (register int i = 0; i < nc; i ++) {
            c[i] = (
                ((i64) (cc[i].re + 0.5) % P) + 
                ((i64) (cc[i].im + dd[i].re + 0.5) % P << 15) + 
                ((i64) (dd[i].im + 0.5) % P << 30)
            ) % P;
        }
        for (register int i = 0; i < n; i ++) aa[i].re = 0, aa[i].im = 0;
        for (register int i = 0; i < n; i ++) bb[i].re = 0, bb[i].im = 0;
    }
    void inv(const int a[], int na, int b[], int nb) {
        static int c[MAX_FFT], n;
        // for (register int i = 0; i < nb; i ++) b[i] = 0;
        b[0] = power_mod(a[0], P - 2);
        for (int m = 1; m < nb; m <<= 1) {
            mtt(a, m << 1, b, m, c, n);
            for (register int i = m; i < n; i ++) c[i] = c[i] ? P - c[i] : c[i];
            mtt(c + m, m, b, m, b + m, n);
        }
        // for (register int i = 0; i < nb << 1; i ++) c[i] = 0;
    }
    void der(int a[], int na) {
        for (register int i = 0; i + 1 < na; i ++) a[i] = (i + 1ll) * a[i + 1] % P;
        a[na - 1] = 0;
    }
}

int main() {
    static int f[MAX_FFT], fi[MAX_FFT], ans[MAX_FFT];
    N = read_int();
    P = read_int();
    int n;
    for (n = 1; n <= N; n <<= 1);
    for (register int i = f[0] = 1; i <= N; i ++) f[i] = read_int();
    Poly::inv(f, n, fi, n);
    Poly::der(f, n);
    Poly::mtt(f, N, fi, N + 1, f, n);
    for (int i = N; i >= 1; i --) f[i] = f[i - 1]; 
    n = 0;
    for (register int i = 1; i <= N; i ++) {
        if (f[i]) {
            ans[++ n] = i;
            for (register int j = i + i, t = f[i]; j <= N; j += i) {
                f[j] -= t, f[j] += f[j] < 0 ? P : 0;
            }
        }
    }
    printf("%d\n", n);
    for (register int i = 1; i <= n; i ++) printf("%d%c", ans[i], i < n ? ' ' : '\n');
    return 0;
}
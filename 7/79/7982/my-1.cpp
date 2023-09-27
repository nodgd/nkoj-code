#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef double f64;

const int MAX_K = 1 << 18 | 5;
const f64 PI = 3.1415926535897932384626433832795;
const int P = 1000000007;

int fac[MAX_K], ifac[MAX_K];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}
struct c64 {
    f64 re, im;
    c64() : re(0), im(0) {}
    c64(f64 re_, f64 im_) : re(re_), im(im_) {}
    inline c64 operator + (const c64 &b) const {
        return c64(re + b.re, im + b.im);
    }
    inline c64 operator - (const c64 &b) const {
        return c64(re - b.re, im - b.im);
    }
    inline c64 operator * (const c64 &b) const {
        return c64(re * b.re - im * b.im, re * b.im + im * b.re);
    }
};
const c64* fft_get_w(int m) {
    static c64 w_[MAX_K], *wh = w_, *w[MAX_K];
    if (!w[m]) {
        wh[0].re = 1;
        if (m > 1) {
            c64 wm(cos(PI / m), sin(PI / m));
            const c64* ww = fft_get_w(m >> 1);
            for (int i = 0; i < m; i += 2) {
                wh[i + 1] = (wh[i] = ww[i >> 1]) * wm;
            }
        }
        w[m] = wh, wh += m;
    }
    return w[m];
}
void fft(c64 a[], int n, int ty) {
    for (int i = 0, j = 0; i < n; i ++) {
        if (i < j) swap(a[i], a[j]);
        for (int k = n >> 1; (j ^= k) < k; k >>= 1);
    }
    for (int m = 1; m < n; m <<= 1) {
        const c64* w = fft_get_w(m);
        for (int k = 0; k < n; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                c64 t0 = a[i], t1 = a[i + m] * w[i - k];
                a[i] = t0 + t1, a[i + m] = t0 - t1;
            }
        }
    }
    if (ty == 1) return;
    for (int i = 1; i < n - i; i ++) swap(a[i], a[n - i]);
    f64 t = 1.0 / n;
    for (int i = 0; i < n; i ++) a[i].re *= t, a[i].im *= t;
}
void mtt(int c_[], int nc, const int a_[], int na, const int b_[], int nb) {
    static c64 a[MAX_K], b[MAX_K], c[MAX_K], d[MAX_K];
    int n;
    na ++, nb ++, nc ++;
    for (n = 1; n < na + nb - 1; n <<= 1);
    for (int i = 0; i < na; i ++) a[i].re = a_[i] & 0x7fff, a[i].im = a_[i] >> 15;
    for (int i = na; i < n; i ++) a[i].re = 0, a[i].im = 0;
    for (int i = 0; i < nb; i ++) b[i].re = b_[i] & 0x7fff, b[i].im = b_[i] >> 15;
    for (int i = nb; i < n; i ++) b[i].re = 0, b[i].im = 0;
    fft(a, n, 1), fft(b, n, 1);
    for (int i = 0; i < n; i ++) {
        int j = i ? n - i : 0;
        c[i] = c64((a[i].re + a[j].re) * 0.5, (a[i].im - a[j].im) * 0.5) * b[i];
        d[i] = c64((a[i].im + a[j].im) * 0.5, (-a[i].re + a[j].re) * 0.5) * b[i];
    }
    fft(c, n, -1), fft(d, n, -1);
    for (int i = 0; i < nc; i ++) {
        c_[i] = (
            ((i64)(c[i].re + 0.5) % P << 0) +
            ((i64)(c[i].im + d[i].re + 0.5) % P << 15) +
            ((i64)(d[i].im + 0.5) % P << 30)
        ) % P;
    }
}
void solve(int a[], int n, int k) {
    static int m, mk, b[MAX_K], c[MAX_K], rfac[MAX_K], irfac[MAX_K];
    if (n == 1) {
        a[0] = 1;
    } else if (n & 1) {
        solve(a, n - 1, k);
        for (int i = min(n, k); i >= 1; i --) {
            a[i] = (a[i] + a[i - 1] * (n - 1ll)) % P;
        }
    } else {
        solve(a, n >> 1, k);
        mk = min(m = n >> 1, k);
        for (int i = rfac[0] = 1; i <= mk; i ++) rfac[i] = rfac[i - 1] * (m - i + 1ll) % P;
        irfac[mk] = power_mod(rfac[mk], P - 2);
        for (int i = mk; i >= 1; i --) irfac[i - 1] = irfac[i] * (m - i + 1ll) % P;
        for (int i = 0; i <= mk; i ++) b[i] = 1ll * a[i] * irfac[i] % P;
        for (int i = c[0] = 1; i <= mk; i ++) c[i] = 1ll * c[i - 1] * m % P;
        for (int i = 0; i <= mk; i ++) c[i] = 1ll * c[i] * ifac[i] % P;
        mtt(b, mk, b, mk, c, mk);
        for (int i = 0; i <= mk; i ++) b[i] = 1ll * b[i] * rfac[i] % P;
        mtt(a, min(n, k), a, mk, b, mk);
    }
}

int main() {
    static int N, K, ans, a[MAX_K];
    scanf("%d%d", &N, &K);
    fac[0] = 1;
    for (int i = 1; i <= K; i ++) fac[i] = 1ll * fac[i - 1] * i % P;
    ifac[K] = power_mod(fac[K], P - 2);
    for (int i = K; i >= 1; i --) ifac[i - 1] = 1ll * ifac[i] * i % P;
    solve(a, N, K);
    for (int i = 0; i <= N && i <= K; i ++) ans += a[i], ans -= ans >= P ? P : 0;
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
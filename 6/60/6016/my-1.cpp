#include <bits/stdc++.h>

using namespace std;

typedef double f64;

const int MAX_N = 300000 + 5;
const int MAX_FFT = 1 << 20 | 5;
const f64 PI = 3.1415926535897932384626433832795;

char is_prime[MAX_N];
int pn, prime[MAX_N / 5];

void init_prime(int n) {
    for (int i = 2; i <= n; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= n; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
        }
        for (int j = 1, k; j <= pn && (k = i * prime[j]) <= n; j ++) {
            is_prime[k] = 0;
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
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
    static c64 w_[MAX_FFT], *wh = w_, *w[MAX_FFT];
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

int main() {
    static int T, N, qn[15], n;
    static c64 a[MAX_FFT];
    scanf("%d", &T);
    for (int i = 1; i <= T; i ++) {
        scanf("%d", &qn[i]);
        N = max(N, qn[i]);
    }
    init_prime(N);
    for (int i = 1; i <= pn; i ++) a[prime[i]].re = 1;
    for (n = 1; n < N * 4; n <<= 1);
    fft(a, n, 1);
    for (int i = 0; i < n; i ++) a[i] = a[i] * a[i], a[i] = a[i] * a[i];
    fft(a, n, -1);
    for (int i = 1; i <= T; i ++) {
        long long ans = a[qn[i]].re + 0.5;
        printf("%lld\n", ans);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
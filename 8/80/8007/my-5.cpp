#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef double f64;

const int MAX_N = 500000 + 5;
const int MAX_K = 1 << 10 | 5;
const int P = 1000000007;
const f64 PI = 3.1415926535897932384626433832795;

char N_[MAX_N];
int N, K, ans;
int inv[MAX_K];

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

inline void poly_copy(int b[], int a[]) {
    for (register int i = 0; i < K; i ++) {
        b[i] = a[i];
    }
}
inline void poly_sub(int c[], const int a[], const int b[]) {
    for (register int i = 0; i < K; i ++) {
        c[i] = a[i] - b[i], c[i] += c[i] < 0 ? P : 0;
    }
}
inline void poly_extend(int a[], int n) {
    static int nt[MAX_K];
    for (register int i = nt[0] = 1; i < K; i ++) {
        nt[i] = 1ll * nt[i - 1] * n % P * inv[i] % P;
    }
    mtt(a, K, a, K, nt, K);
    // for (register int i = K - 1; i >= 0; i --) {
    //     for (register int j = i - 1; j >= 0; j --) {
    //         a[i] = (a[i] + 1ll * a[j] * nt[i - j]) % P;
    //     }
    // }
}

int main() {
    static int a[MAX_K], b[MAX_K], c[MAX_K], d[MAX_K];
    scanf("%s%d", N_ + 1, &K);
    N = strlen(N_ + 1);
    int pre_c = 0, pre_n = 0, all_n = 0;
    for (int n = N - 1; n >= 0; n --) {
        pre_c += N_[N - n] == '1' && n >= K;
        pre_n = pre_n << 1 | (N_[N - n] - '0' && n >= K);
        pre_n -= pre_n >= P ? P : 0;
        all_n = all_n << 1 | N_[N - n] - '0';
        all_n -= all_n >= P ? P : 0;
    }

    inv[1] = 1;
    for (int i = 2; i <= K; i ++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
    }
    a[0] = 1;
    for (int n = 0, n2 = 1; n < N && n < K; n ++, n2 <<= 1, n2 -= n2 >= P ? P : 0) {
        if (N_[N - n] == '1') poly_extend(c, n2), poly_sub(c, a, c);
        poly_copy(b, a), poly_extend(b, n2), poly_sub(a, a, b);
    }
    poly_extend(c, pre_n);
    for (int i = 0, t = pre_c & 1 ? P - 1 : 1; i < K; t = 1ll * t * ++ i % P) {
        c[i] = 1ll * c[i] * t % P;
    }

    for (int i = 0, nt = all_n; i < K; i ++, nt = 1ll * nt * all_n % P) {
        b[0] = 1, b[i + 1] = 0;
        for (int j = i + 1; j >= 1; j --) {
            b[j] += b[j - 1], b[j] -= b[j] >= P ? P : 0;
        }
        d[i + 1] = !i ? 1 : 1ll * (P - P / (i + 1)) * d[P % (i + 1)] % P;
        a[i] = 0;
        for (int j = 0; j < i; j ++) {
            a[i] = (a[i] + 1ll * a[j] * b[j]) % P;
        }
        a[i] = 1ll * (nt - a[i] + P) * d[i + 1] % P;
    }

    for (int i = 0, ai, t; i < K; i ++) {
        scanf("%d", &ai);
        t = a[i] - c[i], t += t < 0 ? P : 0;
        t += t & 1 ? P : 0, t >>= 1;
        ans = (ans + 1ll * ai * t) % P;
    }
    printf("%d\n", ans);
    return 0;
}
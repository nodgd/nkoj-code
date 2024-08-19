#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef double f64;
const int MAX_K = 65536 + 5;
const int MAX_FFT = 1 << 18 | 5;
const f64 PI = acos(-1);

int N, K, L, X, Y, P, W;

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}
void get_k_omega() {
    vector<int> p;
    int t = P - 1;
    if (t % 2 == 0) {
        p.push_back(2);
        t /= t & -t;
    }
    for (int i = 3; i * i <= t; i += 2) {
        if (t % i == 0) {
            p.push_back(i);
            for (; t % i == 0; t /= i);
        }
    }
    if (t > 1) {
        p.push_back(t);
    }

    for (int g = 2; ; g ++) {
        int ok = 1;
        for (int q: p) {
            if (power_mod(g, (P - 1) / q) == 1) {
                ok = 0;
                break;
            }
        }
        if (ok) {
            W = power_mod(g, (P - 1) / K);
            break;
        }
    }
}

struct Matrix {
    int x[3][3];
    void reset(int t) {
        for (int i = 0; i < N; i ++) {
            for (int j = 0; j < N; j ++) {
                x[i][j] = 0;
            }
            x[i][i] = t;
        }
    }
    void operator += (const Matrix &b) {
        for (int i = 0; i < N; i ++) {
            for (int j = 0; j < N; j ++) {
                x[i][j] += b.x[i][j];
                x[i][j] -= x[i][j] >= P ? P : 0;
            }
        }
    }
    void operator *= (const int b) {
        for (int i = 0; i < N; i ++) {
            for (int j = 0; j < N; j ++) {
                x[i][j] = 1ll * x[i][j] * b % P;
            }
        }
    }
    void operator *= (const Matrix &b) {
        static i64 t[3][3];
        for (int i = 0; i < N; i ++) {
            for (int k = 0; k < N; k ++) {
                for (int j = 0; j < N; j ++) {
                    t[i][j] += 1ll * x[i][k] * b.x[k][j];
                }
            }
        }
        for (int i = 0; i < N; i ++) {
            for (int j = 0; j < N; j ++) {
                x[i][j] = t[i][j] % P;
                t[i][j] = 0;
            }
        }
    }
    void power(int b) {
        static Matrix c;
        c.reset(1);
        for (; b; b >>= 1) {
            if (b & 1) c *= *this;
            *this *= *this;
        }
        *this = c;
    }
};

void get_f(int f[]) {
    static Matrix A, B, I;
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < N; j ++) {
            scanf("%d", &A.x[i][j]);
        }
    }
    I.reset(1);
    for (int k = 0; k < K; k ++) {
        B = A, B += I, A *= W;
        B.power(L);
        f[k] = B.x[X][Y];
    }
}
void get_pw(int pw[], int ipw[]) {
    int iW = power_mod(W, P - 2);
    int t = 1, it = 1;
    pw[0] = ipw[0] = 1;
    pw[1] = ipw[1] = 1;
    for (int i = 2; i < K * 2; i ++) {
        t = 1ll * t * W % P;
        pw[i] = 1ll * pw[i - 1] * t % P;
        it = 1ll * it * iW % P;
        ipw[i] = 1ll * ipw[i - 1] * it % P;
    }
}

struct c64 {
    f64 re, im;
    c64() : re(0), im(0) {}
    c64(f64 re_, f64 im_) : re(re_), im(im_) {}
    c64 operator + (const c64 &b) const {
        return c64(re + b.re, im + b.im);
    }
    c64 operator - (const c64 &b) const {
        return c64(re - b.re, im - b.im);
    }
    c64 operator * (const c64 &b) const {
        return c64(re * b.re - im * b.im, re * b.im + im * b.re);
    }
};
void fft(c64 a[], int n, int ty) {
    for (int i = 0, j = 0; i < n; i ++) {
        if (i < j) swap(a[i], a[j]);
        for (int k = n >> 1; (j ^= k) < k; k >>= 1);
    }
    static c64 w[MAX_FFT];
    w[0] = c64(1, 0);
    for (int m = 1; m < n; m <<= 1) {
        c64 w_(cos(PI / m), ty * sin(PI / m));
        for (int i = m - 2; i >= 0; i -= 2) {
            w[i] = w[i >> 1];
            w[i + 1] = w[i] * w_;
        }
        for (int k = 0; k < n; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                c64 t0 = a[i], t1 = a[i + m] * w[i - k];
                a[i] = t0 + t1, a[i + m] = t0 - t1;
            }
        }
    }
    if (ty == 1) return;
    f64 t = 1.0 / n;
    for (int i = 0; i < n; i ++) a[i].re *= t, a[i].im *= t;
}

void mtt(int a[], int na, const int b[], int nb) {
    static c64 aa[MAX_FFT], bb[MAX_FFT], cc[MAX_FFT], dd[MAX_FFT];
    int n = 1;
    for (; n < na + nb - 1; n <<= 1);
    for (int i = 0; i < na; i ++) aa[i].re = a[i] & 0x7fff, aa[i].im = a[i] >> 15;
    for (int i = na; i < n; i ++) aa[i].re = 0, aa[i].im = 0;
    for (int i = 0; i < nb; i ++) bb[i].re = b[i] & 0x7fff, bb[i].im = b[i] >> 15;
    for (int i = nb; i < n; i ++) bb[i].re = 0, bb[i].im = 0;
    fft(aa, n, 1), fft(bb, n, 1);
    for (int i = 0; i < n; i ++) {
        int j = i ? n - i : 0;
        c64 a0, a1;
        a0.re = 0.5 * (aa[i].re + aa[j].re);
        a0.im = 0.5 * (aa[i].im - aa[j].im);
        a1.re = 0.5 * (aa[i].im + aa[j].im);
        a1.im = 0.5 * (-aa[i].re + aa[j].re);
        cc[i] = a0 * bb[i], dd[i] = a1 * bb[i];
    }
    fft(cc, n, -1), fft(dd, n, -1);
    #define modP(x) ((long long)(x + 0.5) % P)
    for (int i = 0; i < n; i ++) {
        a[i] = (modP(cc[i].re) + (modP(cc[i].im + dd[i].re) << 15) + (modP(dd[i].im) << 30)) % P;
    }
}

int main() {
    scanf("%d%d%d%d%d%d", &N, &K, &L, &X, &Y, &P);
    X --, Y --;
    get_k_omega();

    static int f[MAX_FFT], g[MAX_FFT];
    get_f(f);
    static int pw[MAX_FFT], ipw[MAX_FFT];
    get_pw(pw, ipw);

    for (int i = 0; i < K; i ++) f[i] = 1ll * f[i] * pw[i] % P;
    reverse(f, f + K);
    mtt(f, K, ipw, K * 2 - 1);
    int iK = power_mod(K, P - 2);
    for (int i = 0; i < K; i ++) {
        g[i] = 1ll * f[K - 1 + i] * pw[i] % P * iK % P;
        printf("%d\n", g[i]);
    }
    return 0;
}
#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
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
    if (t % 2 == 0) p.push_back(2), t /= t & -t;
    for (int i = 3; i * i <= t; i += 2) {
        if (t % i) continue;
        p.push_back(i);
        for (; t % i == 0; t /= i);
    }
    if (t > 1) p.push_back(t);

    for (int g = 2, ok; ok |= 1; g ++) {
        for (int i = 0; i < (int)p.size() && ok; i ++) {
            ok &= power_mod(g, (P - 1) / p[i]) != 1;
        }
        if (!ok) continue;
        W = power_mod(g, (P - 1) / K);
        break;
    }
}

struct Matrix_2 {
    int x[2][2];
    void reset(int t) {
        x[0][0] = t, x[0][1] = 0;
        x[1][0] = 0, x[1][1] = t;
    }
    void operator += (const Matrix_2 &b) {
        #define add(i, j) x[i][j] += b.x[i][j], x[i][j] -= x[i][j] >= P ? P : 0;
        add(0, 0); add(0, 1);
        add(1, 0); add(1, 1);
        #undef add
    }
    void operator *= (const int b) {
        #define mul_i(i, j) x[i][j] = 1ll * x[i][j] * b % P;
        mul_i(0, 0); mul_i(0, 1);
        mul_i(1, 0); mul_i(1, 1);
        #undef mul_i
    }
    void operator *= (const Matrix_2 &b) {
        static int t[3][3];
        #define mul_m(i, j) t[i][j] = (\
            1ll * x[i][0] * b.x[0][j] + \
            1ll * x[i][1] * b.x[1][j]) % P
        mul_m(0, 0); mul_m(0, 1);
        mul_m(1, 0); mul_m(1, 1);
        x[0][0] = t[0][0], x[0][1] = t[0][1];
        x[1][0] = t[1][0], x[1][1] = t[1][1];
        #undef mul_m
    }
    void power(int b) {
        static Matrix_2 c;
        c.reset(1);
        for (; b; b >>= 1) {
            if (b & 1) c *= *this;
            *this *= *this;
        }
        *this = c;
    }
};
struct Matrix_3 {
    int x[3][3];
    void reset(int t) {
        x[0][0] = t, x[0][1] = 0, x[0][2] = 0;
        x[1][0] = 0, x[1][1] = t, x[1][2] = 0;
        x[2][0] = 0, x[2][1] = 0, x[2][2] = t;
    }
    void operator += (const Matrix_3 &b) {
        #define add(i, j) x[i][j] += b.x[i][j], x[i][j] -= x[i][j] >= P ? P : 0;
        add(0, 0); add(0, 1); add(0, 2);
        add(1, 0); add(1, 1); add(1, 2);
        add(2, 0); add(2, 1); add(2, 2);
        #undef add
    }
    void operator *= (const int b) {
        #define mul_i(i, j) x[i][j] = 1ll * x[i][j] * b % P;
        mul_i(0, 0); mul_i(0, 1); mul_i(0, 2);
        mul_i(1, 0); mul_i(1, 1); mul_i(1, 2);
        mul_i(2, 0); mul_i(2, 1); mul_i(2, 2);
        #undef mul_i
    }
    void operator *= (const Matrix_3 &b) {
        static int t[3][3];
        #define mul_m(i, j) t[i][j] = (\
            1ll * x[i][0] * b.x[0][j] + \
            1ll * x[i][1] * b.x[1][j] + \
            1ll * x[i][2] * b.x[2][j]) % P
        mul_m(0, 0); mul_m(0, 1); mul_m(0, 2);
        mul_m(1, 0); mul_m(1, 1); mul_m(1, 2);
        mul_m(2, 0); mul_m(2, 1); mul_m(2, 2);
        x[0][0] = t[0][0], x[0][1] = t[0][1], x[0][2] = t[0][2];
        x[1][0] = t[1][0], x[1][1] = t[1][1], x[1][2] = t[1][2];
        x[2][0] = t[2][0], x[2][1] = t[2][1], x[2][2] = t[2][2];
        #undef mul_m
    }
    void power(int b) {
        static Matrix_3 c;
        c.reset(1);
        for (; b; b >>= 1) {
            if (b & 1) c *= *this;
            *this *= *this;
        }
        *this = c;
    }
};

void get_f(int f[]) {
    if (N == 1) {
        static int A;
        scanf("%d", &A);
        for (int k = 0; k < K; k ++) {
            f[k] = power_mod(A + 1, L);
            A = 1ll * A * W % P;
        }
    } else if (N == 2) {
        static Matrix_2 A, B, I;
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
    } else {
        static Matrix_3 A, B, I;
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
const c64* fft_get_omega(int m) {
    static c64 w_[MAX_FFT], *wh = w_, *w[MAX_FFT];
    if (!w[m]) {
        wh[0] = c64(1, 0);
        if (m > 1) {
            c64 wm(cos(PI / m), sin(PI / m));
            const c64* ww = fft_get_omega(m >> 1);
            for (int i = m - 2; i >= 0; i -= 2) {
                wh[i] = ww[i >> 1];
                wh[i + 1] = wh[i] * wm;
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
        const c64* w = fft_get_omega(m);
        for (int k = 0; k < n; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                c64 t0 = a[i], t1 = a[i + m] * w[i - k];
                a[i] = t0 + t1, a[i + m] = t0 - t1;
            }
        }
    }
    if (ty == 1) return;
    reverse(a + 1, a + n);
    f64 t = 1.0 / n;
    for (int i = 0; i < n; i ++) a[i].re *= t, a[i].im *= t;
}

void mtt(int a[], int na, const int b[], int nb) {
    static c64 aa[MAX_FFT], bb[MAX_FFT], cc[MAX_FFT], dd[MAX_FFT];
    int n = 1;
    // for (; n < na + nb - 1; n <<= 1);
    for (; n < nb; n <<= 1);
    for (int i = 0; i < na; i ++) aa[i].re = a[i] & 0x7fff, aa[i].im = a[i] >> 15;
    for (int i = na; i < n; i ++) aa[i].re = 0, aa[i].im = 0;
    for (int i = 0; i < nb; i ++) bb[i].re = b[i] & 0x7fff, bb[i].im = b[i] >> 15;
    for (int i = nb; i < n; i ++) bb[i].re = 0, bb[i].im = 0;
    fft(aa, n, 1), fft(bb, n, 1);
    for (int i = 0; i < n; i ++) {
        int j = i ? n - i : 0;
        c64 a0(0.5 * (aa[i].re + aa[j].re), 0.5 * (aa[i].im - aa[j].im));
        c64 a1(0.5 * (aa[i].im + aa[j].im), 0.5 * (-aa[i].re + aa[j].re));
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
    fprintf(stderr, "clock=%d\n", clock());

    for (int i = 0; i < K; i ++) f[i] = 1ll * f[i] * pw[i] % P;
    reverse(f, f + K);
    mtt(f, K, ipw, K * 2 - 1);
    int iK = power_mod(K, P - 2);
    for (int i = 0; i < K; i ++) {
        g[i] = 1ll * f[K - 1 + i] * pw[i] % P * iK % P;
        write_int(g[i]), write_char('\n');
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
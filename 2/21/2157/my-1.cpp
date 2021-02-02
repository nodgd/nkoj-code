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

typedef double f64;

const int MAX_N = 1 << 19 | 5;
const f64 PI = 3.1415926535897932384626433832795;

inline int power_mod(int a, int b, int p) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % p : c;
        a = 1ll * a * a % p;
    }
    return c;
}

namespace Poly {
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
    void fft(c64 a[], int n, int ty) {
        for (int i = 0, j = 0; i < n; i ++) {
            if (i < j) swap(a[i], a[j]);
            for (int k = n >> 1; (j ^= k) < k; k >>= 1);
        }
        static c64 w[MAX_N];
        w[0].re = 1;
        for (int m = 1; m < n; m <<= 1) {
            c64 wm = c64(cos(PI / m), ty * sin(PI / m));
            for (int i = m - 2; i >= 0; i -= 2) {
                w[i] = w[i >> 1], w[i + 1] = w[i] * wm;
            }
            for (int k = 0; k < n; k += m << 1) {
                for (int i = k; i < k + m; i ++) {
                    c64 t0 = a[i], t1 = a[i + m] * w[i - k];
                    a[i] = t0 + t1;
                    a[i + m] = t0 - t1;
                }
            }
        }
        if (ty == 1) return;
        f64 t = 1.0 / n;
        for (int i = 0; i < n; i ++) {
            a[i].re *= t, a[i].im *= t;
        }
    }
    void mtt(int c[], int nc, const int a[], int na, const int b[], int nb, int P) {
        static c64 aa[MAX_N], bb[MAX_N], cc[MAX_N];
        int n;
        for (n = 1; n < nc; n <<= 1);
        for (int i = 0; i < na; i ++) aa[i].re = a[i] & 32767, aa[i].im = a[i] >> 15;
        for (int i = na; i < n; i ++) aa[i].re = 0, aa[i].im = 0;
        for (int i = 0; i < nb; i ++) bb[i].re = b[i] & 32767, bb[i].im = b[i] >> 15;
        for (int i = nb; i < n; i ++) bb[i].re = 0, bb[i].im = 0;
        fft(aa, n, 1);
        fft(bb, n, 1);
        for (int i = 0; i < n; i ++) {
            int j = i ? n - i : 0;
            c64 a0 = c64(0.5 * (aa[i].re + aa[j].re), 0.5 * (aa[i].im - aa[j].im));
            c64 a1 = c64(0.5 * (aa[i].im + aa[j].im), 0.5 * (-aa[i].re + aa[j].re));
            cc[i] = a0 * bb[i];
            bb[i] = a1 * bb[i];
        }
        fft(cc, n, -1);
        fft(bb, n, -1);
        #define modP(x) ((long long)(x + 0.5) % P)
        for (int i = 0; i < nc; i ++) {
            c[i] = (modP(cc[i].re) + modP(cc[i].im + bb[i].re) * (1 << 15) + modP(bb[i].im) * (1 << 30)) % P;
        }
    }
}

void transform_z(int b[], int nb, const int a[], int na, int z, int P) {
    static int aa[MAX_N], bb[MAX_N];
    if (z == 0) {
        for (int i = 0; i <= na; i ++) b[0] += a[i], b[0] -= b[0] >= P ? P : 0;
        for (int i = 1; i < nb; i ++) b[i] = a[0];
        return;
    }
    for (int i = 0, x = 1, y = z; i <= na; i ++) {
        aa[i] = 1ll * a[i] * x % P;
        x = 1ll * x * y % P;
        y = 1ll * y * z % P;
    }
    bb[na] = 1;
    int inv_z = power_mod(z, P - 2, P);
    for (int i = 1, x = 1, y = inv_z; i < nb; i ++) {
        bb[na + i] = x;
        x = 1ll * x * y % P;
        y = 1ll * y * inv_z % P;
    }
    for (int i = 0, x = 1, y = inv_z; i <= na; i ++) {
        bb[na - i] = x;
        x = 1ll * x * y % P;
        y = 1ll * y * inv_z % P;
    }
    Poly::mtt(aa, na + nb, aa, na + 1, bb, na + nb, P);
    for (int i = 0, x = 1, y = 1; i < nb; i ++) {
        b[i] = 1ll * aa[na + i] * x % P;
        x = 1ll * x * y % P;
        y = 1ll * y * z % P;
    }
}

int main() {
    static int a[MAX_N], b[MAX_N];
    int N = read_int();
    int P = read_int();
    int M = read_int();
    int z = read_int();
    for (int i = 0; i <= N; i ++) {
        a[i] = read_int();
    }
    transform_z(b, M, a, N, z, P);
    for (int i = 0; i < M; i ++) {
        printf("%d%c", b[i], i + 1 < M ? ' ' : '\n');
    }
    return 0;
}
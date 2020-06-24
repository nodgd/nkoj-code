#include <bits/stdc++.h>

using namespace std;

typedef double f64;

struct c64 {
    f64 re, im;
    inline c64 operator + (const c64 &b) const { return (c64){re + b.re, im + b.im}; }
    inline c64 operator - (const c64 &b) const { return (c64){re - b.re, im - b.im}; }
    inline c64 operator * (const c64 &b) const { return (c64){re * b.re - im * b.im, re * b.im + im * b.re}; }
};

const int MAX_FFT = 1 << 19 | 5;
const f64 PI = 3.1415926535897932384626433832795;

void fft(c64 a[], int n, int ty) {
    for (int i = 0, j = 0; i < n; i ++) {
        i < j ? swap(a[i], a[j]), 0 : 0;
        for (int k = n >> 1; (j ^= k) < k; k >>= 1);
    }
    static c64 w[MAX_FFT];
    w[0].re = 1;
    for (int m = 1; m < n; m <<= 1) {
        c64 wn = (c64) {cos(PI / m), ty * sin(PI / m)};
        for (int i = m - 2; i >= 0; i -= 2) {
            w[i + 1] = (w[i] = w[i >> 1]) * wn;
        }
        for (int k = 0; k < n; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                c64 t0 = a[i];
                c64 t1 = a[i + m] * w[i - k];
                a[i] = t0 + t1;
                a[i + m] = t0 - t1;
            }
        }
    }
    if (ty == -1) {
        f64 t = 1.0 / n;
        for (int i = 0; i < n; i ++) {
            a[i].re *= t, a[i].im *= t;
        }
    }
}
void mtt(int c[], const int a[], const int b[], int na, int nb, int P) {
    static c64 A[MAX_FFT], B[MAX_FFT], C[MAX_FFT], D[MAX_FFT];
    int n;
    for (n = 1; n < na + nb - 1; n <<= 1);
    for (int i = 0; i < na; i ++) A[i].re = a[i] & 0x7fff, A[i].im = a[i] >> 15;
    for (int i = na; i < n; i ++) A[i].re = 0, A[i].im = 0;
    for (int i = 0; i < nb; i ++) B[i].re = b[i] & 0x7fff, B[i].im = b[i] >> 15;
    for (int i = nb; i < n; i ++) B[i].re = 0, B[i].im = 0;
    fft(A, n, 1);
    fft(B, n, 1);
    for (int i = 0; i < n; i ++) {
        int j = i ? n - i : 0;
        c64 A0 = (c64) {0.5 * (A[i].re + A[j].re), 0.5 * (A[i].im - A[j].im)};
        c64 A1 = (c64) {0.5 * (A[i].im + A[j].im), 0.5 * (-A[i].re + A[j].re)};
        C[i] = A0 * B[i];
        D[i] = A1 * B[i];
    }
    fft(C, n, -1);
    fft(D, n, -1);
    #define modP(x) ((long long)(x + 0.5) % P)
    for (int i = 0; i < n; i ++) {
        c[i] = (modP(C[i].re) + (modP(C[i].im + D[i].re) << 15) + (modP(D[i].im) << 30)) % P;
    }
}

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

int main() {
    const int P = 1000000008;
    static int a[MAX_FFT], b[MAX_FFT];
    int N = read_int();
    int M = read_int();
    for (int i = 0; i < N; i ++) a[i] = read_int();
    for (int i = 0; i < M; i ++) b[i] = read_int();
    mtt(a, a, b, N, M, P);
    for (int i = 0; i < N + M - 1; i ++) printf("%d%c", a[i], i < N + M - 2 ? ' ' : '\n');
    return 0;
}
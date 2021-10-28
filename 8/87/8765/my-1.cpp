#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef double f64;
const int MAX_M = 12 + 5;
const int MAX_N = 531441 + 5;
const f64 sqrt3 = 1.7320508075688772935274463415059;

struct c64 {
    f64 re, im;
    c64(f64 re_ = 0, f64 im_ = 0) 
        : re(re_), im(im_) {
    }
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

void fwt3(c64 a[], int n, int ty) {
    const c64 w1 = c64(-0.5, ty * 0.5 * sqrt3);
    const c64 w2 = c64(-0.5, -ty * 0.5 * sqrt3);
    for (int m = 1; m < n; m *= 3) {
        for (int k = 0; k < n; k += m * 3) {
            for (int i = k; i < k + m; i ++) {
                register c64 t0 = a[i], t1 = a[i + m], t2 = a[i + m + m];
                a[i] = t0 + t1 + t2;
                a[i + m] = t0 + t1 * w1 + t2 * w2;
                a[i + m + m] = t0 + t1 * w2 + t2 * w1;
            }
        }
    }
    if (ty == 1) return;
    f64 t = 1.0 / n;
    for (int i = 0; i < n; i ++) {
        a[i].re *= t, a[i].im *= t;
    }
}

int N, M, M3;
char b[MAX_M];
int f[MAX_N];
c64 a[MAX_N];
i64 ans;

int main() {
    scanf("%d%d", &N, &M);
    M3 = pow(3, M);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", b);
        int x = 0;
        for (int j = 0; j < M; j ++) {
            x = x * 3 + (b[j] - '1');
        }
        f[x] ++;
    }
    for (int i = 0; i < M3; i ++) {
        a[i].re = f[i];
    }
    fwt3(a, M3, 1);
    for (int i = 0; i < M3; i ++) {
        a[i] = a[i] * a[i] * a[i];
    }
    fwt3(a, M3, -1);
    ans = a[0].re + 0.5;
    ans = (ans - N) / 6;
    printf("%lld\n", ans);
    return 0;
}
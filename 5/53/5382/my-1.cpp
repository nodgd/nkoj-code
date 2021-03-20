#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1 << 18 | 5;
const int P = 998244353, G = 3;

int fac[MAX_N], ifac[MAX_N];
int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}
void init_fac(int n) {
    fac[0] = 1;
    for (int i = 1; i <= n; i ++) fac[i] = 1ll * fac[i - 1] * i % P;
    ifac[n] = power_mod(fac[n], P - 2);
    for (int i = n; i >= 1; i --) ifac[i - 1] = 1ll * ifac[i] * i % P;
}
const int* ntt_get_w(int m) {
    static int w_[MAX_N], *w[MAX_N], *wh = w_;
    if (!w[m]) {
        wh[0] = 1;
        if (m > 1) {
            const int* ww = ntt_get_w(m >> 1);
            int wm = power_mod(G, (P - 1 >> 1) / m);
            for (int i = 0; i < m; i += 2) {
                wh[i] = ww[i >> 1];
                wh[i + 1] = 1ll * wh[i] * wm % P;
            }
        }
        w[m] = wh, wh += m;
    }
    return w[m];
}
void ntt(int a[], int n, int ty) {
    for (int i = 0, j = 0; i < n; i ++) {
        if (i < j) swap(a[i], a[j]);
        for (int k = n >> 1; (j ^= k) < k; k >>= 1);
    }
    for (int m = 1; m < n; m <<= 1) {
        const int* w = ntt_get_w(m);
        for (int k = 0; k < n; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                int t0 = a[i], t1 = 1ll * a[i + m] * w[i - k] % P;
                a[i] = t0 + t1, a[i] -= a[i] >= P ? P : 0;
                a[i + m] = t0 - t1, a[i + m] += a[i + m] < 0 ? P : 0;
            }
        }
    }
    if (ty == 1) return;
    for (int i = 1; i < n - i; i ++) swap(a[i], a[n - i]);
    int t = power_mod(n, P - 2);
    for (int i = 0; i < n; i ++) a[i] = 1ll * a[i] * t % P;
}
void rise_poly(int a[], int n) {
    if (n == 0) {
        a[0] = 1;
    } else if (n & 1) {
        rise_poly(a, n - 1);
        for (int i = n; i >= 1; i --) a[i] = ((n - 1ll) * a[i] + a[i - 1]) % P;
        a[0] = (n - 1ll) * a[0] % P;
    } else {
        int m = n >> 1, nn;
        static int b[MAX_N], c[MAX_N];
        rise_poly(a, m);
        for (nn = 1; nn <= n; nn <<= 1);
        for (int i = b[0] = 1; i <= m; i ++) b[i] = 1ll * b[i - 1] * m % P;
        for (int i = 0; i <= m; i ++) b[i] = 1ll * b[i] * ifac[i] % P;
        for (int i = 0; i <= m; i ++) c[m - i] = 1ll * fac[i] * a[i] % P;
        ntt(b, nn, 1), ntt(c, nn, 1);
        for (int i = 0; i < nn; i ++) b[i] = 1ll * b[i] * c[i] % P;
        ntt(b, nn, -1);
        for (int i = 0; i <= m; i ++) c[i] = 1ll * b[m - i] * ifac[i] % P;
        for (int i = m + 1; i < nn; i ++) c[i] = 0;
        for (int i = m + 1; i < nn; i ++) a[i] = 0;
        ntt(a, nn, 1), ntt(c, nn, 1);
        for (int i = 0; i < nn; i ++) a[i] = 1ll * a[i] * c[i] % P;
        ntt(a, nn, -1);
        for (int i = 0; i < nn; i ++) b[i] = 0;
        for (int i = 0; i < nn; i ++) c[i] = 0;
    }
}

int main() {
    static int N, A, B, st[MAX_N];
    scanf("%d%d%d", &N, &A, &B);
    if (A < 1 || B < 1 || A + B - 1 > N) {
        printf("0\n");
    } else {
        init_fac(N);
        int ans = 1ll * fac[A + B - 2] * ifac[A - 1] % P * ifac[B - 1] % P;
        if (A + B - 1 < N) {
            rise_poly(st, N - 1);
            ans = 1ll * ans * st[A + B - 2] % P;
        }
        printf("%d\n", ans);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
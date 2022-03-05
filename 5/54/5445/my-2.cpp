#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1 << 19 | 5;
const int P = 998244353, G = 3;

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}
const int* ntt_get_w(int m) {
    static int w_[MAX_N], *wh = w_, *w[MAX_N];
    if (!w[m]) {
        wh[0] = 1;
        if (m > 1) {
            const int* ww = ntt_get_w(m >> 1);
            int wm = power_mod(G, (P - 1 >> 1) / m);
            for (int i = 0; i < m; i += 2) wh[i + 1] = 1ll * (wh[i] = ww[i >> 1]) * wm % P;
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
void poly_inv(int b[], int nb, const int a[], int na) {
    static int c[MAX_N];
    b[0] = power_mod(a[0], P - 2);
    for (int m = 1; m < nb; m <<= 1) {
        for (int i = 0; i < m << 1 && i < na; i ++) c[i] = a[i];
        ntt(c, m << 2, 1), ntt(b, m << 2, 1);
        for (int i = 0; i < m << 2; i ++) b[i] = (2 - 1ll * b[i] * c[i] % P + P) * b[i] % P;
        ntt(b, m << 2, -1);
        for (int i = m << 1; i < m << 2; i ++) b[i] = 0;
        for (int i = 0; i < m << 2; i ++) c[i] = 0;
    }
}
void poly_newton(int f[], int nf) {
    static int a[MAX_N], b[MAX_N], c[MAX_N], d[MAX_N];
    long long frac23 = (2 + P + P) / 3;
    f[0] = 1;
    for (int m = 1; m < nf; m <<= 1) {
        for (int i = 0; i < m; i ++) a[i] = f[i];
        ntt(a, m << 2, 1);
        for (int i = 0; i < m << 2; i ++) b[i] = 1ll * a[i] * a[i] % P;
        for (int i = 0; i < m << 2; i ++) a[i] = 1ll * a[i] * b[i] % P;
        ntt(b, m << 2, -1), ntt(a, m << 2, -1);
        for (int i = 0; i < m; i ++) b[i << 1] += f[i], b[i << 1] -= b[i << 1] >= P ? P : 0;
        for (int i = m * 2 - 1; i >= 1; i --) b[i] = b[i - 1];
        b[0] = P - 2;
        poly_inv(c, m << 1, b, m << 1);
        for (int i = 0; i < m; i ++) a[i * 3] -= f[i], a[i * 3] += a[i * 3] < 0 ? P : 0;
        for (int i = m * 3 - 1; i >= 1; i --) a[i] = a[i - 1];
        a[0] = P - 3;
        for (int i = m << 1; i < m << 2; i ++) a[i] = 0;
        ntt(a, m << 2, 1), ntt(c, m << 2, 1);
        for (int i = 0; i < m << 2; i ++) a[i] = 1ll * a[i] * c[i] % P;
        ntt(a, m << 2, -1);
        for (int i = 0; i < m << 1; i ++) f[i] = frac23 * a[i] % P;
        for (int i = 0; i < m << 2; i ++) a[i] = 0;
        for (int i = 0; i < m << 1; i ++) b[i] = 0;
        for (int i = 0; i < m << 2; i ++) c[i] = 0;
    }
}

void poly_burnside(int g[], int f[], int n) {
    static int a[MAX_N], b[MAX_N], c[MAX_N], d[MAX_N];

    // g = F(x)^4       b = F(x)^2
    for (int i = 0; i < n; i ++) a[i] = f[i];
    ntt(a, n << 2, 1);
    for (int i = 0; i < n << 2; i ++) b[i] = 1ll * a[i] * a[i] % P;
    for (int i = 0; i < n << 2; i ++) g[i] = 1ll * b[i] * b[i] % P;
    ntt(b, n << 2, -1), ntt(g, n << 2, -1);
    for (int i = 0; i < n; i ++) d[i] = b[i];
    for (int i = n; i < n << 2; i ++) b[i] = 0, g[i] = 0;
    for (int i = 0; i < n << 1; i ++) a[i] = a[i << 1];
    for (int i = n << 1; i < n << 2; i ++) a[i] = 0;

    // g = (  F(x)^4 + 6F(x)^2F(x^2) + 3F(x^2)^2 + 8F(x)F(x^3) + 6F(x^4)  ) / 12 * x
    ntt(g, n << 1, 1), ntt(b, n << 1, 1);
    for (int i = 0; i < n << 1; i ++) c[i] = 0;
    for (int i = 0; i * 3 < n; i ++) c[i * 3] = f[i];
    ntt(c, n << 1, 1);
    for (int i = 0; i < n << 1; i ++) g[i] = (g[i] + 8ll * a[i] * c[i]) % P;
    for (int i = 0; i < n << 1; i ++) c[i] = 0;
    for (int i = 0; i * 4 < n; i ++) c[i * 4] = f[i];
    ntt(c, n << 1, 1);
    for (int i = 0; i < n << 1; i ++) g[i] = (g[i] + 6ll * c[i]) % P;
    for (int i = 0; i < n << 1; i ++) c[i] = 0;
    for (int i = 0; i * 2 < n; i ++) c[i * 2] = f[i];
    ntt(c, n << 1, 1);
    for (int i = 0; i < n << 1; i ++) g[i] = (g[i] + 6ll * b[i] * c[i] + 3ll * c[i] * c[i]) % P;
    int inv12 = power_mod(12, P - 2);
    for (int i = 0; i < n << 1; i ++) g[i] = 1ll * inv12 * g[i] % P;
    ntt(g, n << 1, -1);
    for (int i = n - 1; i > 0; i --) g[i] = g[i - 1];
    
    // g = g - (  (F(x)-1)^2 - dot(F,F)(x^2)  ) / 2 + (  dot(F,F)(x^2)  + F(x^2)) / 2
    for (int i = 0; i < n; i ++) g[i] = (g[i] - d[i] + P + 2ll * f[i]) % P;
    for (int i = 0; i * 2 < n; i ++) g[i * 2] = (g[i * 2] + f[i]) % P;
    for (int i = 0; i < n; i ++) g[i] += g[i] & 1 ? P : 0, g[i] >>= 1;
}

int main() {
    static int T, N, qn[MAX_N];
    static int n, f[MAX_N], g[MAX_N];
    scanf("%d", &T);
    for (int i = 1; i <= T; i ++) scanf("%d", &qn[i]), N = max(N, qn[i]);
    for (n = 1; n <= N; n <<= 1);
    poly_newton(f, n);
    poly_burnside(g, f, n);
    for (int i = 1; i <= T; i ++) printf("%d %d\n", g[qn[i]], f[qn[i]]);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
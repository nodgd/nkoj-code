#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int P = 998244353;
const int g = 3;
const int MAX_N = 1 << 20 | 5;

inline int upto2(int n) {
    int m = 1;
    for (; m < n; m <<= 1);
    return m;
}

inline int power_mod(int a, int b) {
    int c = 1;
    while (b) {
        if (b & 1) {
            c = 1ll * c * a % P;
        }
        a = 1ll * a * a % P;
        b >>= 1;
    }
    return c;
}

void ntt(int a[], int n, int ty) {
    static int re[MAX_N << 1], *rev[30], *revp = re;
    static int wv[MAX_N << 1], *wp[30], *wvp = wv;
    int nl = 0;
    for (int i = n; i; i >>= 1, nl ++);
    if (!rev[nl]) {
        int *r = revp;
        revp += n;
        for (int i = 0, j = 0; i < n; i ++) {
            r[i] = j;
            for (int m = n >> 1; (j ^= m) < m; m >>= 1);
        }
        rev[nl] = r;
    }
    for (int i = 0, *r = rev[nl]; i < n; i ++, r ++) {
        if (i < *r) {
            swap(a[i], a[*r]);
        }
    }
    for (int m = 1, ml = 0; m < n; m <<= 1, ml ++) {
        if (!wp[ml]) {
            int *w = wvp;
            wvp += m;
            int wn = power_mod(g, P - 1 + ty * (P - 1 >> 1) / m);
            w[0] = 1;
            for (int i = 1; i < m; i ++) {
                w[i] = 1ll * w[i - 1] * wn % P;
            }
            wp[ml] = w;
        }
        for (int k = 0; k < n; k += m << 1) {
            for (int i = k, *w = wp[ml]; i < k + m; i ++, w ++) {
                register int t0 = a[i];
                register int t1 = 1ll * a[i + m] * *w % P;
                a[i] = t0 + t1 - (t0 + t1 >= P ? P : 0);
                a[i + m] = t0 - t1 + (t0 - t1 < 0 ? P : 0);
            }
        }
    }
    if (ty == -1) {
        for (int i = 1, j = n - 1; i < j; i ++, j --) {
            swap(a[i], a[j]);
        }
        int t = power_mod(n, P - 2);
        for (int i = 0; i < n; i ++) {
            a[i] = 1ll * a[i] * t % P;
        }
    }
}

void poly_inv(const int a[], int na, int b[], int nb) {
    static int a1[MAX_N];
    int nb0 = upto2(nb);
    for (int i = 0; i < nb0 << 1; i ++) b[i] = 0;
    b[0] = power_mod(a[0], P - 2);
    for (int m = 2; m <= nb0; m <<= 1) {
        int n = m << 1;
        for (int i = 0; i < m && i < na; i ++) a1[i] = a[i];
        for (int i = min(na, m); i < n; i ++) a1[i] = 0;
        ntt(a1, n, 1);
        ntt(b, n, 1);
        for (int i = 0; i < n; i ++) b[i] = (2 - 1ll * a1[i] * b[i] % P + P) * b[i] % P;
        ntt(b, n, -1);
        for (int i = m; i < n; i ++) b[i] = 0;
    }
}

void poly_sqrt(const int a[], int na, int b[], int nb) {
    static int a1[MAX_N], b1[MAX_N];
    int nb0 = upto2(nb);
    for (int i = 0; i < nb0; i ++) b[i] = 0;
    for (int i = 0; i < nb0; i ++) b1[i] = 0;
    b[0] = 1;
    for (int m = 2; m <= nb0; m <<= 1) {
        int n = m << 1;
        poly_inv(b, m >> 1, b1, m);
        for (int i = 0; i < m && i < na; i ++) a1[i] = a[i];
        for (int i = min(m, na); i < n; i ++) a1[i] = 0;
        ntt(b1, n, 1);
        ntt(a1, n, 1);
        for (int i = 0; i < n; i ++) b1[i] = 1ll * a1[i] * b1[i] % P;
        ntt(b1, n, -1);
        for (int i = 0; i < m; i ++) {
            register int t = b[i] + b1[i];
            t -= t >= P ? P : 0;
            b[i] = t & 1 ? t + P >> 1 : t >> 1;
        }
    }
    for (int i = nb0; i < nb0 << 1; i ++) b[i] = 0;
}

void poly_log(const int a[], int na, int b[], int nb) {
    static int inv_n, inv[MAX_N];
    static int a1[MAX_N];
    int nb0 = upto2(nb);
    int n = nb0 << 1;
    poly_inv(a, na, b, nb0);
    for (int i = nb0; i < n; i ++) b[i] = 0;
    for (int i = 1; i < nb0; i ++) a1[i - 1] = 1ll * a[i] * i % P;
    for (int i = nb0; i < n; i ++) a1[i] = 0;
    ntt(a1, n, 1);
    ntt(b, n, 1);
    for (int i = 0; i < n; i ++) b[i] = 1ll * b[i] * a1[i] % P;
    ntt(b, nb0 << 1, -1);
    if (inv_n < nb0) {
        inv[1] = 1;
        for (int i = max(2, inv_n); i < nb0; i ++) inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
        inv_n = nb0;
    }
    for (int i = nb0 - 1; i > 0; i --) b[i] = 1ll * b[i - 1] * inv[i] % P;
    b[0] = 0;
}

void poly_exp(const int a[], int na, int b[], int nb) {
    static int b1[MAX_N];
    int nb0 = upto2(nb);
    b[0] = 1;
    for (int m = 2; m <= nb0; m <<= 1) {
        int n = m << 1;
        poly_log(b, m, b1, m);
        for (int i = 0; i < m; i ++) b1[i] = a[i] - b1[i] + (a[i] - b1[i] < 0 ? P : 0);
        for (int i = m; i < n; i ++) b1[i] = 0;
        for (int i = m; i < n; i ++) b[i] = 0;
        ntt(b1, n, 1);
        ntt(b, n, 1);
        for (int i = 0; i < n; i ++) b[i] = (1ll + b1[i]) * b[i] % P;
        ntt(b, n, -1);
        for (int i = m; i < n; i ++) b[i] = 0;
    }
}

int main() {
    int N, K, n;
    scanf("%d%d", &N, &K);
    n = upto2(N);
    static int a[MAX_N] = {1, -2, -3}, b[MAX_N];
    poly_sqrt(a, n, b, N - K + 2);
    for (int i = 1; i < n; i ++) b[i - 1] = 1ll * (P + (i <= 1) - b[i]) * (P + 1 >> 1) % P;
    poly_log(b, n, a, N - K + 2);
    for (int i = 0; i < n; i ++) a[i] = 1ll * a[i] * (K - 1) % P;
    poly_exp(a, n, b, N - K + 2);
    printf("%d\n", b[N - K + 1]);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}

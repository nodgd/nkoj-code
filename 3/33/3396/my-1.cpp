#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 1 << 18 | 5;
const int P = 998244353, g = 3;

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}
const int* ntt_get_omega(int m) {
    static int* w[MAX_N], w_[MAX_N], *wh = w_;
    if (!w[m]) {
        int wm = power_mod(g, (P - 1) / (m << 1));
        wh[0] = 1;
        for (int i = 1; i < m; i ++) wh[i] = 1ll * wh[i - 1] * wm % P;
        w[m] = wh, wh += m;
    }
    return w[m];
}
void ntt(int a[], int n, int ty) {
    for (register int i = 0, j = 0; i < n; i ++) {
        if (i < j) swap(a[i], a[j]);
        for (register int k = n >> 1; (j ^= k) < k; k >>= 1);
    }
    for (int m = 1; m < n; m <<= 1) {
        const int* w = ntt_get_omega(m);
        for (register int k = 0; k < n; k += m << 1) {
            for (register int i = k; i < k + m; i ++) {
                register int t0 = a[i], t1 = 1ll * a[i + m] * w[i - k] % P;
                a[i] = t0 + t1, a[i] -= a[i] >= P ? P : 0;
                a[i + m] = t0 - t1, a[i + m] += a[i + m] < 0 ? P : 0;
            }
        }
    }
    if (ty == 1) return;
    for (register int i = 1; i < n - i; i ++) swap(a[i], a[n - i]);
    register int t = power_mod(n, P - 2);
    for (register int i = 0; i < n; i ++) a[i] = 1ll * a[i] * t % P;
}
void poly_inv(int b[], int nb, const int a[], int na) {
    static int c[MAX_N];
    b[0] = power_mod(a[0], P - 2);
    for (int m = 1; m < nb; m <<= 1) {
        for (register int i = m; i < m << 2; i ++) b[i] = 0;
        for (register int i = 0; i < m << 1; i ++) c[i] = a[i];
        ntt(b, m << 2, 1), ntt(c, m << 2, 1);
        for (register int i = 0; i < m << 2; i ++) b[i] = (P + 2 - 1ll * b[i] * c[i] % P) * b[i] % P;
        ntt(b, m << 2, -1);
        for (register int i = m << 1; i < m << 2; i ++) b[i] = 0;
    }
    for (register int i = nb; i & i - 1; i ++) b[i] = 0;
    for (register int i = 0; i < nb << 1 || (i & i - 1); i ++) c[i] = 0;
}
void poly_ln(int b[], int nb, const int a[], int na) {
    static int c[MAX_N], d[MAX_N], n, inv[MAX_N], ninv = 2;
    inv[1] = 1;
    for (register int i = ninv; i < nb; i ++) inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
    ninv = max(ninv, nb);
    for (register int i = 0; i < nb && i + 1 < na; i ++) c[i] = (i + 1ll) * a[i + 1] % P;
    poly_inv(d, nb, a, na);
    for (n = 1; n < nb + nb; n <<= 1);
    ntt(c, n, 1), ntt(d, n, 1);
    for (register int i = 0; i < n; i ++) c[i] = 1ll * c[i] * d[i] % P;
    ntt(c, n, -1);
    b[0] = 0;
    for (register int i = 1; i < nb; i ++) b[i] = 1ll * c[i - 1] * inv[i] % P;
    for (register int i = 0; i < n; i ++) c[i] = 0, d[i] = 0;
}
void poly_exp(int b[], int nb, const int a[], int na) {
    static int c[MAX_N], d[MAX_N], n;
    b[0] = 1;
    for (int m = 1; m < nb; m <<= 1) {
        poly_ln(c, m << 1, b, m);
        for (register int i = 0; i < m << 1; i ++) c[i] = !i + (i < na ? a[i] : 0) - c[i], c[i] += c[i] < 0 ? P : 0;
        for (register int i = 0; i < m; i ++) d[i] = b[i];
        for (register int i = m; i < m << 1; i ++) d[i] = 0;
        ntt(c, m << 1, 1), ntt(d, m << 1, 1);
        for (register int i = 0; i < m << 1; i ++) c[i] = 1ll * c[i] * d[i] % P;
        ntt(c, m << 1, -1);
        for (register int i = m; i < m << 1; i ++) b[i] = c[i];
    }
    for (register int i = 0; i < nb || (i & i - 1); i ++) c[i] = 0, d[i] = 0;
    for (register int i = nb; i & i - 1; i ++) b[i] = 0;
}
void poly_power(int b[], int nb, const int a[], int na, i64 K) {
    static int aa[MAX_N], bb[MAX_N], n0, na1, nb1;
    for (n0 = 0; n0 < na && !a[n0]; n0 ++);
    if (n0 == na || n0 && (K >= nb || n0 * K >= nb)) {
        for (register int i = 0; i < nb; i ++) b[i] = 0;
        return;
    }
    na1 = na - n0, nb1 = nb - n0 * K;
    register int tmp = power_mod(a[n0], P - 1);
    for (register int i = n0; i < na; i ++) aa[i - n0] = 1ll * a[i] * tmp % P;
    poly_ln(bb, nb1, aa, na1);
    tmp = K % P;
    for (register int i = 0; i < nb1; i ++) bb[i] = 1ll * bb[i] * tmp % P;
    for (register int i = 0; i < nb1; i ++) aa[i] = 0;
    poly_exp(aa, nb1, bb, nb1);
    tmp = power_mod(a[n0], K % (P - 1));
    for (register int i = 0; i < n0 * K; i ++) b[i] = 0;
    for (register int i = 0; i < nb1; i ++) b[i + n0 * K] = 1ll * aa[i] * tmp % P;
    for (register int i = 0; i < nb1; i ++) aa[i] = 0, bb[i] = 0;
}

int main() {
    static int N, M, a[MAX_N], b[MAX_N];
    static i64 K;
    scanf("%d", &N);
    for (int i = 0; i <= N; i ++) scanf("%d", &a[i]);
    scanf("%lld%d", &K, &M);
    poly_power(b, M, a, N + 1, K);
    for (int i = 0; i < M; i ++) printf("%d%c", b[i], i + 1 < M ? ' ' : '\n');
    return 0;
}
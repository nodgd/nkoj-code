#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 30000 + 5;
const int MAX_NTT = 1 << 17 | 5;
const int P = 998244353, g = 3;

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}
void ntt(int a[], int n, int ty) {
    for (int i = 0, j = 0; i < n; i ++) {
        if (i < j) swap(a[i], a[j]);
        for (int k = n >> 1; (j ^= k) < k; k >>= 1);
    }
    static int w[MAX_NTT];
    w[0] = 1;
    for (int m = 1; m < n; m <<= 1) {
        int wn = power_mod(g, P - 1 + ty * (P - 1) / (m << 1));
        for (register int i = m - 2; i >= 0; i -= 2) {
            w[i + 1] = 1ll * (w[i] = w[i >> 1]) * wn % P;
        }
        for (register int k = 0; k < n; k += m << 1) {
            for (register int i = k; i < k + m; i ++) {
                register int t0 = a[i], t1 = 1ll * a[i + m] * w[i - k] % P;
                a[i] = t0 + t1, a[i] -= a[i] >= P ? P : 0;
                a[i + m] = t0 - t1, a[i + m] += a[i + m] < 0 ? P : 0;
            }
        }
    }
    if (ty == 1) return;
    register int t = power_mod(n, P - 2);
    for (register int i = 0; i < n; i ++) {
        a[i] = 1ll * a[i] * t % P;
    }
}
void poly_mul(int c[], int &nc, const int a[], int na, const int b[], int nb) {
    static int n, aa[MAX_NTT], bb[MAX_NTT];
    for (nc = na + nb - 1, n = 1; n < nc; n <<= 1);
    for (register int i = 0; i < na; i ++) aa[i] = a[i];
    for (register int i = 0; i < nb; i ++) bb[i] = b[i];
    ntt(aa, n, 1), ntt(bb, n, 1);
    for (register int i = 0; i < n; i ++) aa[i] = 1ll * aa[i] * bb[i] % P;
    ntt(aa, n, -1);
    for (register int i = 0; i < nc; i ++) c[i] = aa[i];
    for (register int i = 0; i < n; i ++) aa[i] = 0, bb[i] = 0;
}
void poly_inv(int b[], int nb, const int a[], int na) {
    static int c[MAX_NTT];
    b[0] = power_mod(a[0], P - 2);
    for (int m = 1; m < nb; m <<= 1) {
        for (register int i = 0; i < m << 1; i ++) c[i] = a[i];
        for (register int i = m << 1; i < m << 2; i ++) c[i] = 0;
        ntt(b, m << 2, 1), ntt(c, m << 2, 1);
        for (register int i = 0; i < m << 2; i ++) b[i] = 1ll * b[i] * (P + 2 - 1ll * b[i] * c[i] % P) % P;
        ntt(b, m << 2, -1);
        for (register int i = m << 1; i < m << 2; i ++) b[i] = 0;
    }
    for (int i = nb; i & i - 1; i ++) b[i] = 0;
}
void poly_mod(int d[], int &nd, const int a[], int na, const int b[], int nb) {
    static int n, nc, last_nb = -1;
    static int br[MAX_NTT], bb[MAX_NTT], cc[MAX_NTT];
    if (na < nb) {
        for (register int i = 0; i < na; i ++) d[i] = a[i];
        nd = na;
        return;
    }
    if (nb != last_nb) {
        for (register int i = 0; i < nb; i ++) cc[i] = b[nb - 1 - i];
        poly_inv(br, nb, cc, nb);
        for (register int i = 0; i < nb; i ++) cc[i] = 0;
        last_nb = nb;
    }
    nc = na - nb + 1;
    for (n = 1; n < nc + nc - 1; n <<= 1);
    for (register int i = 0; i < nc; i ++) cc[i] = a[na - 1 - i];
    for (register int i = 0; i < nc; i ++) bb[i] = br[i];
    ntt(cc, n, 1), ntt(bb, n, 1);
    for (register int i = 0; i < n; i ++) cc[i] = 1ll * cc[i] * bb[i] % P;
    ntt(cc, n, -1);
    for (register int i = nc; i < n; i ++) cc[i] = 0;
    for (register int i = 0; i < nc - 1 - i; i ++) swap(cc[i], cc[nc - 1 - i]);
    for (n = 1; n < na; n <<= 1);
    for (register int i = 0; i < nb; i ++) bb[i] = b[i];
    for (register int i = nb; i < n; i ++) bb[i] = 0;
    ntt(bb, n, 1), ntt(cc, n, 1);
    for (register int i = 0; i < n; i ++) cc[i] = 1ll * cc[i] * bb[i] % P;
    ntt(cc, n, -1);
    for (register int i = 0; i < nb - 1; i ++) d[i] = a[i] - cc[i], d[i] += d[i] < 0 ? P : 0;
    for (register int i = 0; i < n; i ++) bb[i] = cc[i] = 0;
    nd = nb - 1;
}

int main() {
    static int K, n, a0[MAX_N];
    static long long N;
    static int a[MAX_NTT], b[MAX_NTT], c[MAX_NTT], na, nb, nc;
    scanf("%d%lld", &K, &N), N --;
    for (n = 1; n < K << 1; n <<= 1);
    for (register int i = 0; i < K; i ++) scanf("%d", &a0[i]);
    for (register int i = 0; i < K; i ++) scanf("%d", &b[K - 1 - i]);
    a[1] = c[0] = 1, b[K] = P - 1, na = 2, nc = 1, nb = K + 1;
    for (; N; N >>= 1) {
        if (N & 1) {
            poly_mul(c, nc, a, na, c, nc);
            poly_mod(c, nc, c, nc, b, nb);
        }
        if (N > 1) {
            poly_mul(a, na, a, na, a, na);
            poly_mod(a, na, a, na, b, nb);
        }
    }
    for (register int i = 0; i < K; i ++) N = (N + 1ll * c[i] * a0[i]) % P;
    printf("%lld\n", N);
    return 0;
}
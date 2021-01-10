#include <bits/stdc++.h>

using namespace std;

const int MAX_T = 1000 + 5;
const int MAX_N = 30000 + 5;
const int MAX_M = 15 + 5;
const int MAX_NTT = 1 << 16 | 5;
const int P = 998244353, G = 3;

int T, qn[MAX_T], qm[MAX_T];
int inv[MAX_N], fac[MAX_N], ifac[MAX_N], co[MAX_M][MAX_M];
int N, M, f[MAX_N], sg[MAX_N], g[MAX_M][MAX_N];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}
const int* ntt_get_w(int m) {
    static int w_[MAX_NTT];
    static int* wh = w_;
    static int* w[MAX_NTT];
    if (!w[m]) {
        wh[0] = 1;
        if (m >= 2) {
            register int wm = power_mod(G, (P - 1 >> 1) / m);
            const int* ww = ntt_get_w(m >> 1);
            for (register int i = m - 2; i >= 0; i -= 2) {
                wh[i] = ww[i >> 1];
                wh[i + 1] = 1ll * wh[i] * wm % P;
            }
        }
        w[m] = wh;
        wh += m;
    }
    return w[m];
}
void ntt_core(int a[], int n) {
    for (register int i = 0, j = 0, t; i < n; i ++) {
        if (i < j) t = a[i], a[i] = a[j], a[j] = t;
        for (register int k = n >> 1; (j ^= k) < k; k >>= 1);
    }
    for (int m = 1; m < n; m <<= 1) {
        const int* w = ntt_get_w(m);
        for (register int k = 0; k < n; k += m << 1) {
            for (register int i = k; i < k + m; i ++) {
                register int t0 = a[i];
                register int t1 = 1ll * a[i + m] * w[i - k] % P;
                a[i] = t0 + t1 - (t0 + t1 >= P ? P : 0);
                a[i + m] = t0 - t1 + (t0 - t1 < 0 ? P : 0);
            }
        }
    }
}
void ntt(int a[], int n, int ty) {
    ntt_core(a, n);
    if (ty == -1) {
        for (register int i = 1, t; i < n >> 1; i ++) {
            t = a[i], a[i] = a[n - i], a[n - i] = t;
        }
        register int t = power_mod(n, P - 2);
        for (register int i = 0; i < n; i ++) {
            a[i] = 1ll * a[i] * t % P;
        }
    }
}
void poly_inv(int a[], int na, const int b[], int nb) {
    static int c[MAX_NTT];
    a[0] = power_mod(b[0], P - 2);
    for (int n = 1; n < na; n <<= 1) {
        for (int i = n; i < n << 2; i ++) a[i] = 0;
        for (int i = 0; i < n << 1; i ++) c[i] = b[i];
        for (int i = n << 1; i < n << 2; i ++) c[i] = 0;
        ntt(a, n << 2, 1);
        ntt(c, n << 2, 1);
        for (int i = 0; i < n << 2; i ++) a[i] = (P + 2 - 1ll * a[i] * c[i] % P) * a[i] % P;
        ntt(a, n << 2, -1);
    }
}

const int* solve_get_fb(int n1) {
    static int b_[MAX_NTT << 2];
    static int* bh = b_, n;
    static int* b[MAX_NTT];
    if (!b[n1]) {
        for (n = 1; n < n1; n <<= 1);
        for (register int i = 0; i < n1; i ++) bh[i] = f[i];
        for (register int i = n1; i < n; i ++) bh[i] = 0;
        ntt(bh, n, 1);
        b[n1] = bh, bh += n;
    }
    return b[n1];
}
void solve(int m, int l, int r) {
    static int a[MAX_NTT];
    if (r - l + 1 <= 30) {
        for (int i = l; i <= r; i ++) {
            register int t = 0;
            for (register int j = l; j < i; j ++) {
                t = (t + 1ll * sg[j] * f[i - j]) % P;
            }
            g[m][i] = (g[m][i] + 1ll * t * inv[i]) % P;
            sg[i] = 0;
            for (register int k = 0; k <= m; k ++) {
                sg[i] = (sg[i] + 1ll * g[k][i] * co[m][k]) % P;
            }
        }
        return;
    }
    int mid = l + r >> 1;
    solve(m, l, mid);
    int n0 = mid - l + 1, n1 = r - l + 1, n;
    for (n = 1; n < n1; n <<= 1);
    for (register int i = 0; i < n0; i ++) a[i] = sg[l + i];
    for (register int i = n0; i < n; i ++) a[i] = 0;
    ntt(a, n, 1);
    const int* b = solve_get_fb(n1);
    for (register int i = 0; i < n; i ++) a[i] = 1ll * a[i] * b[i] % P;
    ntt(a, n, -1);
    for (register int i = n0; i < n1; i ++) g[m][l + i] = (g[m][l + i] + 1ll * a[i] * inv[l + i]) % P;
    solve(m, mid + 1, r);
}
void solve() {
    static int a[MAX_NTT], b[MAX_NTT], n;
    inv[1] = fac[0] = fac[1] = ifac[0] = ifac[1] = 1;
    for (int i = 2; i <= N; i ++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
        fac[i] = 1ll * fac[i - 1] * i % P;
        ifac[i] = 1ll * ifac[i - 1] * inv[i] % P;
    }
    co[0][0] = 1;
    for (int i = 1; i <= M; i ++) {
        co[i][0] = 1;
        for (int j = 1; j <= i; j ++) {
            co[i][j] = co[i - 1][j - 1] + co[i - 1][j];
            co[i][j] -= co[i][j] >= P ? P : 0;
        }
    }
    g[0][0] = 1;
    for (int i = 1, tmp = 1; i <= N; i ++) {
        g[0][i] = 1ll * g[0][i - 1] * tmp % P;
        tmp <<= 1, tmp -= tmp >= P ? P : 0;
    }
    for (int i = 0; i <= N; i ++) a[i] = 1ll * g[0][i] * ifac[i] % P;
    poly_inv(b, N + 1, a, N + 1);
    a[0] = 0;
    for (int i = 1; i <= N; i ++) a[i] = 1ll * g[0][i] * ifac[i - 1] % P;

    for (n = 1; n <= N + N; n <<= 1);
    for (int i = N + 1; i < n; i ++) b[i] = 0;
    ntt(a, n, 1);
    ntt(b, n, 1);
    for (int i = 0; i < n; i ++) a[i] = 1ll * a[i] * b[i] % P;
    ntt(a, n, -1);
    for (int i = N + 1; i < n; i ++) a[i] = 0;

    for (int i = 1; i <= N; i ++) f[i] = 1ll * a[i] * fac[i - 1] % P;
    for (int i = 0; i <= N; i ++) g[0][i] = 1ll * g[0][i] * ifac[i] % P;
    for (int i = 1; i <= N; i ++) f[i] = 1ll * f[i] * ifac[i - 1] % P;
    for (int m = 1; m <= M; m ++) solve(m, 0, N), fprintf(stderr, "m=%d, clock=%d\n", m, clock());
    for (int m = 0; m <= M; m ++)
    for (int i = 0, *gm = g[m]; i <= N; i ++) gm[i] = 1ll * gm[i] * fac[i] % P;
}
int main() {
    scanf("%d", &T);
    for (int i = 1; i <= T; i ++) {
        scanf("%d%d", &qn[i], &qm[i]);
        N = max(N, qn[i]);
        M = max(M, qm[i]);
    }
    solve();
    for (int i = 1; i <= T; i ++) {
        printf("%d\n", g[qm[i]][qn[i]]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
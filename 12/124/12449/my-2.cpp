#include <bits/stdc++.h>

using namespace std;

const int MAX_T = 1000 + 5;
const int MAX_N = 200000 + 5;
const int MAX_NTT = 1 << 19 | 5;
const int P = 998244353, g = 3;

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}
const int* ntt_get_w(int m) {
    static int w_[MAX_NTT], *w[MAX_NTT], *wh = w_;
    if (!w[m]) {
        wh[0] = 1;
        if (m > 1) {
            const int *ww = ntt_get_w(m >> 1);
            int wn = power_mod(g, (P - 1) / (m << 1));
            for (int i = m - 2; i >= 0; i -= 2) {
                wh[i] = ww[i >> 1];
                wh[i + 1] = 1ll * wh[i] * wn % P;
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
    int t = power_mod(n, P - 2);
    for (int i = 0; i < n; i ++) a[i] = 1ll * a[i] * t % P;
    for (int i = 1; i < n - i; i ++) swap(a[i], a[n - i]);
}
void poly_inv(int b[], const int a[], int n) {
    static int c[MAX_NTT], m;
    b[0] = power_mod(a[0], P - 2);
    for (m = 1; m < n; m <<= 1) {
        for (int i = 0; i < m << 1; i ++) c[i] = a[i];
        ntt(b, m << 2, 1), ntt(c, m << 2, 1);
        for (int i = 0; i < m << 2; i ++) b[i] = (P + 2 - 1ll * c[i] * b[i] % P) * b[i] % P;
        ntt(b, m << 2, -1);
        for (int i = m << 1; i < m << 2; i ++) b[i] = 0;
        for (int i = 0; i < m << 2; i ++) c[i] = 0;
    }
}
void poly_der(int b[], const int a[], int n) {
    for (int i = 1; i < n; i ++) b[i - 1] = 1ll * a[i] * i % P;
    b[n - 1] = 0;
}
void poly_int(int b[], const int a[], int n) {
    static int inv[MAX_NTT], m;
    if (!m) inv[1] = 1, m = 2;
    for (int &i = m; i < n; i ++) inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
    for (int i = 1; i < n; i ++) b[i] = 1ll * a[i - 1] * inv[i] % P;
    b[0] = 0;
}
void poly_log(int b[], const int a[], int n) {
    static int c[MAX_NTT];
    poly_der(b, a, n), poly_inv(c, a, n);
    ntt(b, n << 1, 1), ntt(c, n << 1, 1);
    for (int i = 0; i < n << 1; i ++) c[i] = 1ll * b[i] * c[i] % P, b[i] = 0;
    ntt(c, n << 1, -1);
    poly_int(b, c, n);
    for (int i = 0; i < n << 1; i ++) c[i] = 0;
}
void poly_exp(int b[], const int a[], int n) {
    static int c[MAX_NTT], m;
    b[0] = 1;
    for (m = 1; m < n; m <<= 1) {
        poly_log(c, b, m << 1);
        for (int i = 0; i < m << 1; i ++) c[i] = a[i] - c[i], c[i] += c[i] < 0 ? P : 0;
        c[0] += 1, c[0] -= c[0] >= P ? P : 0;
        ntt(c, m << 2, 1), ntt(b, m << 2, 1);
        for (int i = 0; i < m << 2; i ++) b[i] = 1ll * c[i] * b[i] % P;
        ntt(b, m << 2, -1);
        for (int i = m << 1; i < m << 2; i ++) b[i] = 0;
        for (int i = 0; i < m << 2; i ++) c[i] = 0;
    }
}
void poly_pow(int c[], const int a[], int n, int b) {
    static int d[MAX_NTT], o, p, m;
    for (p = 0; o < n && !a[o]; o ++);
    if (o == n || 1ll * o * b >= n) return;
    p = power_mod(a[o], P - 2);
    for (int i = o; i < n; i ++) c[i - o] = 1ll * a[i] * p % P;
    p = power_mod(a[o], b);
    for (m = 1; m < n - o; m <<= 1);
    poly_log(d, c, m);
    for (int i = 0; i < m; i ++) d[i] = 1ll * d[i] * b % P;
    for (int i = 0; i < m; i ++) c[i] = 0;
    poly_exp(c, d, m);
    for (int i = 0; i < m; i ++) d[i] = 0;
    o *= b;
    for (int i = n - 1; i >= o; i --) c[i] = 1ll * c[i - o] * p % P;
    for (int i = o - 1; i >= 0; i --) c[i] = 0;
}
int poly_cominv(const int a[], int n) {
    static int b[MAX_NTT], c[MAX_NTT], m;
    for (m = 1; m < n; m <<= 1);
    for (int i = 0; i < m; i ++) b[i] = a[i + 1];
    poly_inv(c, b, m);
    for (int i = 0; i < m; i ++) b[i] = 0;
    poly_pow(b, c, m, n);
    int res = 1ll * b[n - 1] * power_mod(n, P - 2) % P;
    for (int i = 0; i < m; i ++) b[i] = 0;
    return res;
}

int main() {
    static int T, K, N, qn[MAX_T];
    scanf("%d%d", &T, &K), K ++;
    for (int i = 1; i <= T; i ++) {
        scanf("%d", &qn[i]);
        N = max(N, qn[i]);
    }
    
    // init
    static bool isp[MAX_N];
    static int pn, pr[MAX_N / 8];
    static int pw[MAX_N], ipw[MAX_N], pf[MAX_N], ipf[MAX_N];
    pw[0] = pw[1] = 1;
    for (int i = 2; i <= N; i ++) {
        isp[i] = 1;
    }
    for (int i = 2; i <= N; i ++) {
        if (isp[i]) {
            pr[++ pn] = i;
            pw[i] = power_mod(i, K);
        }
        for (int j = 1; j <= pn && i * pr[j] <= N; j ++) {
            isp[i * pr[j]] = 0;
            pw[i * pr[j]] = 1ll * pw[i] * pw[pr[j]] % P;
            if (i % pr[j] == 0) break;
        }
    }
    pf[0] = 1;
    for (int i = 1; i <= N; i ++) {
        pf[i] = 1ll * pf[i - 1] * pw[i] % P;
    }
    ipf[N] = power_mod(pf[N], P - 2);
    for (int i = N; i >= 1; i --) {
        ipf[i - 1] = 1ll * ipf[i] * pw[i] % P;
        ipw[i] = 1ll * ipf[i] * pf[i - 1] % P;
    }
    ipw[0] = 1;

    // calc
    static int n2, a[MAX_NTT], b[MAX_NTT];
    for (n2 = 1; n2 <= N; n2 <<= 1);
    for (int i = 0; i <= N; i ++) a[i] = ipf[i];
    poly_log(b, a, n2);
    for (int i = 0; i < n2; i ++) a[i] = 0;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1, t = 1; j <= N && i * j <= N; j ++) {
            t = 1ll * t * ipw[i] % P;
            a[i * j] = (a[i * j] + 1ll * b[j] * t) % P;
        }
    }
    for (int i = 0; i < n2; i ++) b[i] = 0;
    poly_exp(b, a, n2);

    // output
    for (int i = 1; i <= T; i ++) {
        int ans = 1ll * b[qn[i]] * pf[qn[i]] % P;
        printf("%d\n", ans);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
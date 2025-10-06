#include <cstdio>
#pragma GCC optimize("Ofast,no-stack-protector,unroll-loops,fast-math")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4.1,sse4.2,avx,popcnt,tune=native")
#include <immintrin.h>
#include <emmintrin.h>
#include <algorithm>

using namespace std;

const int MAX_NTT = 1 << 21 | 5;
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
int main() {
    static int n, n2, ans;
    static int a[MAX_NTT], b[MAX_NTT], c[MAX_NTT];
    static int fac[MAX_NTT], ifac[MAX_NTT];
    scanf("%d", &n);
    for (n2 = 1; n2 <= n; n2 <<= 1);
    fac[0] = 1;
    for (int i = 1; i <= n; i ++) fac[i] = 1ll * fac[i - 1] * i % P;
    ifac[n] = power_mod(fac[n], P - 2);
    for (int i = n; i >= 1; i --) ifac[i - 1] = 1ll * ifac[i] * i % P;
    a[0] = 1;
    for (int i = 1, t = 1; i <= n; i ++) a[i] = 1ll * a[i - 1] * t % P, t -= (t <<= 1) >= P ? P : 0;
    for (int i = 0; i <= n; i ++) a[i] = 1ll * a[i] * ifac[i] % P;
    poly_der(b, a, n + 1), poly_inv(c, a, n2);
    for (int i = 0; i < n; i ++) ans = (ans + 1ll * b[i] * c[n - 1 - i]) % P;
    ans = (ans + (n & 1 ? -1ll : 1ll) + P) * fac[n - 1] % P;
    ans += ans & 1 ? P : 0, ans >>= 1;
    printf("%d\n", ans);
    return 0;
}
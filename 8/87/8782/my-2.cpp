#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 1 << 13 | 5;
const int MAX_M = 10000 + 5;
const int P = 998244353, G = 3;

int N, M;
i64 m[MAX_M];
int f[MAX_N], g[MAX_N];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}
const int* ntt_get_w(int m) {
    static int *w[MAX_N], w_[MAX_N], *wh = w_;
    if (!w[m]) {
        wh[0] = 1;
        if (m > 1) {
            int wm = power_mod(G, (P - 1) / (m << 1));
            const int *ww = ntt_get_w(m >> 1);
            for (int i = m - 2; i >= 0; i -= 2) {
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
        const int *w = ntt_get_w(m);
        for (register int k = 0; k < n; k += m << 1) {
            for (register int i = k; i < k + m; i ++) {
                register int t0 = a[i], t1 = 1ll * a[i + m] * w[i - k] % P;
                a[i] = t0 + t1, a[i] -= a[i] >= P ? P : 0;
                t0 -= t1, t0 += t0 < 0 ? P : 0, a[i + m] = t0;
            }
        }
    }
    if (ty == 1) return;
    for (register int i = 1; i < n - i; i ++) swap(a[i], a[n - i]);
    register int t = power_mod(n, P - 2);
    for (register int i = 0; i < n; i ++) a[i] = 1ll * a[i] * t % P;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        scanf("%lld", &m[i]);
    }
    f[0] = 1;
    for (int i = 2, n = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            g[m[j] % i] ++;
        }
        for (; n < i * 2 - 2; n <<= 1);
        ntt(f, n, 1), ntt(g, n, 1);
        for (int j = 0; j < n; j ++) {
            f[j] = 1ll * f[j] * g[j] % P;
            g[j] = 0;;
        }
        ntt(f, n, -1);
        for (int j = i * 2 - 3; j >= i; j --) {
            f[j - i] += f[j];
            f[j - i] -= f[j - i] >= P ? P : 0;
            f[j] = 0;
        }
    }
    int t = power_mod(power_mod(M, N - 1), P - 2);
    for (int j = 0; j < N; j ++) {
        f[j] = 1ll * f[j] * t % P;
        printf("%d\n", f[j]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
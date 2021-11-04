#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1 << 20 | 5;
const int P = 998244353, G = 3;
typedef vector<int> Poly;

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}
int const* ntt_get_w(int m) {
    static int w_[MAX_N], *w[MAX_N], *wh = w_;
    if (!w[m]) {
        wh[0] = 1;
        int wm = power_mod(G, (P - 1) / (m << 1));
        int const* ww = ntt_get_w(m >> 1);
        for (int i = m - 2; i >= 0; i -= 2) {
            wh[i] = wh[i >> 1];
            wh[i + 1] = 1ll * wh[i] * wm % P;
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
        int const* w = ntt_get_w(m);
        for (int k = 0; k < n; k += m << 1) {
            for (register int i = k; i < k + m; i ++) {
                register int t0 = a[i], t1 = 1ll * a[i + m] * w[i - k] % P;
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


int N, K, D, T, a[MAX_N];
int fac[MAX_N], ifac[MAX_N];
int f[MAX_N];
struct PolyPalin {
    int *a;
};

void init_comb() {
    fac[0] = 1;
    for (int i = 1; i <= N; i ++) fac[i] = 1ll * fac[i - 1] * i % P;
    ifac[N] = power_mod(fac[N], P - 2);
    for (int i = N; i >= 1; i --) ifac[i - 1] = 1ll * ifac[i] * i % P;
}
inline int get_comb(int n, int k) {
    if (n < 0 || k < 0 || k > n) return 0;
    return 1ll * fac[n] * ifac[k] % P * ifac[n - k] % P;
}

int main() {
    scanf("%d%d%d", &N, &K, &D);
    init_comb();
    for (T = 0; ; T ++) {
        int n = N - T * K, k = K - T;
        f[T] = get_comb(n - (k - 1) * (D - 1) - 1, k - 1);
        if (!f[T]) break;
    }
    conq_solve()




}
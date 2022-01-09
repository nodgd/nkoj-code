#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

const int MAX_N = 100000 + 5;
const int MAX_NTT = 1 << 17 | 5;
const int P = 998244353, g = 3;

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}
namespace Poly {
    const int* ntt_get_w(int m) {
        static int *w[MAX_NTT], w_[MAX_NTT], *wh = w_;
        if (!w[m]) {
            wh[0] = 1;
            if (m > 1) {
                const int *ww = ntt_get_w(m >> 1);
                int t = power_mod(g, (P - 1) / (m << 1));
                for (int i = 0; i < m; i += 2) {
                    wh[i] = ww[i >> 1];
                    wh[i + 1] = 1ll * wh[i] * t % P;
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
            for (int k = 0; k < n; k += m << 1) {
                for (int i = k; i < k + m; i ++) {
                    int t0 = a[i], t1 = 1ll * a[i + m] * w[i - k] % P;
                    a[i] = t0 + t1, a[i] -= a[i] >= P ? P : 0;
                    a[i + m] = t0 - t1, a[i + m] += a[i + m] < 0 ? P : 0;
                }
            }
        }
        if (ty == 1) return;
        reverse(a + 1, a + n);
        int t = power_mod(n, P - 2);
        for (int i = 0; i < n; i ++) {
            a[i] = 1ll * a[i] * t % P;
        }
    }
    void addeq_mul(int c[], const int a[], const int b[], int na, int nb) {
        static int aa[MAX_NTT], bb[MAX_NTT], nc, n;
        for (nc = na + nb - 1, n = 1; n < nc; n <<= 1);
        for (int i = 0; i < na; i ++) aa[i] = a[i];
        for (int i = na; i < n; i ++) aa[i] = 0;
        for (int i = 0; i < nb; i ++) bb[i] = b[i];
        for (int i = nb; i < n; i ++) bb[i] = 0;
        ntt(aa, n, 1), ntt(bb, n, 1);
        for (int i = 0; i < n; i ++) aa[i] = 1ll * aa[i] * bb[i] % P;
        ntt(aa, n, -1);
        for (int i = 0; i < nc; i ++) c[i] += aa[i], c[i] -= c[i] >= P ? P : 0;
        for (int i = 0; i < n; i ++) aa[i] = bb[i] = 0;
    }
}

int* new_array(int n) {
    int* a = new int[n];
    for (int i = 0; i < n; i ++) a[i] = 0;
    return a;
}
void solve(int l, int r, const int c[], const int d[], int f[], int g[]) {
    if (l == r) {
        f[1] = d[l], f[0] = 1, g[0] = c[l];
    } else {
        int mid = l + r >> 1;
        int m0 = mid - l + 1, m1 = r - mid;
        int *f0 = new_array(m0 + 1), *g0 = new_array(m0);
        int *f1 = new_array(m1 + 1), *g1 = new_array(m1);
        solve(l, mid, c, d, f0, g0);
        solve(mid + 1, r, c, d, f1, g1);
        Poly::addeq_mul(f, f0, f1, m0 + 1, m1 + 1);
        Poly::addeq_mul(g, f0, g1, m0 + 1, m1);
        Poly::addeq_mul(g, g0, f1, m0, m1 + 1);
        delete[] f0, g0, f1, g1;
    }
}
int main() {
    static int N, c[MAX_N], d[MAX_N], f[MAX_N], g[MAX_N];
    static int ans, fac[MAX_N];
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        int p = read_int(), a = read_int(), b = read_int();
        c[i] = 1ll * p * a % P;
        d[i] = (p + (1ll - p + P) * b) % P;
    }
    solve(1, N, c, d, f, g);
    for (int i = fac[0] = 1; i <= N; i ++) {
        fac[i] = 1ll * fac[i - 1] * i % P;
    }
    for (int i = 0; i < N; i ++) {
        ans = (ans + 1ll * g[i] * fac[i] % P * fac[N - i - 1]) % P;
    }
    ans = 1ll * ans * power_mod(fac[N], P - 2) % P;
    printf("%d\n", ans);
    return 0;
}
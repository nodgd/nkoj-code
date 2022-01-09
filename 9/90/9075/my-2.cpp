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
}

static int arr_[MAX_NTT << 2], *arh = arr_;
int* new_array(int n) {
    for (int i = 0; i < n; i ++) arh[i] = 0;
    return arh += n, arh - n;
}
void solve(int l, int r, const int c[], const int d[], int f[], int g[]) {
    if (r - l <= 50) {
        f[0] = 1;
        for (int k = 0; k <= r - l; k ++) {
            int ck = c[k + l], dk = d[k + l];
            for (int i = k; i >= 0; i --) {
                if (i) g[i] = (g[i] + 1ll * g[i - 1] * dk) % P;
                g[i] = (g[i] + 1ll * f[i] * ck) % P;
                f[i + 1] = (f[i + 1] + 1ll * f[i] * dk) % P;
            }
        }
    } else {
        int mid = l + r >> 1, n;
        for (n = 1; n <= r - l + 1; n <<= 1);
        int *f1 = new_array(n), *g1 = new_array(n);
        solve(l, mid, c, d, f, g);
        solve(mid + 1, r, c, d, f1, g1);
        Poly::ntt(f, n, 1), Poly::ntt(g, n, 1);
        Poly::ntt(f1, n, 1), Poly::ntt(g1, n, 1);
        for (int i = 0; i < n; i ++) {
            g[i] = (1ll * f[i] * g1[i] + 1ll * f1[i] * g[i]) % P;
            f[i] = 1ll * f[i] * f1[i] % P;
        }
        Poly::ntt(f, n, -1), Poly::ntt(g, n, -1);
        arh -= n + n;
    }
}
int main() {
    static int N, c[MAX_N], d[MAX_N], f[MAX_NTT], g[MAX_NTT];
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
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
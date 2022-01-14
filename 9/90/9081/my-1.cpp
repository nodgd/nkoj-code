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

const int MAX_N = 200000 + 5;
const int MAX_NTT = 1 << 19 | 5;
const int P = 998244353, g = 3;

int N, H, h[MAX_N];
int fac[MAX_N << 1], ifac[MAX_N << 1];
map<int,vector<int>> dp;

inline int upto2(int n) {
    int m = 1;
    for (; m < n; m <<= 1);
    return m;
}
inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}
void init_all() {
    N = 200000 * 2;
    fac[0] = 1;
    for (int i = 1; i <= N; i ++) fac[i] = 1ll * fac[i - 1] * i % P;
    ifac[N] = power_mod(fac[N], P - 2);
    for (int i = N; i >= 1; i --) ifac[i - 1] = 1ll * ifac[i] * i % P;
}
const int* ntt_get_w(int m) {
    static int *w[MAX_NTT], w_[MAX_NTT], *wh = w_;
    if (!w[m]) {
        wh[0] = 1;
        if (m > 1) {
            int wm = power_mod(g, (P - 1) / (m << 1));
            const int *ww = ntt_get_w(m >> 1);
            for (int i = m - 2; i >= 0; i -= 2) {
                wh[i] = ww[i >> 1];
                wh[i + 1] = 1ll * wh[i] * wm % P;
            }
        }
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
    for (int i = 0; i < n; i ++) a[i] = 1ll * a[i] * n % P;
}

namespace Conq {
    const int LIM = 20;
    int v_[MAX_NTT << 5], *vh = v_;
    int* alloc(int n) {
        for (int i = 0; i < n; i ++) vh[i] = 0;
        vh += n;
        return vh - n;
    }
    void free(int n) {
        vh -= n;
    }
    int k, a[MAX_NTT], b[MAX_NTT], c[MAX_NTT];
    int dp[1005][1005];
    void update_d_to_l(int n, int m, const int f[], int g[]) {
        if (min(n, m) <= LIM) {
            for (int i = 1; i < m; i ++) {
                int t = 0;
                for (int j = 1; j <= n; j ++) {
                    t = (t + 1ll * f[j] * ifac[j - 1] % P * fac[i + j - 2]) % P;
                }
                g[i] = (g[i] + 1ll * t * ifac[i - 1]) % P;
                // printf("d2l: g[%d]=%d\n", i, g[i]);
            }
        } else {
            k = upto2(n + m);
            for (int i = 1; i <= n; i ++) a[n - i] = 1ll * f[i] * ifac[i - 1] % P;
            for (int i = 0; i < n + m; i ++) b[i] = fac[i];
            ntt(a, k, 1), ntt(b, k, 1);
            for (int i = 0; i < k; i ++) a[i] = 1ll * a[i] * b[i] % P;
            ntt(a, k, -1);
            for (int i = 1; i <= m; i ++) g[i] = (g[i] + 1ll * a[n + i - 1] * ifac[i]) % P;
            for (int i = 0; i < k; i ++) a[i] = b[i] = 0;
        }
    }
    void update_d_to_u(int n, int m, const int f[], int g[]) {
        if (min(n, m) <= LIM) {
            for (int i = 1; i <= n; i ++) b[i] = 1ll * ifac[i - 1] * ifac[m] % P * fac[m + i - 1] % P;
            for (int i = 0; i < n; i ++) a[i] = d[i] - d[i + 1], a[i] += a[i] < 0 ? P : 0;
            a[n] = d[n];
            for (int i = 0; i < n; i ++) {
                int t = 0;
                for (int j = i + 1; j <= n; j ++) {
                    t = (t + 1ll * a[j] * b[j - i]) % P;
                }
                g[i] += t, g[i] -= g[i] >= P ? P : 0;
                printf("d2u: g[%d]=%d\n", i, g[i]);
            }
        } else {

        }
    }
    void update_r_to_l(int n, int m, const int f[], int g[]) {
        if (min(n, m) <= LIM) {
            for (int i = 0; i < m; i ++) c[i] = 1ll * ifac[i] * ifac[n - 1] % P * fac[i + n - 1] % P;
            for (int i = 1; i < m; i ++) {
                int t = 0;
                for (int j = 1; j <= i; j ++) {
                    t = (t + 1ll * f[j] * c[i - j]) % P;
                }
                g[i] += t, g[i] -= g[i] >= P ? P : 0;
                // printf("r2l: g[%d]=%d\n", i, g[i]);
            }
        } else {

        }
    }
    void update_r_to_u(int n, int m, const int f[], int g[]) {
        if (min(n, m) <= LIM) {
            for (int i = 0; i < n; i ++) {
                int t = 0;
                for (int j = 1; j <= m; j ++) {
                    t = (t + 1ll * f[j] * ifac[m - j] % P * fac[m - j + n - i - 1]) % P;
                }
                g[i] = (g[i] + 1ll * t * ifac[n - i - 1]) % P;
                printf("r2u: g[%d]=%d\n", i, g[i]);
            }
        } else {
            k = upto2(n + m);
            for (int i = 0; i < m; i ++) a[i] = 1ll * f[i] * ifac[m - i] % P;
            for (int i = 0; i < n + m; i ++) b[i] = fac[i];
            ntt(a, k, 1), ntt(b, k, 1);
            for (int i = 0; i < k; i ++) a[i] = 1ll * a[i] * b[i] % P;
            ntt(a, k, -1);
            for (int i = 0; i < n; i ++) g[i] = 1ll * a[n + m - 1 - i] * ifac[n - i] % P;
            for (int i = 0; i < k; i ++) a[i] = b[i] = 0;
        }
    }
    void solve(int xl, int xr, int yl, int yr, const int fd[], int fl[]) {
        if (xl + 1 == xr) {
            for (int i = 0; i <= yr - yl; i ++) fl[i] = fd[0];
        } else {
            int xm = xl + xr >> 1, ym = h[xm];
            int n = xm - xl, m = ym - yl;
            int *fr = alloc(m + 1), *fu = alloc(n + 1);
            
            printf("[A]xl=%d,xr=%d:    yl=%d,yr=%d  n=%d,m=%d\n", xl, xr, yl, yr, n, m);
            printf("    fd=");
            for (int i = 0; i <= xr - xl; i ++) printf("%d(%d), ", fd[i], dp[xl + i][yl]);
            printf("\n");



            solve(xm, xr, yl, ym, fd + xm - xl, fr);


            
            printf("[B]xl=%d,xr=%d:    yl=%d,yr=%d  n=%d,m=%d\n", xl, xr, yl, yr, n, m);
            printf("    fd=");
            for (int i = 0; i <= n; i ++) printf("%d(%d), ", fd[i], dp[xl + i][yl]);
            printf("\n");
            printf("    fr=");
            for (int i = 0; i <= m; i ++) printf("%d(%d), ", fr[i], dp[xm][yl + i]);
            printf("\n");

            if (m) {
                update_d_to_l(n, m, fd, fl);
                printf("    d2l ok\n");
                update_d_to_u(n, m, fd, fu);
                printf("    d2u ok\n");
                update_r_to_l(n, m, fr, fl);
                printf("    r2l ok\n");
                update_r_to_u(n, m, fr, fu);
                printf("    r2u ok\n");
                fl[0] = fd[0], fl[m] = fu[0], fu[n] = fr[m];
            } else {
                fl[0] = fd[0];
                for (int i = 0; i <= n; i ++) fu[i] = fd[i];
            }

            printf("    fu=");
            for (int i = 0; i <= n; i ++) printf("%d(%d), ", fu[i], dp[xl + i][ym]);
            printf("\n");
            printf("    fl=");
            for (int i = 0; i <= m; i ++) printf("%d(%d), ", fl[i], dp[xl][yl + i]);
            printf("\n");

            solve(xl, xm, ym, yr, fu, fl + ym - yl);
            
            printf("[C]xl=%d,xr=%d:    yl=%d,yr=%d  n=%d,m=%d\n", xl, xr, yl, yr, n, m);
            printf("    fl=");
            for (int i = 0; i <= yr - yl; i ++) printf("%d(%d), ", fl[i], dp[xl][yl + i]);
            printf("\n");
            free(n + 1), free(m + 1);
        }
    }
    void main() {
        N = read_int();
        for (int i = 1; i <= N; i ++) h[i] = read_int();
        reverse(h + 1, h + 1 + N);
        H = h[1], h[++ N] = 1;

        if (min(N, H) <= 100) {
            dp[N][1] = 1;
            for (int i = N - 1; i >= 1; i --) {
                int t = 0, *dp0 = dp[i], *dp1 = dp[i + 1];
                printf("i=%d, dp=", i);
                for (int j = 1; j <= h[i]; j ++) {
                    t += dp1[j], t -= t >= P ? P : 0;
                    dp0[j] = t;
                    printf("%d,", dp0[j]);
                }
                printf("\n");
            }
            printf("====\n");
            fflush(stdout);
        }

        int *fd = alloc(N), *fl = alloc(H);
        int ans = 0;
        for (int i = 0; i < N; i ++) fd[i] = 1;
        Conq::solve(1, N, 1, H, fd, fl);
        for (int i = 0; i < H; i ++) ans += fl[i], ans -= ans >= P ? P : 0;
        free(H), free(N);
        printf("%d\n", ans);
    }
}
using namespace Conq;

int main() {
    init_all();
    for (int T = read_int(); T --; ) {
        Conq::main();
    }
    return 0;
}
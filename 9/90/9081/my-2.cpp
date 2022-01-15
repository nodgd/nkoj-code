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

inline int upto2(int n) {
    int k = 1;
    for (; k < n; k <<= 1);
    return k;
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
    for (int i = 0; i < n; i ++) a[i] = 1ll * a[i] * t % P;
}

namespace Conq {
    const int LIM = 50;
    int v_[MAX_NTT << 3], *vh = v_;
    int* alloc(int n) {
        for (int i = 0; i < n; i ++) vh[i] = 0;
        return vh += n, vh - n;
    }
    void free(int n) {
        vh -= n;
    }
    int k, aa[MAX_NTT], bb[MAX_NTT];
    void update_vertical(const int f[], int g[], int n, int m) {
        for (int i = 1; i <= n; i ++) aa[i] = 1ll * f[i] * ifac[n - i] % P;
        if (min(n, m) <= LIM) {
            for (int i = 1; i <= m; i ++) {
                int t = 0;
                for (int j = 1; j <= n; j ++) {
                    t = (t + 1ll * aa[j] * fac[i - 1 + n - j]) % P;
                }
                g[i] = (g[i] + 1ll * t * ifac[i - 1]) % P;
            }
            for (int i = 1; i <= n; i ++) aa[i] = 0;
        } else {
            k = upto2(n + m);
            for (int i = 0; i < m + n; i ++) bb[i] = fac[i];
            ntt(aa, k, 1), ntt(bb, k, 1);
            for (int i = 0; i < k; i ++) aa[i] = 1ll * aa[i] * bb[i] % P;
            ntt(aa, k, -1);
            for (int i = 1; i <= m; i ++) g[i] = (g[i] + 1ll * aa[n - 1 + i] * ifac[i - 1]) % P;
            for (int i = 0; i < k; i ++) aa[i] = bb[i] = 0;
        }
    }
    void update_parallel(const int f[], int g[], int n, int m) {
        for (int i = 1; i <= n; i ++) aa[i] = f[i];
        for (int i = 0; i < n; i ++) bb[i] = 1ll * fac[m - 1 + i] * ifac[m - 1] % P * ifac[i] % P;
        if (n <= LIM) {
            for (int i = 1; i <= n; i ++) {
                int t = g[i];
                for (int j = 1; j <= i; j ++) {
                    t = (t + 1ll * aa[j] * bb[i - j]) % P;
                }
                g[i] = t;
            }
            for (int i = 0; i <= n; i ++) aa[i] = bb[i] = 0;
        } else {
            k = upto2(n + n);
            ntt(aa, k, 1), ntt(bb, k, 1);
            for (int i = 0; i < k; i ++) aa[i] = 1ll * aa[i] * bb[i] % P;
            ntt(aa, k, -1);
            for (int i = 1; i <= n; i ++) g[i] += aa[i], g[i] -= g[i] >= P ? P : 0;
            for (int i = 0; i < k; i ++) aa[i] = bb[i] = 0;
        }
    }
    void solve(int xl, int xr, const int *fd, int *fr) {
        int yl = h[xl], yr = h[xr];
        if (xl + 1 == xr) {
            int t = fd[xr - xl];
            for (int i = 0; i <= yr - yl; i ++) fr[i] = t;
        } else {
            int xm = xl + xr >> 1, ym = h[xm];
            int n = xr - xm, m = ym - yl;
            int *fl = alloc(m + 1), *fu = alloc(n + 1);
            solve(xl, xm, fd, fl);
            fd = fd - xl + xm;
            if (m) {
                update_vertical(fd, fr, n, m);
                update_parallel(fd, fu, n, m);
                update_parallel(fl, fr, m, n);
                update_vertical(fl, fu, m, n);
                fr[0] = fd[n], fu[0] = fl[m];
            } else {
                fr[0] = fd[n];
                for (int i = 0; i <= n; i ++) fu[i] = fd[i];
            }
            solve(xm, xr, fu, fr + m);
            free(n + 1), free(m + 1);
        }
        // if (xr - xl <= LIM >> 1 || yr - yl <= LIM >> 1) return;
        printf("xl=%d,xr=%d: yl=%d,yr=%d\n", xl, xr, yl, yr);
        printf("fr=");
        for (int i = 0; i <= yr - yl && i <= 20; i ++) printf("%d,", fr[i]);
        printf("\n");
    }
    void main() {
        N = read_int();
        for (int i = 1; i <= N; i ++) h[i] = read_int();
        H = h[N], h[0] = 1;
        int *fd = alloc(N + 1), *fr = alloc(H), ans = 0;
        for (int i = 0; i <= N; i ++) fd[i] = 1;
        Conq::solve(0, N, fd, fr);
        for (int i = 0; i < H; i ++) ans += fr[i], ans -= ans >= P ? P : 0;
        free(H), free(N + 1);
        printf("%d\n", ans);
    }
}

int main() {
    init_all();
    for (int T = read_int(); T --; ) Conq::main();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
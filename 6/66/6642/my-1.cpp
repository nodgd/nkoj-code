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

typedef double f64;
const int MAX_N = 100000 + 5;
const int MAX_FFT = 1 << 18 | 5;
const int P = 1000000007;
const f64 PI = 3.1415926535897932384626433832795;

int N;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int vis[MAX_N << 1], siz[MAX_N], gc;
int V, D, ver[MAX_N], dis[MAX_N];
int f[MAX_N], inv[MAX_N], cnt[MAX_N], g[MAX_N];

struct c64 {
    f64 re, im;
    c64(f64 r = 0, f64 i = 0) : re(r), im(i) {}
    inline c64 operator + (const c64 &b) { return c64(re + b.re, im + b.im); }
    inline c64 operator - (const c64 &b) { return c64(re - b.re, im - b.im); }
    inline c64 operator * (const c64 &b) { return c64(re * b.re - im * b.im, re * b.im + im * b.re); }
};

const c64* fft_get_w(int m) {
    static c64 *w[MAX_FFT], w_[MAX_FFT], *wh = w_;
    if (!w[m]) {
        wh[0].re = 1;
        if (m > 1) {
            c64 wm(cos(PI / m), sin(PI / m));
            const c64* wl = fft_get_w(m >> 1);
            for (int i = 0; i < m; i += 2) {
                wh[i] = wl[i >> 1];
                wh[i + 1] = wh[i] * wm;
            }
        }
        w[m] = wh, wh += m;
    }
    return w[m];
}
void fft(c64 a[], int n, int ty) {
    for (int i = 0, j = 0; i < n; i ++) {
        if (i < j) swap(a[i], a[j]);
        for (int k = n >> 1; (j ^= k) < k; k >>= 1);
    }
    for (int m = 1; m < n; m <<= 1) {
        const c64 *w = fft_get_w(m);
        for (int k = 0; k < n; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                c64 t0 = a[i], t1 = a[i + m] * w[i - k];
                a[i] = t0 + t1, a[i + m] = t0 - t1;
            }
        }
    }
    if (ty == 1) return;
    for (int i = 1; i < n - i; i ++) swap(a[i], a[n - i]);
    f64 t = 1.0 / n;
    for (int i = 0; i < n; i ++) a[i].re *= t, a[i].im *= t;
}
void conv_update(int ty) {
    static c64 a[MAX_FFT], b[MAX_FFT];
    if (D >= 40) {
        int n;
        for (n = 1; n <= D << 1; n <<= 1);
        for (int i = 0; i <= D; i ++) a[i].re = cnt[D - i];
        for (int i = 0; i <= D << 1; i ++) b[i].re = inv[i + 1];
        fft(a, n, 1), fft(b, n, 1);
        for (int i = 0; i < n; i ++) a[i] = a[i] * b[i];
        fft(a, n, -1);
        for (int i = 0; i <= D; i ++) g[i] = (long long) (a[i + D].re + 0.5) % P;
        for (int i = 0; i < n; i ++) a[i].re = a[i].im = 0;
        for (int i = 0; i < n; i ++) b[i].re = b[i].im = 0;
    } else {
        for (int i = 0; i <= D; i ++) {
            g[i] = 0;
            for (int j = 0; j <= D; j ++) {
                g[i] = (g[i] + 1ll * cnt[j] * inv[i + j + 1]) % P;
            }
        }
    }
    if (ty == -1) for (int i = 0; i <= D; i ++) g[i] = g[i] ? P - g[i] : 0;
    for (int i = 1; i <= V; i ++) {
        f[ver[i]] += g[dis[i]];
        f[ver[i]] -= f[ver[i]] >= P ? P : 0;
        cnt[dis[i]] = 0;
    }
}
void dfs_center(int u, int fa, int n) {
    int ms = 0;
    siz[u] = 1;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (!vis[v] && v != fa) {
            dfs_center(v, u, n);
            siz[u] += siz[v];
            ms = max(ms, siz[v]);
        }
    }
    ms = max(ms, n - siz[u]);
    gc = ms << 1 <= n ? u : gc;
}
void dfs_collect(int u, int fa, int d) {
    V ++, ver[V] = u, dis[V] = d;
    D = max(D, d), cnt[d] ++;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (!vis[v] && v != fa) {
            dfs_collect(v, u, d + 1);
        }
    }
}
void solve(int u, int n) {
    gc = 0, dfs_center(u, 0, n);
    vis[u = gc] = 1;
    V = D = 0, dfs_collect(u, 0, 0);
    conv_update(1);
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (!vis[v]) {
            V = 0, dfs_collect(v, u, 1);
            conv_update(-1);
            solve(v, siz[v] < siz[u] ? siz[v] : n - siz[u]);
        }
    }
}
int main() {
    N = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    inv[1] = 1;
    for (int i = 2; i <= N; i ++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
    }
    solve(1, N);
    int ans = 0;
    for (int i = 1; i <= N; i ++) ans += f[i], ans -= ans >= P ? P : 0;
    for (int i = 1; i <= N; i ++) ans = 1ll * ans * i % P;
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
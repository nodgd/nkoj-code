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
struct c64 {
    f64 re, im;
    c64() : re(0), im(0) {}
    c64(f64 re_, f64 im_) : re(re_), im(im_) {}
    c64 operator + (const c64 &b) const { return c64(re + b.re, im + b.im); }
    c64 operator - (const c64 &b) const { return c64(re - b.re, im - b.im); }
    c64 operator * (const f64 &b) const { return c64(re * b, im * b); }
    c64 operator * (const c64 &b) const { return c64(re * b.re - im * b.im, re * b.im + im * b.re); }
};

const int MAX_N = 100000 + 5;
const int MAX_FFT = 1 << 19 | 5;
const f64 PI = 3.1415926535897932384626433832795;

int N, wd[MAX_N], ans[MAX_N];
int elast[MAX_N], vis[MAX_N], size[MAX_N], gc;
struct Edge {
    int y, next;
} e[MAX_N << 1];
int V, vd[MAX_N][2], D, cd[MAX_N], fd[MAX_N];

const int* ntt_get_rev(int n) {
    static map<int, const int*> rev;
    static int r_[MAX_FFT << 1], *rh = r_;
    if (!rev.count(n)) {
        for (int i = 0, j = 0; i < n; i ++) {
            rh[i] = j;
            for (int k = n >> 1; (j ^= k) < k; k >>= 1);
        }
        rev[n] = rh;
        rh += n;
    }
    return rev[n];
}
const c64* ntt_get_w(int m) {
    static map<int, const c64*> w;
    static c64 w_[MAX_FFT], *wh = w_;
    if (!w.count(m)) {
        c64 wm(cos(PI / m), sin(PI / m));
        wh[0].re = 1;
        for (int i = 1; i < m; i ++) {
            wh[i] = wh[i - 1] * wm;
        }
        w[m] = wh;
        wh += m;
    }
    return w[m];
}
void fft_core(c64 a[], int n) {
    const int* rev = ntt_get_rev(n);
    for (int i = 0; i < n; i ++) {
        swap(a[i], a[max(i, rev[i])]);
    }
    for (int m = 1; m < n; m <<= 1) {
        const c64 *w = ntt_get_w(m);
        for (int k = 0; k < n; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                c64 t0 = a[i], t1 = a[i + m] * w[i - k];
                a[i] = t0 + t1;
                a[i + m] = t0 - t1;
            }
        }
    }
}
void fft(c64 a[], int n, int ty) {
    fft_core(a, n);
    if (ty == -1) {
        reverse(a + 1, a + n);
        f64 t = 1.0 / n;
        for (int i = 0; i < n; i ++) {
            a[i] = a[i] * t;
        }
    }
}
const c64* convolution_get_b(int n) {
    static map<int, const c64*> b;
    static c64 b_[MAX_FFT], *bh = b_;
    if (!b.count(n)) {
        for (int i = 0; i < n; i ++) {
            bh[i].re = wd[i];
        }
        fft(bh, n, 1);
        b[n] = bh;
        bh += n;
    }
    return b[n];
}
void convolution_update(int ty) {
    if (D <= 320) {
        for (int i = 0; i <= D; i ++) {
            for (int j = 0; j <= D; j ++) {
                fd[i] += cd[j] * wd[i + j];
            }
        }
    } else {
        static c64 a[MAX_FFT];
        int n = 1;
        for (; n <= D << 1; n <<= 1);
        const c64* b = convolution_get_b(n);
        for (int i = 0; i <= D; i ++) a[i].re = cd[D - i];
        fft(a, n, 1);
        for (int i = 0; i < n; i ++) a[i] = a[i] * b[i];
        fft(a, n, -1);
        for (int i = 0; i <= D; i ++) fd[i] = (int) (a[i + D].re + 0.5);
        for (int i = 0; i < n; i ++) a[i].re = 0, a[i].im = 0;
    }
    for (int i = 1; i <= V; i ++) {
        ans[vd[i][0]] += ty * fd[vd[i][1]];
    }
    for (int i = 0; i <= D; i ++) {
        fd[i] = cd[i] = 0;
    }
}

void dfs_find_gc(int u, int fa, int n) {
    int ms = 0;
    size[u] = 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v] && v != fa) {
            dfs_find_gc(v, u, n);
            size[u] += size[v];
            ms = max(ms, size[v]);
        }
    }
    ms = max(ms, n - size[u]);
    gc = ms << 1 <= n ? u : gc;
}
void dfs_collect(int u, int fa, int dis) {
    vd[++ V][0] = u;
    vd[V][1] = dis;
    D = D < dis ? dis : D;
    cd[dis] ++;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v] && v != fa) {
            dfs_collect(v, u, dis + 1);
        }
    }
}
void conq_solve(int u, int n) {
    gc = 0, dfs_find_gc(u, 0, n);
    vis[u = gc] = 1;
    V = D = 0, dfs_collect(u, 0, 0);
    convolution_update(1);
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v]) {
            V = D = 0, dfs_collect(v, u, 1);
            convolution_update(-1);
            conq_solve(v, V);
        }
    }
}

int main() {
    N = read_int();
    for (int i = 0; i < N; i ++) {
        wd[i] = read_int();
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        e[j].y = y;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    conq_solve(1, N);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", ans[i], i < N ? ' ' : '\n');
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
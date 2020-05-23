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
const int MAX_NTT = 1 << 19 | 5;
const int P = 1004535809, g = 3;

int N, wd[MAX_N], ans[MAX_N];
int elast[MAX_N], vis[MAX_N], size[MAX_N], gc;
struct Edge {
    int y, next;
} e[MAX_N << 1];
int V, vd[MAX_N][2], D, cd[MAX_N], fd[MAX_N];

int power_mod(int a, int b) {
    int c = 1;
    while (b) {
        if (b & 1) {
            c = 1ll * c * a % P;
        }
        a = 1ll * a * a % P;
        b >>= 1;
    }
    return c;
}
const int* ntt_get_rev(int n) {
    static map<int, const int*> rev;
    static int r_[MAX_NTT << 1], *rh = r_;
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
const int* ntt_get_w(int m) {
    static map<int, const int*> w;
    static int w_[MAX_NTT], *wh = w_;
    if (!w.count(m)) {
        int wm = power_mod(g, (P - 1 >> 1) / m);
        for (int i = wh[0] = 1; i < m; i ++) {
            wh[i] = 1ll * wh[i - 1] * wm % P;
        }
        w[m] = wh;
        wh += m;
    }
    return w[m];
}
void ntt_core(int a[], int n) {
    const int* rev = ntt_get_rev(n);
    for (int i = 0; i < n; i ++) {
        swap(a[i], a[max(i, rev[i])]);
    }
    for (int m = 1; m < n; m <<= 1) {
        const int *w = ntt_get_w(m);
        for (int k = 0; k < n; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                register int t0 = a[i];
                register int t1 = 1ll * a[i + m] * w[i - k] % P;
                a[i] -= (a[i] = t0 + t1) >= P ? P : 0;
                a[i + m] += (a[i + m] = t0 - t1) < 0 ? P : 0;
            }
        }
    }
}
void ntt(int a[], int n, int ty) {
    ntt_core(a, n);
    if (ty == -1) {
        reverse(a + 1, a + n);
        ty = power_mod(n, P - 2);
        for (int i = 0; i < n; i ++) {
            a[i] = 1ll * a[i] * ty % P;
        }
    }
}
const int* convolution_get_b(int n) {
    static map<int, const int*> b;
    static int b_[MAX_NTT], *bh = b_;
    if (!b.count(n)) {
        for (int i = 0; i < n; i ++) bh[i] = wd[i];
        ntt(bh, n, 1);
        b[n] = bh;
        bh += n;
    }
    return b[n];
}
void convolution_update(int ty) {
    if (D <= 233) {
        for (int i = 0; i <= D; i ++) {
            for (int j = 0; j <= D; j ++) {
                fd[i] += cd[j] * wd[i + j];
            }
        }
    } else {
        static int a[MAX_NTT];
        int n = 1;
        for (; n <= D << 1; n <<= 1);
        const int* b = convolution_get_b(n);
        for (int i = 0; i <= D; i ++) a[i] = cd[D - i];
        ntt(a, n, 1);
        for (int i = 0; i < n; i ++) a[i] = 1ll * a[i] * b[i] % P;
        ntt(a, n, -1);
        for (int i = 0; i <= D; i ++) fd[i] = a[i + D];
        for (int i = 0; i < n; i ++) a[i] = 0;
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
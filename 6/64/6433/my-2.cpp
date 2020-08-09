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

const int MAX_N = 234567 + 5;
const int MAX_NTT = 1 << 19 | 5;
const int P = 998244353, g = 3;

int N, A, B;
int ans, ans_pub, ans_item[MAX_N];
int elast[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 1];
int fath[MAX_N], siz[MAX_N];
int M, c[MAX_N];

void dfs_init(int u, int fa) {
    fath[u] = fa;
    siz[u] = 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dfs_init(v, u);
            siz[u] += siz[v];
        }
    }
}

inline int power_mod(int a, int b) {
    int c = 1;
    while (b) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
        b >>= 1;
    }
    return c;
}
namespace Poly {
    const int* ntt_get_rev(int n) {
        static int* rev[MAX_NTT];
        if (!rev[n]) {
            register int* rn = new int [n];
            rn[0] = 0;
            for (register int i = 0, j = 0; i < n; i ++) {
                rn[i] = i < j ? j : i;
                for (register int k = n >> 1; (j ^= k) < k; k >>= 1);
            }
            rev[n] = rn;
        }
        return rev[n];
    }
    const int* ntt_get_omega(int m) {
        static int *w[MAX_NTT];
        if (!w[m]) {
            register int* wm = new int[m];
            register int w0 = power_mod(g, (P - 1 >> 1) / m);
            wm[0] = 1;
            if (m > 1) {
                register const int* wk = ntt_get_omega(m >> 1);
                for (register int i = 0; i < m; i += 2) wm[i + 1] = 1ll * (wm[i] = wk[i >> 1]) * w0 % P;
            }
            w[m] = wm;
        }
        return w[m];
    }
    void ntt(int a[], int n, int ty) {
        const int* rev = ntt_get_rev(n);
        register int t0, t1;
        for (int i = 0; i < n; i ++) t0 = a[i], a[i] = a[rev[i]], a[rev[i]] = t0;
        for (int m = 1; m < n; m <<= 1) {
            const int *w = ntt_get_omega(m);
            for (register int k = 0; k < n; k += m << 1) {
                for (register int i = k; i < k + m; i ++) {
                    t0 = a[i];
                    t1 = 1ll * a[i + m] * w[i - k] % P;
                    a[i] = t0 + t1 - (t0 + t1 >= P ? P : 0);
                    a[i + m] = t0 - t1 + (t0 - t1 < 0 ? P : 0);
                }
            }
        }
        if (ty == 1) return;
        for (register int i = 1; i < n - i; i ++) t0 = a[i], a[i] = a[n - i], a[n - i] = t0;
        t0 = power_mod(n, P - 2);
        for (register int i = 0; i < n; i ++) a[i] = 1ll * a[i] * t0 % P;
    }
    void inv(const int a[], int na, int b[], int nb) {
        static int c[MAX_NTT];
        for (register int i = 0; i < nb; i ++) b[i] = 0;
        b[0] = power_mod(a[0], P - 2);
        int m = min(nb, 16);
        for (register int k = 1; k < m; k ++) {
            register int t = 0;
            for (register int i = 1; i <= k; i ++) t = (t + 1ll * a[i] * b[k - i]) % P;
            b[k] = 1ll * (P - b[0]) * t % P;
        }
        for (; m < nb; m <<= 1) {
            for (register int i = 0; i < na && i < m << 1; i ++) c[i] = a[i];
            ntt(c, m << 2, 1);
            ntt(b, m << 2, 1);
            for (register int i = 0; i < m << 2; i ++) b[i] = (2 - 1ll * c[i] * b[i] % P + P) * b[i] % P;
            ntt(b, m << 2, -1);
            for (register int i = m << 1; i < m << 2; i ++) b[i] = 0;
        }
        for (int i = 0; i < nb << 1; i ++) c[i] = 0;
    }
    void mod(const int a[], int na, const int b[], int nb, int d[]) {
        static int aa[MAX_NTT], bb[MAX_NTT], c[MAX_NTT];
        int nc = na - nb + 1, n;
        for (n = 1; n < nc; n <<= 1);
        for (register int i = 0; i < nb && i < n; i ++) aa[i] = b[nb - 1 - i];
        inv(aa, nb, bb, n);
        for (register int i = 0; i < n; i ++) aa[i] = a[na - 1 - i];
        for (register int i = n; i < n << 1; i ++) aa[i] = 0;
        ntt(aa, n << 1, 1);
        ntt(bb, n << 1, 1);
        for (register int i = 0; i < n << 1; i ++) aa[i] = 1ll * aa[i] * bb[i] % P;
        ntt(aa, n << 1, -1);
        for (register int i = 0; i < nc; i ++) c[i] = aa[nc - 1 - i];
        for (n = 1; n < na; n <<= 1);
        for (register int i = 0; i < nb; i ++) bb[i] = b[i];
        for (register int i = nb; i < n; i ++) bb[i] =0;
        ntt(bb, n, 1);
        ntt(c, n, 1);
        for (register int i = 0; i < n; i ++) bb[i] = 1ll * bb[i] * c[i] % P;
        ntt(bb, n, -1);
        for (register int i = 0; i < nb - 1; i ++) d[i] = a[i] - bb[i], d[i] += d[i] < 0 ? P : 0;
        for (register int i = 0; i < n; i ++) aa[i] = 0;
        for (register int i = 0; i < n; i ++) bb[i] = 0;
        for (register int i = 0; i < n; i ++) c[i] = 0;
    }
    void der(const int a[], int na, int b[]) {
        for (register int i = 0; i + 1 < na; i ++) {
            b[i] = (i + 1ll) * a[i + 1] % P;
        }
        b[na - 1] = 0;
    }
    void mul(const int a[], int na, const int b[], int nb, int c[]) {
        static int aa[MAX_NTT], bb[MAX_NTT], n;
        if (na <= 100 || nb <= 100) {
            n = na + nb - 1;
            for (register int i = 0; i < n; i ++) c[i] = 0;
            for (register int i = 0; i < na; i ++) {
                for (register int j = 0; j < nb; j ++) {
                    c[i + j] = (c[i + j] + 1ll * a[i] * b[j]) % P;
                }
            }
        } else {
            for (n = 1; n < na + nb - 1; n <<= 1);
            for (register int i = 0; i < na; i ++) aa[i] = a[i];
            for (register int i = 0; i < nb; i ++) bb[i] = b[i];
            ntt(aa, n, 1);
            ntt(bb, n, 1);
            for (register int i = 0; i < n; i ++) aa[i] = 1ll * aa[i] * bb[i] % P;
            ntt(aa, n, -1);
            for (register int i = 0; i < na + nb - 1; i ++) c[i] = aa[i];
            for (register int i = 0; i < n; i ++) aa[i] = 0;
            for (register int i = 0; i < n; i ++) bb[i] = 0;
        }
    }
    int* mpe_b[MAX_NTT];
    void mpe_init(const int x[], int i, int l, int r) {
        int *b = new int[r - l + 2];
        if (l == r) {
            b[0] = x[l], b[1] = P - 1;
        } else {
            int mid = l + r >> 1;
            mpe_init(x, i << 1, l, mid);
            mpe_init(x, i << 1 | 1, mid + 1, r);
            mul(mpe_b[i << 1], mid - l + 2, mpe_b[i << 1 | 1], r - mid + 1, b);
        }
        mpe_b[i] = b;
    }
    void mpe_solve(const int a[], int na, const int x[], int y[], int i, int l, int r) {
        const int* aa;
        int n;
        if (na < r - l + 2) {
            aa = a, n = na;
        } else {
            int* aaa = new int[r - l + 1];
            mod(a, na, mpe_b[i], r - l + 2, aaa);
            aa = aaa, n = r - l + 1;
        }
        if (r - l + 1 <= 128) {
            for (register int k = l; k <= r; k ++) {
                register int xk = x[k], yk = 0;
                for (register int j = n - 1; j >= 0; j --) yk = (1ll * yk * xk + aa[j]) % P;
                y[k] = yk;
            }
        } else {
            int mid = l + r >> 1;
            mpe_solve(aa, n, x, y, i << 1, l, mid);
            mpe_solve(aa, n, x, y, i << 1 | 1, mid + 1, r);
        }
        if (aa != a) {
            delete[] aa;
        }
    }
    void mpe_clear(int i, int l, int r) {
        delete[] mpe_b[i];
        mpe_b[i] = NULL;
        if (l < r) {
            int mid = l + r >> 1;
            mpe_clear(i << 1, l, mid);
            mpe_clear(i << 1 | 1, mid + 1, r);
        }
    }
}

int main() {
    N = read_int();
    A = read_int();
    B = read_int();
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
    dfs_init(B, 0);
    for (int u = A; u; u = fath[u]) {
        c[++ M] = siz[u];
        siz[u] = 0;
    }
    ans_pub = 2;
    for (int i = 1; i <= N; i ++) {
        if (siz[i]) {
            ans_pub = 1ll * ans_pub * siz[i] % P;
        }
    }
    ans_pub = power_mod(ans_pub, P - 2);
    for (int i = 1; i <= N; i ++) {
        ans_pub = 1ll * ans_pub * i % P;
    }
    static int F[MAX_NTT];
    Poly::mpe_init(c, 1, 0, M);
    Poly::der(Poly::mpe_b[1], M + 2, F);
    Poly::mpe_solve(F, M + 1, c, ans_item, 1, 0, M);
    Poly::mpe_clear(1, 0, M);
    for (int k = 0; k <= M; k ++) {
        ans_item[k] = k & 1 ? ans_item[k] : P - ans_item[k];
        ans += power_mod(ans_item[k], P - 2);
        ans -= ans >= P ? P : 0;
    }
    ans = 1ll * ans * ans_pub % P;
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
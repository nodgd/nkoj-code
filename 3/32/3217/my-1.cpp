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

const int MAX_NTT = 1 << 18 | 5;
const int P = 998244353, g = 3;

int power_mod(int a, int b) {
    int c = 1;
    for (; b; a = 1ll * a * a % P, b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
    }
    return c;
}
int sqrt_mod(int a0) {
    if (a0 == 0 || a0 == 1) return a0;
    if (power_mod(a0, P - 1 >> 1) == P - 1) return -1;
    int w, a, b = 1, c = 1, d = 0, x, y;
    do {
        a = (rand() << 15 | rand()) % P; 
        w = (1ll * a * a - a0 + P) % P;
    } while (power_mod(w, P - 1 >> 1) != P - 1);
    for (int m = P + 1 >> 1; m; m >>= 1) {
        if (m & 1) {
            x = (1ll * c * a + 1ll * d * b % P * w) % P;
            y = (1ll * c * b + 1ll * a * d) % P;
            c = x, d = y;
        }
        x = (1ll * a * a + 1ll * b * b % P * w) % P;
        y = (1ll * a * b + 1ll * b * a) % P;
        a = x, b = y;
    }
    return min(c, P - c);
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
        for (int i = 0; i < nb; i ++) b[i] = 0;
        b[0] = power_mod(a[0], P - 2);
        for (int m = 1; m < nb; m <<= 1) {
            for (register int i = 0; i < m << 1; i ++) c[i] = a[i];
            ntt(c, m << 2, 1);
            ntt(b, m << 2, 1);
            for (register int i = 0; i < m << 2; i ++) b[i] = (2 + P - 1ll * b[i] * c[i] % P) * b[i] % P;
            ntt(b, m << 2, -1);
            for (register int i = m << 1; i < m << 2; i ++) b[i] = 0;
        }
        for (int i = 0; i < nb << 1; i ++) c[i] = 0;
    }
    void sqrt(const int a[], int na, int b[], int nb) {
        static int c[MAX_NTT], d[MAX_NTT];
        for (int i = 0; i < nb; i ++) b[i] = 0;
        b[0] = sqrt_mod(a[0]);
        for (int m = 1; m < nb; m <<= 1) {
            for (register int i = 0; i < m << 1; i ++) c[i] = a[i];
            ntt(c, m << 2, 1);
            inv(b, m, d, m << 1);
            ntt(d, m << 2, 1);
            ntt(b, m << 2, 1);
            for (register int i = 0, t = P + 1 >> 1; i < m << 2; i ++) b[i] = (b[i] + 1ll * c[i] * d[i] % P) * t % P;
            ntt(b, m << 2, -1);
            for (register int i = m << 1; i < m << 2; i ++) b[i] = 0;
        }
        for (register int i = 0; i < nb << 1; i ++) c[i] = 0;
        for (register int i = 0; i < nb << 1; i ++) d[i] = 0;
    }
    void div_mod(const int a[], int na, const int b[], int nb, int c[], int &nc, int d[], int &nd) {
        static int e[MAX_NTT], f[MAX_NTT], m;
        nc = na - nb + 1, nd = nb - 1;
        for (m = 1; m < nc; m <<= 1);
        for (register int i = 0; i < nb && i < m; i ++) e[i] = b[nb - 1 - i];
        for (register int i = nb; i < m; i ++) e[i] = 0;
        inv(e, nb, f, m);
        for (register int i = 0; i < na && i < m; i ++) e[i] = a[na - 1 - i];
        for (register int i = na; i < m; i ++) e[i] = 0;
        ntt(e, m << 1, 1);
        ntt(f, m << 1, 1);
        for (register int i = 0; i < m << 1; i ++) e[i] = 1ll * e[i] * f[i] % P;
        ntt(e, m << 1, -1);
        for (register int i = 0; i < nc; i ++) c[i] = e[nc - 1 - i];
        for (m = 1; m < na; m <<= 1);
        for (register int i = 0; i < nb; i ++) e[i] = b[i];
        for (register int i = nb; i < m; i ++) e[i] = 0;
        for (register int i = 0; i < nc; i ++) f[i] = c[i];
        for (register int i = nc; i < m; i ++) f[i] = 0;
        ntt(e, m, 1);
        ntt(f, m, 1);
        for (register int i = 0; i < m; i ++) e[i] = 1ll * e[i] * f[i] % P;
        ntt(e, m, -1);
        for (register int i = 0; i < nd; i ++) d[i] = a[i] - e[i], d[i] += d[i] < 0 ? P : 0;
        for (register int i = 0; i < m; i ++) e[i] = 0;
        for (register int i = 0; i < m; i ++) f[i] = 0;
    }
    void mpe_init(const int x[], int* b[], int i, int l, int r) {
        static int b0[MAX_NTT], b1[MAX_NTT], m;
        if (l == r) {
            b[i] = new int[2];
            b[i][0] = P - x[l];
            b[i][1] = 1;
        } else {
            int mid = l + r >> 1;
            mpe_init(x, b, i << 1, l, mid);
            mpe_init(x, b, i << 1 | 1, mid + 1, r);
            for (m = 1; m <= r - l + 1; m <<= 1);
            for (register int j = 0; j < mid - l + 2; j ++) b0[j] = b[i << 1][j];
            for (register int j = 0; j < r - mid + 1; j ++) b1[j] = b[i << 1 | 1][j];
            ntt(b0, m, 1);
            ntt(b1, m, 1);
            for (register int j = 0; j < m; j ++) b0[j] = 1ll * b0[j] * b1[j] % P;
            ntt(b0, m, -1);
            b[i] = new int[r - l + 2];
            for (register int j = 0; j < r - l + 2; j ++) b[i][j] = b0[j];
            for (register int j = 0; j < m; j ++) b0[j] = 0;
            for (register int j = 0; j < m; j ++) b1[j] = 0;
        }
    }
    void mpe_conq(const int a[], int na, const int x[], int y[], int nx, int*const b[], int i, int l, int r) {
        static int c[MAX_NTT];
        int nc = 0, nd = 0, *d = new int[r - l + 1];
        if (na < r - l + 2) {
            nd = na;
            for (register int i = 0; i < nd; i ++) d[i] = a[i];
        } else {
            int *dd = new int[r - l + 1];
            div_mod(a, na, b[i], r - l + 2, c, nc, dd, nd);
            for (register int j = 0; j < nc; j ++) c[j] = 0;
            d = dd;
        }
        if (r - l + 1 < 64) {
            for (register int k = l; k <= r; k ++) {
                register int xk = x[k], yk = 0;
                for (register int j = nd - 1; j >= 0; j --) yk = (1ll * yk * xk + d[j]) % P;
                y[k] = yk;
            }
        } else {
            int mid = l + r >> 1;
            mpe_conq(d, nd, x, y, nx, b, i << 1, l, mid);
            mpe_conq(d, nd, x, y, nx, b, i << 1 | 1, mid + 1, r);
        }
        delete[] d;
    }
    void mpe_clear(int *b[], int i, int l, int r) {
        delete[] b[i];
        b[i] = NULL;
        if (l < r) {
            int mid = l + r >> 1;
            mpe_clear(b, i << 1, l, mid);
            mpe_clear(b, i << 1 | 1, mid + 1, r);
        }
    }
    void mpe(const int a[], int na, const int x[], int y[], int nx) {
        static int* b[MAX_NTT];
        mpe_init(x, b, 1, 0, nx - 1);
        for (int j = 0; j < nx; j ++) y[j] = 0;
        mpe_conq(a, na, x, y, nx, b, 1, 0, nx - 1);
        mpe_clear(b, 1, 0, nx - 1);
    }
}

int main() {
    static int a[MAX_NTT], x[MAX_NTT], y[MAX_NTT];
    int na = 0, nx = 0;
    na = read_int() + 1;
    nx = read_int();
    for (register int i = 0; i < na; i ++) a[i] = read_int();
    for (register int i = 0; i < nx; i ++) x[i] = read_int();
    Poly::mpe(a, na, x, y, nx);
    for (register int i = 0; i < nx; i ++) printf("%d\n", y[i]);
    return 0;
}
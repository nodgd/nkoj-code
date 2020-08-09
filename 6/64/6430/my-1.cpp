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

const int MAX_NTT = 1 << 20 | 5;
const int P = 998244353, g = 3;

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
    void conq(const int a[], int b[], int l, int r) {
        if (l == r) {
            b[0] = 1, b[1] = P - a[l], b[1] -= b[1] >= P ? P : 0;
        } else {
            int mid = l + r >> 1;
            int* b0 = new int[mid - l + 2];
            conq(a, b0, l, mid);
            int* b1 = new int[r - mid + 1];
            conq(a, b1, mid + 1, r);
            mul(b0, mid - l + 2, b1, r - mid + 1, b);
            delete[] b0, b1;
        }
    }
}

int main() {
    static int T, N, a[MAX_NTT], b[MAX_NTT], c[MAX_NTT], n, ans;
    T = read_int();
    while (T --) {
        N = read_int();
        for (register int i = 1; i <= N; i ++) a[i] = read_int(), a[i] -= a[i] >= P ? P : 0;
        for (n = 1; n <= N; n <<= 1);
        Poly::conq(a, b, 1, N);
        Poly::inv(b, N + 1, c, n);
        Poly::der(b, N + 1, b);
        Poly::mul(b, N + 1, c, N + 1, a);
        ans = 0;
        for (register int i = 0, t; i < N; i ++) t = P - a[i], ans ^= t < P ? t : t - P;
        printf("%d\n", ans);
        for (register int i = 0; i < n; i ++) a[i] = 0;
        for (register int i = 0; i < n; i ++) b[i] = 0;
        for (register int i = 0; i < n; i ++) c[i] = 0;
    }
    return 0;
}
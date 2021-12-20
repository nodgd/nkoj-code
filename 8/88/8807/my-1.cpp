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

const int MAX_N = 1 << 20 | 5;
const int P = 998244353, G = 3;
typedef vector<int> Poly;

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}
int const* ntt_get_w(int m) {
    static int w_[MAX_N], *w[MAX_N], *wh = w_;
    if (!w[m]) {
        wh[0] = 1;
        if (m > 1) {
            int wm = power_mod(G, (P - 1) / (m << 1));
            int const* ww = ntt_get_w(m >> 1);
            for (int i = m - 2; i >= 0; i -= 2) {
                wh[i] = ww[i >> 1];
                wh[i + 1] = 1ll * wh[i] * wm % P;
            }
        }
        w[m] = wh, wh += m;
    }
    return w[m];
}
typedef vector<int> Poly;
void ntt(Poly &a, int n, int ty) {
    assert((int)a.size() >= n);
    for (int i = 0, j = 0; i < n; i ++) {
        if (i < j) swap(a[i], a[j]);
        for (int k = n >> 1; (j ^= k) < k; k >>= 1);
    }
    for (int m = 1; m < n; m <<= 1) {
        int const* w = ntt_get_w(m);
        for (int k = 0; k < n; k += m << 1) {
            for (register int i = k; i < k + m; i ++) {
                register int t0 = a[i], t1 = 1ll * a[i + m] * w[i - k] % P;
                a[i] = t0 + t1, a[i] -= a[i] >= P ? P : 0;
                a[i + m] = t0 - t1, a[i + m] += a[i + m] < 0 ? P : 0;
            }
        }
    }
    if (ty == 1) return;
    int t = power_mod(n, P - 2);
    for (int i = 0; i < n; i ++) a[i] = 1ll * a[i] * t % P;
    for (int i = 1; i < n - i; i ++) swap(a[i], a[n - i]);
}

int N, K, D, T, a[MAX_N];
int fac[MAX_N], ifac[MAX_N];
Poly b, f[MAX_N];
map<int, Poly> bt;
int bn, fn[MAX_N], fh[MAX_N], fe[MAX_N], ans;

int main() {
    /* init */
    N = read_int(), K = read_int(), D = read_int();
    fac[0] = 1;
    for (int i = 1; i <= N; i ++) fac[i] = 1ll * fac[i - 1] * i % P;
    ifac[N] = power_mod(fac[N], P - 2);
    for (int i = N; i >= 1; i --) ifac[i - 1] = 1ll * ifac[i] * i % P;
    auto get_comb = [] (int n, int k) {
        if (n < 0 || k < 0 || k > n) return 0ll;
        return 1ll * fac[n] * ifac[k] % P * ifac[n - k] % P;
    };
    for (int t = 0; t < K; t ++) {
        int n = N - (t + 1) * D, k = K - (t + 1);
        int ft = get_comb(n - (k - 1) * (D - 1), k);
        f[t] = Poly({0, ft});
        fn[t] = N - t * D, fh[t] = 1, fe[t] = 0;
    }
    b.resize(D, P - 1), b[0] = 0, bn = D - 1;

    /* conq ntt */
    auto expend = [] (int t) {
        Poly &f0 = f[t];
        int n0 = fn[t], h0 = fh[t];
        fe[t] = 1;
        f0.resize(n0 + 1, 0);
        for (int i = 1; i <= h0; i ++) f0[n0 - i + 1] = f0[i];
        for (int i = h0 + 1; i <= n0 - h0; i ++) f0[i] = f0[h0];
    };
    auto get_bt = [] (int n) -> const Poly& {
        if (!bt.count(n)) {
            Poly &b1 = bt[n] = b;
            if ((int)b1.size() < n) b1.resize(n, 0);
            ntt(b1, n, 1);
        }
        return bt[n];
    };
    for (int m = 1, n; m < K; m <<= 1) {
        for (int t = 0; t + m < K; t += m << 1) {
            int &n0 = fn[t], &h0 = fh[t], &n1 = fn[t + m], &h1 = fh[t + m];
            Poly &f0 = f[t], &f1 = f[t + m];

            /* f[t + m] = f[t + m] * b; */
            if (!fe[t + m] && n1 - 2 * (h1 - 1) >= bn) {
                for (n = 1; n <= h1 + 2 * bn; n <<= 1);
                f1.resize(h1 + bn, f1[h1]), f1.resize(n, 0);
                ntt(f1, n, 1);
                const Poly &b1 = get_bt(n);
                for (int i = 0; i < n; i ++) f1[i] = 1ll * f1[i] * b1[i] % P;
                ntt(f1, n, -1);
                h1 += bn, n1 += bn + 1, f1.resize(h1 + 1);
            } else {
                if (!fe[t + m]) expend(t + m);
                for (n = 1; n <= n1 + bn; n <<= 1);
                f1.resize(n, 0);
                ntt(f1, n, 1);
                const Poly &b1 = get_bt(n);
                for (int i = 0; i < n; i ++) f1[i] = 1ll * f1[i] * b1[i] % P;
                ntt(f1, n, -1);
                h1 += bn, n1 += bn + 1, f1.resize(n1 + 1);
            }

            /* f[t] += f[t + m]; */
            if (!fe[t + m]) {
                if (h0 < h1) f0.resize(h1 + 1, f0[h0]), h0 = h1;
                for (int i = 1; i <= h0; i ++) f0[i] += f1[i], f0[i] -= f0[i] >= P ? P : 0;
            } else {
                if (!fe[t]) expend(t);
                h0 = h0 < h1 ? h1 : h0;
                for (int i = 1; i <= n1; i ++) f0[i] += f1[i], f0[i] -= f0[i] >= P ? P : 0;
            }
            Poly().swap(f1), h1 = n1 = 0;
        }
        /* b = b * b; */
        if (m << 1 < K) {
            for (n = 1; n <= bn * 2; n <<= 1);
            if ((int)b.size() < n) b.resize(n, 0);
            ntt(b, n, 1);
            for (int i = 0; i < n; i ++) b[i] = 1ll * b[i] * b[i] % P;
            ntt(b, n, -1);
            bn <<= 1, b.resize(bn + 1);
            bt.clear();
        }
    }

    /* calcul ans */
    if (!fe[0]) expend(0);
    for (int i = 1; i <= N; i ++) {
        ans = (ans + 1ll * f[0][i] * read_int()) % P;
    }
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
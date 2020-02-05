#include <stdio.h>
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

typedef vector<int> Poly;
typedef long long i64;
typedef double f64;
typedef complex<f64> c64;

const int MAX_N = 1 << 19 | 5;
const f64 PI = 3.1415926535897932384626433832795;

int N, S, P;

inline int power_mod(int a, int b) {
    int c = 1;
    while (b) {
        if (b & 1) {
            c = 1ll * c * c % P;
        }
        a = 1ll * a * a % P;
        b >>= 1;
    }
    return c;
}

namespace PolyAlgo {
    void print(const Poly &a, const char* suffix) {
        int n = a.size();
        printf("[%d]{", n);
        for (int i = 0; i < n; i ++) {
            printf("%d,", a[i]);
        }
        printf("}%s", suffix);
    }

    inline int upto2(int n) {
        return 1 << 32 - __builtin_clz(n - 1);
    }

    const int* fft_get_rev(int n) {
        static int* rev[32];
        static int rev_[MAX_N << 1];
        static int* rev_head = rev_;
        int logn = __builtin_ctz(n);
        if (!rev[logn]) {
            for (int i = 0, j = 0; i < n; i ++) {
                rev_head[i] = j;
                for (int k = n >> 1; (j ^= k) < k; k >>= 1);
            }
            rev[logn] = rev_head;
            rev_head += n;
        }
        return rev[logn];
    }

    const c64* fft_get_root(int m) {
        static c64* w[32];
        static c64 w_[MAX_N];
        static c64* w_head = w_;
        int logm = __builtin_ctz(m);
        if (!w[logm]) {
            c64 w0 = exp(c64(0, PI / m));
            w_head[0] = 1;
            for (int i = 1; i < m; i ++) {
                w_head[i] = w_head[i - 1] * w0;
            }
            w[logm] = w_head;
            w_head += m;
        }
        return w[logm];
    }

    void fft_core(c64 a[], int n) {
        const int* rev = fft_get_rev(n);
        for (int i = 0; i < n; i ++) {
            if (i < rev[i]) {
                swap(a[i], a[rev[i]]);
            }
        }
        for (int m = 1; m < n; m <<= 1) {
            const c64* w = fft_get_root(m);
            for (int k = 0; k < n; k += m << 1) {
                for (int i = k; i < k + m; i ++) {
                    c64 t0 = a[i];
                    c64 t1 = a[i + m] * w[i - k];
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
            for (int i = 0; i < n; i ++) a[i] *= t;
        }
    }

    void multieq(Poly &a, const Poly &b) {
        static c64 aa[MAX_N], bb[MAX_N];
        int na = a.size();
        int nb = b.size();
        int n = upto2(na + nb - 1);
        for (int i = 0; i < na; i ++) aa[i] = a[i];
        for (int i = na; i < n; i ++) aa[i] = 0;
        for (int i = 0; i < nb; i ++) bb[i] = b[i];
        for (int i = nb; i < n; i ++) bb[i] = 0;
        fft(aa, n, 1);
        fft(bb, n, 1);
        for (int i = 0; i < n; i ++) aa[i] *= bb[i];
        fft(aa, n, -1);
        n = na + nb - 1;
        a.resize(n);
        for (int i = 0; i < n; i ++) a[i] = (i64) (aa[i].real() + 0.5) % P;
    }

    void multieq2(Poly &a, const Poly &b) {
        static c64 aa[MAX_N], bb[MAX_N], cc[MAX_N], dd[MAX_N];
        int na = a.size();
        int nb = b.size();
        int n = upto2(na + nb - 1);
        for (int i = 0; i < na; i ++) aa[i] = c64(a[i] & 32767, a[i] >> 15);
        for (int i = na; i < n; i ++) aa[i] = 0;
        for (int i = 0; i < nb; i ++) bb[i] = c64(b[i] & 32767, b[i] >> 15);
        for (int i = nb; i < n; i ++) bb[i] = 0;
        fft_core(aa, n);
        fft_core(bb, n);
        for (int i = 0; i < n; i ++) {
            int j = (n - 1) & (n - i);
            c64 ai = aa[i], aj = aa[j];
            cc[j] = c64(ai.real() + aj.real(), ai.imag() - aj.imag()) * bb[i];
            dd[j] = c64(aj.imag() + ai.imag(), aj.real() - ai.real()) * bb[i];
        }
        fft_core(cc, n);
        fft_core(dd, n);
        f64 tn = 0.5 / n;
        n = na + nb - 1;
        a.resize(n);
        for (int i = 0; i < n; i ++) {
            assert(log2(abs(cc[i].real() * tn)) < 63);
            assert(log2(abs(cc[i].imag() * tn)) < 63);
            assert(log2(abs(dd[i].real() * tn)) < 63);
            assert(log2(abs(dd[i].imag() * tn)) < 63);
            
            i64 c0 = cc[i].real() * tn + 0.5;
            i64 c1 = cc[i].imag() * tn + 0.5;
            i64 d0 = dd[i].real() * tn + 0.5;
            i64 d1 = dd[i].imag() * tn + 0.5;
            a[i] = (c0 + ((c1 + d0) % P << 15) + (d1 % P << 30)) % P;
        }
    }

    void deriv(Poly &a) {
        int n = a.size();
        for (int i = 1; i < n; i ++) a[i - 1] = 1ll * a[i] * i % P;
        a.resize(n - 1);
    }

    const int* get_multi_inv(int n) {
        static int inv[MAX_N];
        static int nn;
        if (nn < n) {
            inv[1] = 1;
            for (int i = max(2, nn + 1); i <= n; i ++) inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
            nn = n;
        }
        return inv;
    }

    void integ(Poly &a) {
        int n = a.size() + 1;
        a.push_back(0);
        const int* inv = get_multi_inv(n);
        for (int i = n; i >= 1; i --) a[i] = 1ll * a[i - 1] * inv[i] % P;
        a[0] = 0;
    }

    void inv(const Poly &a, Poly &b, int n) {
        static Poly a1, b1;
        if (n == 1) {
            b = Poly(1, power_mod(a[0], P - 2));
        } else {
            int m = n >> 1;
            inv(a, b, m);
            b1 = b;
            a1 = Poly(a.begin(), a.begin() + min(n, (int) a.size()));
            a1.resize(n);
            multieq2(b, a1);
            b.resize(n);
            for (int i = 0; i < n; i ++) b[i] = (P + (i ? 0 : 2) - b[i]) % P;
            multieq2(b, b1);
            b.resize(n);
        }
    }

    void ln(const Poly &a, Poly &b, int n) {
        static Poly a1;
        inv(a, a1, upto2(n));
        b = a;
        deriv(b);
        multieq2(b, a1);
        b.resize(n - 1);
        integ(b);
    }
}

int main() {
    static Poly f, lnf;
    N = read_int();
    P = read_int();
    f.resize(N + 1);
    f[0] = 1;
    for (int i = 1; i <= N; i ++) {
        f[i] = read_int();
    }
    PolyAlgo::ln(f, lnf, N + 1);
    for (int i = 1; i <= N; i ++) {
        lnf[i] = 1ll * i * lnf[i] % P;
    }
    for (int i = 1; i <= N; i ++) {
        int t = lnf[i];
        for (int j = i + i; j <= N; j += i) {
            lnf[j] -= t;
            lnf[j] += lnf[j] < 0 ? P : 0;
        }
    }
    const int* inv = PolyAlgo::get_multi_inv(N);
    for (int i = 1; i <= N; i ++) {
        lnf[i] = 1ll * inv[i] * lnf[i] % P;
        S += lnf[i] > 0;
    }
    printf("%d\n", S);
    for (int i = 1, k = 0; i <= N; i ++) {
        if (lnf[i] > 0) {
            if (k ++) {
                printf(" ");
            }
            printf("%d", i);
        }
    }
    printf("\n");
    return 0;
}
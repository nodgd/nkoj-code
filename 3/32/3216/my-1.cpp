#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef vector<int> BigInt, Poly;

const int P = 998244353;
const int g = 3;
const int MAX_N = 1 << 18 | 5;

inline int power_mod(int a, int b) {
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

namespace PolyAlgo {
    inline int get_log2(int n) {
        static int log2[MAX_N];
        static int m = 0;
        if (m < n) {
            log2[1] = 0;
            for (m = max(1, m); m < n; m <<= 1) {
                log2[m << 1] = log2[m] + 1;
            }
        }
        return log2[n];
    }

    inline int upto2(int n) {
        int m = 1;
        while (m < n) {
            m <<= 1;
        }
        return m;
    }

    const int* ntt_get_rev(int n) {
        static int rev_[MAX_N << 1];
        static int* rev[32];
        static int* rh = rev_;
        int logn = get_log2(n);
        if (!rev[logn]) {
            for (int i = 0, j = 0; i < n; i ++) {
                rh[i] = j;
                for (int k = n >> 1; (j ^= k) < k; k >>= 1);
            }
            rev[logn] = rh;
            rh += n;
        }
        return rev[logn];
    }

    const int* ntt_get_root(int m) {
        static int w_[MAX_N];
        static int* w[32];
        static int* wh = w_;
        int logm = get_log2(m);
        if (!w[logm]) {
            int w0 = power_mod(g, (P - 1 >> 1) / m);
            wh[0] = 1;
            for (int i = 1; i < m; i ++) {
                wh[i] = 1ll * wh[i - 1] * w0 % P;
            }
            w[logm] = wh;
            wh += m;
        }
        return w[logm];
    }

    void ntt_core(int a[], int n) {
        const int* rev = ntt_get_rev(n);
        for (int i = 0; i < n; i ++) {
            if (i < rev[i]) {
                swap(a[i], a[rev[i]]);
            }
        }
        for (int m = 1; m < n; m <<= 1) {
            const int* w = ntt_get_root(m);
            for (int k = 0; k < n; k += m << 1) {
                for (int i = k; i < k + m; i ++) {
                    register int t0 = a[i];
                    register int t1 = 1ll * a[i + m] * w[i - k] % P;
                    a[i] = t0 + t1 - (t0 + t1 >= P ? P : 0);
                    a[i + m] = t0 - t1 + (t0 - t1 < 0 ? P : 0);
                }
            }
        }
    }

    void ntt(int a[], int n, int ty) {
        ntt_core(a, n);
        if (ty == -1) {
            reverse(a + 1, a + n);
            int t = power_mod(n, P - 2);
            for (int i = 0; i < n; i ++) {
                a[i] = 1ll * a[i] * t % P;
            }
        }
    }

    void multi(const Poly &a, const Poly &b, Poly &c) {
        static int a1[MAX_N], b1[MAX_N];
        int na = a.size(), nb = b.size();
        if (na < 50 || nb < 50) {
            int n = na + nb - 1;
            for (int i = 0; i < n; i ++) {
                a1[i] = 0;
            }
            for (int i = 0; i < na; i ++) {
                for (int j = 0; j < nb; j ++) {
                    a1[i + j] = (a1[i + j] + 1ll * a[i] * b[j]) % P;
                }
            }
            c = Poly(a1, a1 + n);
        } else {
            int n = upto2(na + nb - 1);
            for (int i = 0; i < na; i ++) a1[i] = a[i];
            for (int i = na; i < n; i ++) a1[i] = 0;
            for (int i = 0; i < nb; i ++) b1[i] = b[i];
            for (int i = nb; i < n; i ++) b1[i] = 0;
            ntt(a1, n, 1);
            ntt(b1, n, 1);
            for (int i = 0; i < n; i ++) a1[i] = 1ll * a1[i] * b1[i] % P;
            ntt(a1, n, -1);
            n = na + nb - 1;
            c.resize(n);
            for (int i = 0; i < n; i ++) c[i] = a1[i];
        }
    }
}

namespace BigIntAlgo {
    void read(BigInt &a) {
        static char str[MAX_N];
        scanf("%s", str);
        int len = strlen(str);
        a.resize(len);
        for (int i = 0; i < len; i ++) {
            char ch = str[len - 1 - i];
            a[i] = ch <= '9' ? ch - '0' : ch - 'a' + 10;
        }
    }

    void write(const BigInt &a) {
        static char str[MAX_N];
        int n = a.size();
        for (int i = n - 1; i >= 0; i --) {
            str[n - 1 - i] = a[i] <= 9 ? a[i] + '0' : a[i] - 10 + 'a';
        }
        str[n] = 0;
        printf("%s\n", str);
    }

    void add(const BigInt &a, const BigInt &b, int q, BigInt &c) {
        int na = a.size(), nb = b.size();
        int n = max(na, nb);
        c.resize(n);
        int t = 0;
        for (int i = 0; i < n; i ++) {
            t += (i < na ? a[i] : 0) + (i < nb ? b[i] : 0);
            int u = t / q;
            c[i] = t - u * q;
            t = u;
        }
        while (t) {
            int u = t / q;
            c.push_back(t - u * q);
            t = u;
        }
    }

    void multi(const BigInt &a, const BigInt &b, int q, BigInt &c) {
        if (a.size() == 0 || b.size() == 0) {
            c.resize(0);
        } else {
            PolyAlgo::multi(a, b, c);
            int n = c.size();
            for (int i = 0; i + 1 < n; i ++) {
                int t = c[i] / q;
                c[i + 1] += t;
                c[i] -= t * q;
            }
            while (c[n - 1] >= q) {
                int t = c[n - 1] / q;
                c.push_back(t);
                c[n - 1] -= t * q;
                n ++;
            }
        }
    }

    void remove_prefix(BigInt &a) {
        int n = a.size();
        for (; n > 0 && a[n - 1] == 0; n --);
        a.resize(n);
    }

    void conversion_one(int a, BigInt &b, int q) {
        int x = a;
        while (x) {
            int y = x / q;
            b.push_back(x - y * q);
            x = y;
        }
    }

    const BigInt& conversion_get_power(int p, int n, int q) {
        static BigInt res[32];
        static int m;
        int logn = PolyAlgo::get_log2(n);
        if (!res[logn].size()) {
            if (m == 0) {
                conversion_one(p, res[0], q);
                m = 1;
            }
            for (; m <= logn; m ++) {
                multi(res[m - 1], res[m - 1], q, res[m]);
            }
        }
        return res[logn];
    }

    void conversion_core(const BigInt &a, int p, BigInt &b, int q, int n, int logn) {
        if (n == 1) {
            conversion_one(a[0], b, q);
        } else {
            int m = n >> 1;
            BigInt a0(a.begin(), a.begin() + m);
            BigInt a1(a.begin() + m, a.end());
            BigInt b0, b1;
            conversion_core(a0, p, b0, q, m, logn - 1);
            conversion_core(a1, p, b1, q, m, logn - 1);
            const BigInt &bp = conversion_get_power(p, m, q);
            multi(b1, bp, q, b1);
            add(b0, b1, q, b);
            remove_prefix(b);
        }
    }

    void conversion(BigInt &a, int p, BigInt &b, int q) {
        int na = a.size();
        int nb = (na + 1) / log(p) * log(q);
        int n = PolyAlgo::upto2(max(na, nb));
        a.resize(n);
        conversion_core(a, p, b, q, n, PolyAlgo::get_log2(n));
        fflush(stdout);
    }
}

int main() {
    static int p, q;
    static BigInt a, b;
    scanf("%d%d", &p, &q);
    BigIntAlgo::read(a);
    BigIntAlgo::conversion(a, p, b, q);
    BigIntAlgo::write(b);
    return 0;
}
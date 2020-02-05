#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int P = 998244353;
const int g = 3;
const int MAX_N = 1 << 20 | 5;

typedef vector<int> Poly;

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

namespace PolyNTT {
    inline int upto2(int n) {
        int m = 1;
        for (; m < n; m <<= 1);
        return m;
    }

    void print(const Poly &a, const char* suffix, int n = 0x7fffffff) {
        n = min(n, (int) a.size());
        printf("{");
        for (int i = 0; i < n; i ++) {
            printf("%d,", a[i] < P >> 1 ? a[i] : a[i] - P);
        }
        printf("}%s", suffix);
    }

    const int* get_ntt_rev(int n) {
        static int rev_[MAX_N << 1];
        static int* rev[32];
        static int* rev_head = rev_;
        int logn = __builtin_ctz(n);
        if (!rev[logn]) {
            for (int i = 0, j = 0; i < n; i ++) {
                rev_head[i] = j;
                for (int m = n >> 1; (j ^= m) < m; m >>= 1);
            }
            rev[logn] = rev_head;
            rev_head += n;
        }
        return rev[logn];
    }

    const int* get_ntt_w(int m) {
        static int w_[MAX_N];
        static int* w[32];
        static int* w_head = w_;
        int logm = __builtin_ctz(m);
        if (!w[logm]) {
            int w0 = power_mod(g, P - 1 >> logm + 1);
            w_head[0] = 1;
            for (int i = 1; i < m; i ++) {
                w_head[i] = 1ll * w_head[i - 1] * w0 % P;
            }
            w[logm] = w_head;
            w_head += m;
        }
        return w[logm];
    }

    void ntt_core(Poly &a, int n) {
        a.resize(n);
        const int* rev = get_ntt_rev(n);
        for (int i = 0; i < n; i ++) {
            if (i < rev[i]) {
                swap(a[i], a[rev[i]]);
            }
        }
        for (int m = 1; m < n; m <<= 1) {
            const int* w = get_ntt_w(m);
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

    void ntt(Poly &a, int n, int ty) {
        ntt_core(a, n);
        if (ty == -1) {
            reverse(a.begin() + 1, a.end());
            int inv_n = power_mod(n, P - 2);
            for (int i = 0; i < n; i ++) {
                a[i] = 1ll * a[i] * inv_n % P;
            }
        }
    }

    void add_eq(Poly &a, const Poly &b) {   //A += B
        a.resize(max(a.size(), b.size()));
        int bn = b.size();
        for (int i = 0; i < bn; i ++) {
            register int t = a[i] + b[i];
            a[i] = t - (t >= P ? P : 0);
        }
    }

    void sub_eq(Poly &a, const Poly &b) {   //A -= B
        a.resize(max(a.size(), b.size()));
        int bn = b.size();
        for (int i = 0; i < bn; i ++) {
            register int t = a[i] - b[i];
            a[i] = t + (t < 0 ? P : 0);
        }
    }

    void multi_eq(Poly &a, Poly &b) {   //A *= B
        int n = upto2(a.size() + b.size() - 1);
        a.resize(n);
        b.resize(n);
        ntt(a, n, 1);
        ntt(b, n, 1);
        for (int i = 0; i < n; i ++) {
            a[i] = 1ll * a[i] * b[i] % P;
        }
        ntt(a, n, -1);
    }

    void inv(const Poly &a, Poly &b, int n) {  //B = A^-1 mod x^n, 需要确保 n = 1 << k
        static Poly a1;
        if (n == 1) {
            b = Poly(1, power_mod(a[0], P - 2));
        } else {
            inv(a, b, n >> 1);
            ntt(b, n << 1, 1);
            a1 = Poly(a.begin(), a.begin() + min(n, (int) a.size()));
            ntt(a1, n << 1, 1);
            for (int i = 0; i < n << 1; i ++) {
                b[i] = (2 + P - 1ll * b[i] * a1[i] % P) * b[i] % P;
            }
            ntt(b, n << 1, -1);
            b.resize(n);
        }
    }

    void sqrt(const Poly &a, Poly &b, int n) {  //B = sqrt(A) mod x^n, 需要确保 n = 1 << k
        static Poly a1, b1;
        if (n == 1) {
            b = Poly(1, 1);
        } else {
            sqrt(a, b, n >> 1);
            inv(b, b1, n);
            ntt(b1, n << 1, 1);
            a1 = Poly(a.begin(), a.begin() + min(n, (int) a.size()));
            ntt(a1, n << 1, 1);
            for (int i = 0; i < n << 1; i ++) {
                b1[i] = 1ll * b1[i] * a1[i] % P;
            }
            ntt(b1, n << 1, -1);
            b.resize(n);
            for (int i = 0; i < n; i ++) {
                register int t = b[i] + b1[i];
                t = t & 1 ? t + P >> 1 : t >> 1;
                b[i] = t - (t >= P ? P : 0);
            }
        }
    }

    void deriv(Poly &a) {   //求导
        int n = a.size();
        for (int i = 1; i < n; i ++) {
            a[i - 1] = 1ll * a[i] * i % P;
        }
        a.resize(n - 1);
    }

    const int* get_multi_inv(int n) {
        static int inv[MAX_N];
        static int inv_n;
        if (inv_n < n) {
            inv[1] = 1;
            for (int i = max(inv_n, 2); i < n; i ++) {
                inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
            }
        }
        return inv;
    }

    void integ(Poly &a) {   //积分
        int n = a.size() + 1;
        a.resize(n);
        const int* inv = get_multi_inv(n);
        for (int i = n - 1; i >= 1; i --) {
            a[i] = 1ll * a[i - 1] * inv[i] % P;
        }
        a[0] = 0;
    }

    void ln(const Poly &a, Poly &b, int n) {    //B = ln(A) mod x^n, 需要确保 n = 1 << k
        static Poly a1;
        a1 = Poly(a.begin(), a.begin() + min((int) a.size(), n));
        deriv(a1);
        inv(a, b, n);
        multi_eq(b, a1);
        b.resize(n);
        integ(b);
        b.resize(n);
    }

    void exp(const Poly &a, Poly &b, int n) {   //B = exp(A) mod x^n, 需要确保 n = 1 << k
        static Poly b1;
        if (n == 1) {
            b = Poly(1, 1);
        } else {
            exp(a, b, n >> 1);
            ln(b, b1, n);
            for (int i = 0; i < n; i ++) {
                register int t = a[i] - b1[i];
                b1[i] = t + (t < 0 ? P : 0);
            }
            b1[0] = b1[0] + 1 == P ? 0 : b1[0] + 1;
            multi_eq(b, b1);
            b.resize(n);
        }
    }

    void power(const Poly &a, int k, Poly &b, int n) {  //B = A^k mod x^n
        static Poly a1, a2;
        int a0 = 0;
        for (; a0 < (int) a.size() && a[a0] == 0; a0 ++);
        int nn = upto2(n - a0 * k + 1);
        a1 = Poly(a.begin() + a0, a.end());
        ln(a1, a2, nn);
        for (int i = 0; i < nn; i ++) {
            a2[i] = 1ll * a2[i] * k % P;
        }
        exp(a2, a1, nn);
        b = Poly(a0 * k, 0);
        b.insert(b.begin() + a0 * k, a1.begin(), a1.begin() + n - a0 * k);
    }
}

namespace Gause {
    const int D = 2;
    const int L = 3;
    const int M = 12;
    const int MAX_M = 20;
    
    Poly a, b;
    int m[MAX_M][MAX_M], p[MAX_M];

    void gause() {
        for (int i = 0; i < M; i ++) {
            int k = i;
            for (; k < M && m[k][i] == 0; k ++);
            if (k >= M) {
                continue;
            }
            for (int j = i; j < M; j ++) {
                swap(m[i][j], m[k][j]);
            }
            int t = power_mod(m[i][i], P - 2);
            for (k = i + 1; k < M; k ++) {
                i64 tmp = 1ll * t * m[k][i] % P;
                for (int j = M - 1; j >= i; j --) {
                    m[k][j] = ((m[k][j] - m[i][j] * tmp) % P + P) % P;
                }
            }
        }
        for (int i = M - 1; i >= 0; i --) {
            if (m[i][i] == 0) {
                p[i] = 1;
            } else {
                p[i] = 1ll * power_mod(m[i][i], P - 2) * m[i][M] % P;
            }
            for (int k = i - 1; k >= 0; k --) {
                m[k][M] = (m[k][M] - 1ll * p[i] * m[k][i] % P + P) % P;
                m[k][i] = 0;
            }
        }
        for (int i = 0; i < M; i ++) {
            printf("p[%d]=%d\n", i, p[i] < P >> 1 ? p[i] : p[i] - P);
        }
    }

    void init(int K) {
        const int n = 32;
        const int *inv = PolyNTT::get_multi_inv(n);
        a = Poly({1, -1, -2});
        a.resize(n);
        for (int i = 2; i < n - 1; i ++) {
            a[i + 1] = (((i + i - 1ll) * a[i] + (i * 3 - 6ll) * a[i - 1])) % P * inv[i + 1] % P;
        }
        for (int i = 1; i < n; i ++) {
            register int t = ((i <= 1) - a[i] + P)  % P;
            t = t & 1 ? t + P >> 1 : t >> 1;
            a[i - 1] = t - (t >= P ? P : 0);
        }
        PolyNTT::power(a, K - 1, b, n);
        for (int i = 0; i < M; i ++) {
            i64 n = i + 6;
            m[i][0] = b[n];
            m[i][1] = b[n] * n % P;
            m[i][2] = b[n] * n * n % P;
            m[i][3] = b[n + 1];
            m[i][4] = b[n + 1] * (n + 1) % P;
            m[i][5] = b[n + 1] * (n + 1) * (n + 1) % P;
            m[i][6] = b[n + 2];
            m[i][7] = b[n + 2] * (n + 2) % P;
            m[i][8] = b[n + 2] * (n + 2) * (n + 2) % P;
            m[i][9] = b[n + 3];
            m[i][10] = b[n + 3] * (n + 3) % P;
            m[i][11] = b[n + 3] * (n + 3) * (n + 3) % P;
        }
        gause();
    }

    int solve(int N) {
        b.resize(N + 1);
        long long p00 = p[0], p01 = p[1], p02 = p[2];
        long long p10 = p[3], p11 = p[4], p12 = p[5];
        long long p20 = p[6], p21 = p[7], p22 = p[8];
        long long p30 = p[9], p31 = p[10], p32 = p[11];
        for (int i = M + M; i + 3 <= N; i ++) {
            long long q0 = (p02 *  i      % P *  i      + p01 *  i      + p00) % P;
            long long q1 = (p12 * (i + 1) % P * (i + 1) + p11 * (i + 1) + p10) % P;
            long long q2 = (p22 * (i + 2) % P * (i + 2) + p21 * (i + 2) + p20) % P;
            long long q3 = (p32 * (i + 3) % P * (i + 3) + p31 * (i + 3) + p30) % P;
            long long b012 = (q0 * b[i] + q1 * b[i + 1] + q2 * b[i + 2]) % P;
            b[i + 3] = b012 * power_mod(P - q3, P - 2) % P;
        }
        return b[N];
    }
}

int main() {
    static int N, K;
    scanf("%d%d", &N, &K);
    Gause::init(K);
    int ans = Gause::solve(N - K + 1);
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
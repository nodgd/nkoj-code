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

typedef long long i64;
const int MAX_N = 100000 + 5;
const int MAX_A = 1000000 + 5;
const int MAX_NTT = 1 << 19 | 5;
const int P = 998244353, g = 3;

int m[MAX_A], f[MAX_A][5];

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}
void init_f(int A) {
    for (int i = 1; i <= A; i ++) {
        if (!m[i]) f[i][0] = 1;
        for (int j = i + i; j <= A; j += i) {
            if ((j & i) == i) {
                m[j] = max(m[j], m[i] + 1);
                for (int k = 0; k <= m[i]; k ++) {
                    f[j][k + 1] += f[i][k];
                }
            }
        }
    }
    static int ifac[5];
    ifac[4] = power_mod(24, P - 2);
    for (int i = 4; i >= 1; i --) {
        ifac[i - 1] = 1ll * ifac[i] * i % P;
    }
    for (int i = 1; i <= A; i ++) {
        int *fi = f[i];
        for (int k = 0; k <= m[i]; k ++) {
            fi[k] = 1ll * fi[k] * ifac[k] % P;
        }
    }
}
void ntt(int a[], int n, int ty) {
    for (int i = 0, j = 0; i < n; i ++) {
        if (i < j) swap(a[i], a[j]);
        for (int k = n >> 1; (j ^= k) < k; k >>= 1);
    }
    static int w[MAX_NTT];
    w[0] = 1;
    for (int m = 1; m < n; m <<= 1) {
        int wm = power_mod(g, (P - 1) / (m << 1));
        for (int i = m - 2; i >= 0; i -= 2) {
            w[i] = w[i >> 1], w[i + 1] = 1ll * w[i] * wm % P;
        }
        for (int k = 0; k < n; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                int t0 = a[i], t1 = 1ll * a[i + m] * w[i - k] % P;
                a[i] = t0 + t1, a[i] -= a[i] >= P ? P : 0;
                a[i + m] = t0 - t1, a[i + m] += a[i + m] < 0 ? P : 0;
            }
        }
    }
    if (ty == 1) return;
    for (int i = 1; i < n - i; i ++) swap(a[i], a[n - i]);
    int t = power_mod(n, P - 2);
    for (int i = 0; i < n; i ++) a[i] = 1ll * a[i] * t % P;
}
void mul_eq(vector<int> &a, const vector<int> &b) {
    static int na, nb, n, aa[MAX_NTT], bb[MAX_NTT];
    na = a.size(), nb = b.size();
    if (na < 50 || nb < 50) {
        for (int i = 0; i < na; i ++) {
            for (int j = 0; j < nb; j ++) {
                aa[i + j] = (aa[i + j] + 1ll * a[i] * b[j]) % P;
            }
        }
        a.resize(na = na + nb - 1);
        for (int i = 0; i < na; i ++) a[i] = aa[i], aa[i] = 0;
    } else {
        for (n = 1; n < na + nb; n <<= 1);
        for (int i = 0; i < na; i ++) aa[i] = a[i];
        for (int i = 0; i < nb; i ++) bb[i] = b[i];
        ntt(aa, n, 1), ntt(bb, n, 1);
        for (int i = 0; i < n; i ++) aa[i] = 1ll * aa[i] * bb[i] % P;
        ntt(aa, n, -1);
        a.resize(na = na + nb - 1);
        for (int i = 0; i < na; i ++) a[i] = aa[i];
        for (int i = 0; i < n; i ++) aa[i] = bb[i] = 0;
    }
}
void solve_dp(int a[], int l, int r, vector<int> &g) {
    if (l == r) {
        g = m[a[l]] ? vector<int>(f[a[l]] + 1, f[a[l]] + m[a[l]] + 1) : vector<int>(1, 1);
    } else {
        vector<int> g1;
        solve_dp(a, l, l + r >> 1, g);
        solve_dp(a, l + r + 2 >> 1, r, g1);
        mul_eq(g, g1);
    }
}

int main() {
    static int N, A, a[MAX_N], fac[MAX_N << 2];
    N = read_int();
    for (int i = 1; i <= N; i ++) A = max(A, a[i] = read_int());
    init_f(A);
    vector<int> g;
    solve_dp(a, 1, N, g);
    int ans = 0, sm = 0;
    for (int i = 1; i <= N; i ++) sm += m[a[i]];
    for (int i = fac[0] = 1; i <= sm; i ++) fac[i] = 1ll * fac[i - 1] * i % P;
    for (int j = 0, sz = g.size(); j < sz; j ++) ans = (ans + 1ll * g[j] * fac[sm - sz + j + 1]) % P;
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
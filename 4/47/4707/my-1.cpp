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

const int MAX_N = 10000000 + 5;
const int MAX_M = 100000 + 5;
const int MAX_NTT = 1 << 18 | 5;
const int P = 1004535809, G = 3;

int N, M, S;
int inv[MAX_N], fac[MAX_N], ifac[MAX_N];
int w[MAX_M], f[MAX_M], g[MAX_M], ans;
int wa[MAX_NTT], wb[MAX_NTT];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}
void ntt(int a[], int n, int ty) {
    for (int i = 0, j = 0; i < n; i ++) {
        if (i < j) swap(a[i], a[j]);
        for (int k = n >> 1; (j ^= k) < k; k >>= 1);
    }
    static int w[MAX_NTT];
    w[0] = 1;
    for (int m = 1; m < n; m <<= 1) {
        int wm = power_mod(G, P - 1 + ty * (P - 1 >> 1) / m);
        for (int i = m - 2; i >= 0; i -= 2) {
            w[i] = w[i >> 1];
            w[i + 1] = 1ll * w[i] * wm % P;
        }
        for (register int k = 0; k < n; k += m << 1) {
            for (register int i = k; i < k + m; i ++) {
                register int t0 = a[i];
                register int t1 = 1ll * a[i + m] * w[i - k] % P;
                a[i] = t0 + t1;
                a[i] -= a[i] >= P ? P : 0;
                a[i + m] = t0 - t1;
                a[i + m] += a[i + m] < 0 ? P : 0;
            }
        }
    }
    if (ty == 1) return;
    int t = power_mod(n, P - 2);
    for (int i = 0; i < n; i ++) {
        a[i] = 1ll * a[i] * t % P;
    }
}

int main() {
    N = read_int();
    M = read_int();
    S = read_int();
    inv[1] = fac[0] = fac[1] = ifac[0] = ifac[1] = 1;
    for (int i = 2; i <= N || i <= M; i ++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
        fac[i] = 1ll * fac[i - 1] * i % P;
        ifac[i] = 1ll * ifac[i - 1] * inv[i] % P;
    }
    for (int i = 0, t = 1; i <= M && i * S <= N; i ++) {
        f[i] = 1ll * ifac[N - S * i] * t % P * power_mod(M - i, N - S * i) % P;
        t = 1ll * t * ifac[S] % P;
    }
    for (int i = 0; i <= M; i ++) {
        w[i] = read_int();
        wa[i] = 1ll * f[M - i] * ifac[i] % P;
        wa[i] = i & 1 ? wa[i] ? P - wa[i] : 0 : wa[i];
        wb[i] = ifac[i];
    }
    int n = 0;
    for (n = 1; n <= M + M; n <<= 1);
    ntt(wa, n, 1);
    ntt(wb, n, 1);
    for (int i = 0; i < n; i ++) {
        wa[i] = 1ll * wa[i] * wb[i] % P;
    }
    ntt(wa, n, -1);
    for (int i = 0; i <= M && i * S <= N; i ++) {
        ans = (ans + 1ll * (M - i & 1 ? P - wa[M - i] : wa[M - i]) * w[i] % P * ifac[i]) % P;
    }
    ans = 1ll * ans * fac[M] % P * fac[N] % P;
    printf("%d\n", ans);
    return 0;
}
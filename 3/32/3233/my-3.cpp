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

const int MAX_N = 1 << 21 | 5;
const int P = 998244353, g = 3;

int N, w[MAX_N];
int fac[MAX_N], ifac[MAX_N];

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
    static int w[MAX_N];
    w[0] = 1;
    for (int m = 1; m < n; m <<= 1) {
        register int wn = power_mod(g, P - 1 + ty * (P - 1) / (m << 1));
        for (register int i = m - 2; i >= 0; i -= 2) {
            w[i] = w[i >> 1];
            w[i + 1] = 1ll * w[i] * wn % P;
        }
        for (int k = 0; k < n; k += m << 1) {
            for (register int i = k; i < k + m; i ++) {
                register int t0 = a[i], t1 = 1ll * a[i + m] * w[i - k] % P;
                a[i] = t0 + t1, a[i] -= a[i] >= P ? P : 0;
                a[i + m] = t0 - t1, a[i + m] += a[i + m] < 0 ? P : 0;
            }
        }
    }
    if (ty == 1) return;
    register int t = power_mod(n, P - 2);
    for (register int i = 0; i < n; i ++) {
        a[i] = 1ll * a[i] * t % P;
    }
}

int main() {
    static int n, ans, a[MAX_N], b[MAX_N];
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        w[i] = read_int();
    }
    sort(w + 1, w + 1 + N);
    fac[0] = 1;
    for (int i = 1; i <= N; i ++) {
        fac[i] = 1ll * fac[i - 1] * i % P;
    }
    ifac[N] = power_mod(fac[N], P - 2);
    for (int i = N; i >= 1; i --) {
        ifac[i - 1] = 1ll * ifac[i] * i % P;
    }
    for (register int i = 0, t = 2; i < N; i ++) {
        a[i] = (t - 1ll) * ifac[i] % P;
        b[i] = i & 1 ? P - ifac[i] : ifac[i];
        t = 1ll * t * t % P;
    }
    for (n = 1; n < N + N - 1; n <<= 1);
    ntt(a, n, 1);
    ntt(b, n, 1);
    for (register int i = 0; i < n; i ++) {
        a[i] = 1ll * a[i] * b[i] % P;
    }
    ntt(a, n, -1);
    for (register int i = 1; i <= N; i ++) {
        b[i - 1] = 1ll * i * a[N - i] % P * fac[N - i] % P * ifac[i - 1] % P;
        a[N - i] = ifac[N - i];
    }
    for (register int i = N; i < n; i ++) {
        a[i] = b[i] = 0;
    }
    ntt(a, n, 1);
    ntt(b, n, 1);
    for (register int i = 0; i < n; i ++) {
        a[i] = 1ll * a[i] * b[i] % P;
    }
    ntt(a, n, -1);
    for (int i = 1; i <= N; i ++) {
        ans = (ans + 1ll * w[i] * fac[i - 1] % P * a[i - 1]) % P;
    }
    printf("%d\n", ans);
    return 0;
}
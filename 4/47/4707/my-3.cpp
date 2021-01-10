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

int N, M, S, ans;
int ifac[MAX_N];
int wa[MAX_NTT], wb[MAX_NTT], wc[MAX_M];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}
const int* ntt_get_w(int m) {
    static int w_[MAX_NTT], *wh = w_;
    static int* w[MAX_NTT];
    if (!w[m]) {
        wh[0] = 1;
        if (m >= 2) {
            const int* ww = ntt_get_w(m >> 1);
            int wm = power_mod(G, (P - 1 >> 1) / m);
            for (int i = m - 2; i >= 0; i -= 2) {
                wh[i] = ww[i >> 1];
                wh[i + 1] = 1ll * wh[i] * wm % P;
            }
        }
        w[m] = wh, wh += m;
    }
    return w[m];
}
void ntt(int a[], int n, int ty) {
    for (int i = 0, j = 0; i < n; i ++) {
        if (i < j) swap(a[i], a[j]);
        for (int k = n >> 1; (j ^= k) < k; k >>= 1);
    }
    static int w[MAX_NTT];
    for (int m = 1; m < n; m <<= 1) {
        const int* w = ntt_get_w(m);
        for (register int k = 0; k < n; k += m << 1) {
            for (register int i = k; i < k + m; i ++) {
                register int t0 = a[i];
                register int t1 = 1ll * a[i + m] * w[i - k] % P;
                a[i] = t0 + t1 - (t0 + t1 >= P ? P : 0);
                a[i + m] = t0 - t1 + (t0 - t1 < 0 ? P : 0);
            }
        }
    }
    if (ty == 1) return;
    for (int i = 1; i < n >> 1; i ++) {
        swap(a[i], a[n - i]);
    }
    int t = power_mod(n, P - 2);
    for (int i = 0; i < n; i ++) {
        a[i] = 1ll * a[i] * t % P;
    }
}

int main() {
    N = read_int();
    M = read_int();
    S = read_int();
    int n = max(N, M), m = min(M, N / S);
    ifac[n] = 1;
    for (register int i = 1; i <= n; i ++) {
        ifac[n] = 1ll * ifac[n] * i % P;
    }
    ifac[n] = power_mod(ifac[n], P - 2);
    for (register int i = n; i >= 1; i --) {
        ifac[i - 1] = 1ll * ifac[i] * i % P;
    }
    for (register int i = 0; i <= m; i ++) {
        wa[i] = 1ll * read_int() * ifac[i] % P;
        wb[i] = i & 1 ? P - ifac[i] : ifac[i];
        wc[i] = 1ll * ifac[N - i * S] * ifac[M - i] % P * power_mod(ifac[S], i) % P * power_mod(M - i, N - i * S) % P;
    }
    for (n = 1; n <= m + m; n <<= 1);
    ntt(wa, n, 1);
    ntt(wb, n, 1);
    for (register int i = 0; i < n; i ++) {
        wa[i] = 1ll * wa[i] * wb[i] % P;
    }
    ntt(wa, n, -1);
    for (register int i = 0; i <= m; i ++) {
        ans = (ans + 1ll * wc[i] * wa[i]) % P;
    }
    n = 1ll * ifac[N] * ifac[M] % P;
    ans = 1ll * ans * power_mod(n, P - 2) % P;
    printf("%d\n", ans);
    return 0;
}
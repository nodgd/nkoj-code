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

char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_int(int x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}

const int MAX_N = 500000 + 5;
const int P = 998244353;

int N, leaf, D, R;
int fac[MAX_N], ifac[MAX_N], inv[MAX_N], deg[MAX_N];
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int n, s[MAX_N], g1[MAX_N], h1[MAX_N];

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}
void dp1(int u, int fa) {
    for (int j = elast[u]; j; j = enext[j]) {
        if (ey[j] != fa) dp1(ey[j], u);
    }
    n = 0;
    for (int j = elast[u]; j; j = enext[j]) {
        if (ey[j] != fa) s[++ n] = ey[j];
    }
    h1[u] = n == 1 && h1[s[1]] ? h1[s[1]] + 1 : !n;
    g1[u] = fac[n];
    for (int j = 1, v; v = s[j], j <= n; j ++) {
        g1[u] = 1ll * g1[u] * (h1[v] ? h1[v] : g1[v]) % P;
    }
}
int main() {
    N = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
        deg[x] ++, deg[y] ++;
    }
    for (int u = 1; u <= N; u ++) {
        leaf += deg[u] == 1;
        D = max(D, deg[u]);
    }
    for (R = 1; R <= N && deg[R] > 1; R ++);
    for (int i = fac[0] = 1; i <= N; i ++) fac[i] = 1ll * fac[i - 1] * i % P;
    ifac[N] = power_mod(fac[N], P - 2);
    for (int i = N; i >= 1; i --) ifac[i - 1] = 1ll * ifac[i] * i % P;
    for (int i = 1; i <= N; i ++) inv[i] = 1ll * ifac[i] * fac[i - 1] % P;
    if (N == 1) {
        printf("1 1\n");
    } else if (D <= 2) {
        dp1(R, 0);
        for (int u = 1; u <= N; u ++) {
            int F = leaf - (deg[u] == 1);
            int G = deg[u] == 1 ? N : (h1[u] - 1ll << 1) * (N - h1[u]) % P;
            write_int(F), write_char(' ');
            write_int(G), write_char('\n');
        }
    } else {
        for (int u = 1; u <= N; u ++) {
            dp1(u, 0);
            int F = leaf - (deg[u] == 1), G = g1[u];
            write_int(F), write_char(' ');
            write_int(G), write_char('\n');
        }
    }
    write_flush();
    return 0;
}
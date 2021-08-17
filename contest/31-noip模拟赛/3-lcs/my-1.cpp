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

int N, leaf, R, D;
int fac[MAX_N], ifac[MAX_N], inv[MAX_N], deg[MAX_N];
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int n, s[MAX_N], g1[MAX_N], g1i[MAX_N], g2[MAX_N], h1[MAX_N], h2[MAX_N];

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}
void init_fac() {
    for (int i = fac[0] = 1; i <= N; i ++) fac[i] = 1ll * fac[i - 1] * i % P;
    ifac[N] = power_mod(fac[N], P - 2);
    for (int i = N; i >= 1; i --) ifac[i - 1] = 1ll * ifac[i] * i % P;
    for (int i = 1; i <= N; i ++) inv[i] = 1ll * ifac[i] * fac[i - 1] % P;
}
void dp1(int u, int fa) {
    int n = deg[u] - (fa != 0);
    h1[u] = 1;
    g1[u] = fac[n];
    g1i[u] = ifac[n];
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dp1(v, u);
            h1[u] = n == 1 && h1[v] ? h1[v] + 1 : 0;
            g1[u] = 1ll * g1[u] * (h1[v] ? h1[v] : g1[v]) % P;
            g1i[u] = 1ll * g1i[u] * (h1[v] ? inv[h1[v]] : g1i[v]) % P;
        }
    }
}
void dp2(int u, int fa) {
    int n = deg[u] - (fa != 0);
    int t = 1ll * g1[u] * (h2[u] ? h2[u] : g2[u]) % P;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            if (!fa) {
                h2[v] = g2[v] = 1;
            } else if (n == 1) {
                h2[v] = h2[u] ? h2[u] + 1 : 0;
                g2[v] = h2[u] ? h2[u] + 1 : g2[u];
            } else {
                g2[v] = 1ll * t * (h1[v] ? inv[h1[v]] : g1i[v]) % P;
            }
            dp2(v, u);
        }
    }
}
int main() {
    N = read_int();
    init_fac();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        deg[x] ++, deg[y] ++;
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    for (int u = 1; u <= N; u ++) {
        leaf += deg[u] == 1;
        D = max(D, deg[u]);
    }
    for (R = 1; R <= N && deg[R] > 1; R ++);
    dp1(R, 0);
    if (N == 1) {
        printf("1 1\n");
    } else if (D <= 2) {
        for (int u = 1; u <= N; u ++) {
            int F = leaf - (deg[u] == 1);
            int G = deg[u] == 1 ? N : (h1[u] - 1ll << 1) * (N - h1[u]) % P;
            write_int(F), write_char(' ');
            write_int(G), write_char('\n');
        }
    } else {
        g2[R] = 1, dp2(R, 0);
        for (int u = 1; u <= N; u ++) {
            int F = leaf - (deg[u] == 1);
            int G = 1ll * g1[u] * deg[u] % P * g2[u] % P;
            write_int(F), write_char(' ');
            write_int(G), write_char('\n');
        }
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
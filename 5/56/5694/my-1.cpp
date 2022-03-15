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
const int MAX_N = 300000 + 5;
const int P = 998244353;

int N, Q, C, D;
i64 d[MAX_N], f[MAX_N], g[MAX_N];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}
int main() {
    N = read_int(), C = read_int(), D = read_int();
    C %= P - 1, D %= P - 1, D = (P - 1 - D) % (P - 1);
    C += D, C -= C >= P ? P - 1 : 0;
    for (int i = 1; i <= N; i ++) {
        f[i] = power_mod(i, C);
        d[i] = power_mod(i, D);
    }
    for (int i = 1; i <= N; i ++) {
        f[i] = (f[i] % P + P) % P;
        for (int j = i + i; j <= N; j += i) {
            f[j] -= f[i];
        }
    }
    for (int i = 1; i <= N; i ++) {
        f[i] = power_mod(f[i], P - 2);
    }
    for (Q = read_int() ; Q --; ) {
        for (int i = 1; i <= N; i ++) {
            g[i] = 1ll * read_int() * d[i] % P;
        }
        for (int i = 1; i <= N; i ++) {
            g[i] = (g[i] % P + P) % P;
            for (int j = i + i; j <= N; j += i) {
                g[j] -= g[i];
            }
        }
        int ok = 1;
        for (int i = 1; i <= N && ok; i ++) {
            ok &= !g[i] || f[i];
            g[i] = 1ll * g[i] * f[i] % P;
        }
        if (!ok) {
            printf("-1\n");
            continue;
        }
        for (int i = N; i >= 1; i --) {
            for (int j = i + i; j <= N; j += i) {
                g[i] -= g[j];
            }
            g[i] = (g[i] % P + P) % P;
        }
        for (int i = 1; i <= N; i ++) {
            g[i] = 1ll * g[i] * d[i] % P;
            printf("%lld%c", g[i], i < N ? ' ' : '\n');
        }
    }
    return 0;
}
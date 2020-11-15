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

const int MAX_N = 1000000 + 5;
const int MAX_M = 5000 + 4;
const int P = 1000000007;

int N, M, X, Y, x[MAX_N], y[MAX_N];
int inv[MAX_M << 1], fac[MAX_M << 1], ifac[MAX_M << 1];
int f[MAX_M][MAX_M], ans;

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        x[i] = read_int();
        y[i] = read_int();
        X = max(X, x[i]);
        Y = max(Y, y[i]);
    }
    for (int i = 1; i <= N; i ++) {
        f[X - x[i]][Y - y[i]] ++;
    }
    for (int j = 1; j <= Y + Y; j ++) {
        f[0][j] += f[0][j - 1], f[0][j] -= f[0][j] >= P ? P : 0;
    }
    for (int i = 1; i <= X + X; i ++) {
        int *f1 = f[i], *f2 = f[i - 1];
        f1[0] += f2[0], f1[0] -= f1[0] >= P ? P : 0;
        for (int j = 1; j <= Y + Y; j ++) {
            f1[j] += f1[j - 1], f1[j] -= f1[j] >= P ? P : 0;
            f1[j] += f2[j], f1[j] -= f1[j] >= P ? P : 0;
        }
    }
    inv[1] = fac[0] = fac[1] = ifac[0] = ifac[1] = 1;
    for (int i = 2, n = X + Y << 1; i <= n; i ++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
        fac[i] = 1ll * fac[i - 1] * i % P;
        ifac[i] = 1ll * ifac[i - 1] * inv[i] % P;
    }
    for (int i = 1; i <= N; i ++) {
        ans += f[X + x[i]][Y + y[i]], ans -= ans >= P ? P : 0;
    }
    for (int i = 1; i <= N; i ++) {
        int c = 1ll * fac[x[i] + y[i] << 1] * ifac[x[i] << 1] % P * ifac[y[i] << 1] % P;
        ans -= c, ans += ans < 0 ? P : 0;
    }
    ans = 1ll * ans * inv[2] % P;
    printf("%d\n", ans);
    return 0;
}
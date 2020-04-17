#pragma GCC optimize(3)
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

const int MAX_N = 2000 + 5;

int N, M;
int x[MAX_N][MAX_N], y[MAX_N][MAX_N];

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            x[i][j] = read_int() + x[i - 1][j];
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            y[j][i] = read_int() + y[j - 1][i];
        }
    }
    while (M --) {
        int a = read_int();
        int b = read_int();
        int c = read_int();
        int d = read_int();
        (a > c ? swap(a, c), a : a) --;
        (b > d ? swap(b, d), b : b) --;
        i64 ans = 0;
        register const int* const xa = x[a];
        register const int* const xc = x[c];
        register const int* const yb = y[b];
        register const int* const yd = y[d];
        for (register int i = 1; i <= N; i ++) {
            ans += 1ll * (xc[i] - xa[i]) * (yd[i] - yb[i]);
        }
        printf("%lld\n", ans);
    }
    return 0;
}
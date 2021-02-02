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

const int MAX_N = 1 << 20 | 5;
const int P = 998244353;

int N, M, p[MAX_N];
int f[MAX_N];
long long g[MAX_N];

int main() {
    N = read_int();
    M = read_int();
    for (int i = p[0] = 1; i <= N; i ++) {
        int a = read_int(), b = read_int();
        f[a] ++;
        g[a] += b;
        g[a] -= g[a] >= P ? P : 0;
        p[i] = p[i - 1] << 1;
        p[i] -= p[i] >= P ? P : 0;
    }
    N = 1 << M;
    for (int m = 1; m < N; m <<= 1) {
        for (int k = 0; k < N; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                f[i] += f[i + m];
                g[i] += g[i + m];
            }
        }
    }
    for (int i = 0; i < N; i ++) {
        if (f[i]) {
            g[i] = 1ll * g[i] % P * p[f[i] - 1] % P;
        }
    }
    for (int m = 1; m < N; m <<= 1) {
        for (int k = 0; k < N; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                g[i] -= g[i + m];
            }
        }
    }
    for (int i = 0; i < N; i ++) {
        g[i] = (g[i] + 1ll * P * P) % P;
        write_int(g[i]), write_char('\n');
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
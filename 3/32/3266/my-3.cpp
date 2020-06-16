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

const int MAX_N = 1 << 17 | 5;
const int P = 1000000007;

int main() {
    static int N, n;
    static int a[MAX_N], b[MAX_N];
    N = read_int();
    for (register int i = 0; i < N; i ++) a[i] = read_int();
    for (n = 1; n < N; n <<= 1);
    for (register int m = 1; m < n; m <<= 1) b[m] = P - (n >> 1), b[0] += n >> 1;
    for (int m = 1; m < n; m <<= 1) {
        for (register int k = 0; k < n; k += m << 1) {
            for (register int i = k; i < k + m; i ++) {
                register int t0 = a[i], t1 = a[i + m];
                a[i] = t0 + t1 - (t0 + t1 >= P ? P : 0);
                a[i + m] = t0 - t1 + (t0 - t1 < 0 ? P : 0);
            }
        }
    }
    for (register int i = 0; i < n; i ++) a[i] = 1ll * a[i] * b[i] % P;
    for (int m = 1; m < n; m <<= 1) {
        for (register int k = 0; k < n; k += m << 1) {
            for (register int i = k; i < k + m; i ++) {
                register int t0 = a[i], t1 = a[i + m];
                a[i] = t0 + t1 - (t0 + t1 >= P ? P : 0);
                a[i + m] = t0 - t1 + (t0 - t1 < 0 ? P : 0);
            }
        }
    }
    register int x = 1, y = P + 1 >> 1;
    for (register int m = 1; m < n; m <<= 1) x = 1ll * x * y % P;
    for (register int i = 0; i < n; i ++) a[i] = 1ll * a[i] * x % P;
    for (register int i = 0; i < N; i ++) write_int(a[i]), write_char(i + 1 < N ? ' ' : '\n');
    write_flush();
    return 0;
}

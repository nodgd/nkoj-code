#include <cstdio>
#pragma GCC optimize("Ofast,no-stack-protector,unroll-loops,fast-math")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4.1,sse4.2,avx,popcnt,tune=native")
#include <immintrin.h>
#include <emmintrin.h>
#include <algorithm>
#include <ctime>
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

typedef unsigned int u32;
const int MAX_N = 200000 + 5;

int N, Q;
u32 a[MAX_N];

int main() {
    N = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1; i <= Q; i ++) {
        int o = read_int();
        int l = read_int();
        int r = read_int();
        u32 *p = a + l, *q = a + r + 1;
        int m = q - p >> 3;
        if (o == 1) {
            u32 x = read_int();
            for (; m --; p += 8) {
                p[0] += x;
                p[1] += x;
                p[2] += x;
                p[3] += x;
                p[4] += x;
                p[5] += x;
                p[6] += x;
                p[7] += x;
            }
            for (; p != q; p ++) {
                p[0] += x;
            }
        } else {
            u32 y[8] = {1, 1, 1, 1, 1, 1, 1, 1};
            for (; m --; p += 8) {
                y[0] *= p[0];
                y[1] *= p[1];
                y[2] *= p[2];
                y[3] *= p[3];
                y[4] *= p[4];
                y[5] *= p[5];
                y[6] *= p[6];
                y[7] *= p[7];
            }
            y[0] *= y[1];
            y[0] *= y[2];
            y[0] *= y[3];
            y[0] *= y[4];
            y[0] *= y[5];
            y[0] *= y[6];
            y[0] *= y[7];
            for (; p != q; p ++) {
                y[0] *= p[0];
            }
            y[0] = y[0] & 0xfffff;
            write_int(y[0]), write_char('\n');
        }
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
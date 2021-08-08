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

const int MAX_N = 2000000 + 5;

int N, Q;
int a[MAX_N], c[MAX_N];

namespace sub1 {
    void main() {
        for (; Q --; ) {
            int l = read_int(), r = read_int();
            int p = r;
            for (int i = l; i <= r; i ++) c[a[i]] ++;
            for (; p >= l && c[a[p]] > 1; p --) c[a[p]] --;
            int res = p - l + 1;
            for (int i = l; i <= r; i ++) {
                for (; p < r && c[a[i]] == 1; p ++) c[a[p + 1]] ++;
                if (c[a[i]] == 1) break;
                c[a[i]] --, res = min(res, p - i);
            }
            for (int i = l; i <= r; i ++) c[a[i]] = 0;
            write_int(res), write_char('\n');
        }
        write_flush();
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    Q = read_int();
    if (N <= 5000 && Q <= 5000) {
        sub1::main();
    } else {

    }
    return 0;
}
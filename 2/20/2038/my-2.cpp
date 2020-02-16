#include <stdio.h>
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

const int MAX_N = 1000 + 5;
const int MAX_V = 502000 + 5;

int n, m;
int he[MAX_N], ne[MAX_V];

int main() {
    scanf("%d", &n);
    for (int x = 1, t0 = 0; ; x ++) {
        t0 += x + x > (t0 + 1) * (t0 + 1);
        bool ok = false;
        for (int t = t0; t * t > x; t --) {
            int y = t * t - x;
            if (!ne[y]) {
                ne[y] = x;
                ok = true;
                break;
            }
        }
        if (!ok) {
            if (m == n) {
                write_int(x - 1);
                write_char('\n');
                break;
            }
            he[++ m] = x;
        }
    }
    for (int i = 1; i <= m; i ++) {
        for (int x = he[i]; x; x = ne[x]) {
            write_int(x);
            write_char(' ');
        }
        write_int(0);
        write_char('\n');
    }
    write_flush();
    return 0;
}
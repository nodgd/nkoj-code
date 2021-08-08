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
inline void write_string(const char* s) {
    for (; *s; write_char(*s ++));
}

const int MAX_N = 1000000 + 5;

int N, a[MAX_N], p[MAX_N], b[MAX_N];

int main() {
    N = read_int();
    for (int i = 1; i <= N << 1; i ++) {
        a[i] = read_int();
        p[a[i] + N] = i;
    }
    for (int i = 1; i <= N << 1; i ++) {
        if (b[i]) continue;
        b[i] = a[i];
        for (int j = i, k; ; j = k) {
            k = p[-b[j] + N];
            j = j & 1 ? j + 1 : j - 1;
            b[j] = a[k], b[k] = a[j];
            if (j == k) break;
        }
    }
    write_string("Yes\n");
    for (int i = 1; i <= N << 1; i ++) {
        write_int(b[i]), write_char(i < N << 1 ? ' ' : '\n');
    }
    return 0;
}
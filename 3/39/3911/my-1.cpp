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

const int MAX_N = 1000000 + 5;

int N;
int a[MAX_N], b[MAX_N], bp[MAX_N];

void solve(int i, int l, int r) {
    if (l > r) return;
    int j = bp[a[i]];
    solve(i + 1, l, j - 1);
    solve(i + 1 + j - l, j + 1, r);
    write_int(a[i]), write_char(' ');
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        if (!(1 <= a[i] && a[i] <= N)) {
            printf("i=%d, a[i]=%d\n", i, a[i]);
            return 0;
        }
    }
    for (int i = 1; i <= N; i ++) {
        b[i] = read_int();
        assert(1 <= b[i] && b[i] <= N && !bp[b[i]]);
        bp[b[i]] = i;
    }
    solve(1, 1, N);
    write_char('\n');
    write_flush();
    return 0;
}
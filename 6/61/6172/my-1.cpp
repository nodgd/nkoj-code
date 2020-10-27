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

const int MAX_N = 500000 + 5;

int N, M, O;
int Y, yr[MAX_N], bc[MAX_N], ans[MAX_N];
struct Operation {
    int x, y, k;
    inline bool operator < (const Operation &o) const {
        return x < o.x || x == o.x && k < o.k;
    }
} o[MAX_N * 5];

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        o[i].x = read_int();
        o[i].y = read_int();
        yr[i] = o[i].y;
    }
    sort(yr + 1, yr + 1 + N);
    Y = unique(yr + 1, yr + 1 + N) - yr - 1;
    O = N;
    for (int i = 1; i <= M; i ++) {
        int x1 = read_int() - 1;
        int y1 = read_int() - 1;
        int x2 = read_int();
        int y2 = read_int();
        y1 = upper_bound(yr + 1, yr + 1 + Y, y1) - yr - 1;
        y2 = upper_bound(yr + 1, yr + 1 + Y, y2) - yr - 1;
        o[++ O] = (Operation) {x2, y2, i << 1 | 1};
        o[++ O] = (Operation) {x1, y2, i << 1};
        o[++ O] = (Operation) {x2, y1, i << 1};
        o[++ O] = (Operation) {x1, y1, i << 1 | 1};
    }
    sort(o + 1, o + 1 + O);
    for (int i = 1; i <= O; i ++) {
        if (o[i].k) {
            int res = 0;
            for (int j = o[i].y; j >= 1; j -= j & -j) {
                res += bc[j];
            }
            ans[o[i].k >> 1] += o[i].k & 1 ? res : -res;
        } else {
            int y = lower_bound(yr + 1, yr + 1 + Y, o[i].y) - yr;
            for (int j = y; j <= Y; j += j & -j) {
                bc[j] ++;
            }
        }
    }
    for (int i = 1; i <= M; i ++) {
        write_int(ans[i]), write_char('\n');
    }
    write_flush();
    return 0;
}
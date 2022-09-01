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

typedef long long i64;
const int MAX_2N = 1 << 20 | 5;

int N;
int w[20], p[MAX_2N];
int a[MAX_2N][20];
i64 d[MAX_2N], d0;

inline i64 get_dis(int u[], int v[]) {
    register i64 s = 0, t;
    for (register int i = 0; i < N; i ++) {
        t = u[i] - v[i], s += t * t;
    }
    return s;
}

int main() {
    N = read_int();
    for (int i = 0; i < 1 << N; i ++) {
        for (int j = 0; j < N; j ++) {
            a[i][j] = read_int();
        }
    }
    d0 = 1e18;
    for (int i = 1; i < 1 << N; i ++) {
        d[i] = get_dis(a[i], a[0]);
        d0 = d0 > d[i] ? d[i] : d0;
    }
    for (int i = 1, j = 0; i < 1 << N; i ++) {
        if (d[i] == d0) w[j ++] = i;
    }
    for (int j = 0; j < N; j ++) {
        for (int i = 1; i < 1 << N; i ++) {
            if (d[i] > get_dis(a[i], a[w[j]])) {
                p[i] |= 1 << j;
            }
        }
    }
    for (int i = 0; i < 1 << N; i ++) {
        write_int(p[i]), write_char(i + 1 < 1 << N ? ' ' : '\n');
    }
    write_flush();
    return 0;
}
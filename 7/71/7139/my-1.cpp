#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_i64() {
    i64 x = 0;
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
inline void write_i64(i64 x) {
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

int N, M;
i64 K, f[MAX_N];
int ey[MAX_N], ez[MAX_N], enext[MAX_N], elast[MAX_N];

int main() {
    N = read_i64();
    M = read_i64();
    K = read_i64();
    for (int i = 1; i <= M; i ++) {
        int x = read_i64() - 1;
        ey[i] = read_i64();
        ez[i] = read_i64();
        enext[i] = elast[x];
        elast[x] = i;
    }
    for (int i = 0; i < N; i ++) {
        f[i + 1] = max(f[i + 1], f[i]);
        for (int j = elast[i]; j; j = enext[j]) {
            f[ey[j]] = max(f[ey[j]], f[i] + ez[j]);
        }
    }
    if (f[N] > K) {
        printf("-1\n");
        return 0;
    }
    write_i64(f[N]), write_char('\n');
    for (int i = 1; i <= N; i ++) {
        write_i64(f[i] - f[i - 1]), write_char(i < N ? ' ' : '\n');
    }
    write_flush();
    return 0;
}
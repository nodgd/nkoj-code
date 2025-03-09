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

const int MAX_N = 500000 + 5;

int N, a[MAX_N], b[MAX_N], p[MAX_N];
char g[MAX_N << 1];

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        p[i] = i;
    }
    for (int i = 1; i <= N; i ++) {
        b[i] = read_int();
    }
    sort(p + 1, p + 1 + N, [&] (int i, int j) {
        return a[i] > a[j];
    });
    long long da = 0, db = 0;
    for (int i = 1; i <= N; i ++) {
        int j = p[i];
        if (da >= 0) {
            da -= a[j];
            db -= b[j];
            g[j - 1 << 1] = '1';
        } else {
            da += a[j];
            db += b[j];
            g[j - 1 << 1] = '0';
        }
    }
    for (int i = 1; i < N; i ++) {
        g[i * 2 - 1] = ' ';
    }
    if (db > 0) {
        for (int i = 0; i < N; i ++) {
            g[i << 1] ^= 1;
        }
    }
    printf("%s\n", g);
    return 0;
}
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

const int MAX_N = 1 << 20 | 5;

int n, N, Q;
char rc[MAX_N];

int main() {
    n = read_int();
    N = 1 << n;
    Q = read_int();
    while (Q --) {
        int op = read_int();
        if (op == 1) {
            int l = read_int();
            int r = read_int() + 1;
            printf("l=%d, r=%d\n", l, r);
            for (register int j = r; j < N; j += j & -j) rc[j] ^= 1;
            for (register int j = l; j < N; j += j & -j) rc[j] ^= 1;
        } else {
            int x = read_int() - 1 + N, y = 1;
            for (int i = n; i >= 1; i --) {
                int d = x >> i - 1 & 1, xi = x >> i;
                for (register int j = xi; j >= 1; j -= j & -j) d ^= rc[j];
                y = y << 1 | d;
                printf("x=%d, xi=%d, d=%d, y=%d\n", x, xi, d, y);
            }
            printf("%d\n", y - N + 1);
        }
    }
    return 0;
}
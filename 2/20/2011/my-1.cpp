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

int f_[1 << 17 | 1 << 5];
int *f[16], *fh = f_;
int N, M, d;

int main() {
    for (int j = 0; j < 16; j ++) {
        f[j] = fh + 1;
        fh += (1 << j + 1) + 2;
    }
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        int x = read_int();
        for (int j = 0; j < 16; j ++) {
            f[j][x & (1 << j + 1) - 1] ++;
        }
    }
    for (int j = 0; j < 16; j ++) {
        for (int x = 0; x < 1 << j + 1; x ++) {
            f[j][x] += f[j][x - 1];
        }
    }
    for (int i = 1; i <= M; i ++) {
        char op = read_char();
        while (op < 'A') {
            op = read_char();
        }
        if (op == 'C') {
            d += read_int();
        } else {
            int j = read_int(), res = 0;
            int l = (1 << j) - 1 - d & (1 << j + 1) - 1;
            int r = (1 << j + 1) - 1 - d & (1 << j + 1) - 1;
            if (l <= r) {
                res = f[j][r] - f[j][l];
            } else {
                res = f[j][r] + N - f[j][l];
            }
            printf("%d\n", res);
        }
    }
    return 0;
}
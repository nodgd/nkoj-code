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

const int MAX_N = 100000 + 5;
const int MAX_A = 1 << 20 | 5;

int N, M, A;
char f[MAX_A];

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        int x = read_int();
        A = max(A, x);
        f[x] = 1;
    }
    A = 32 - __builtin_clz(A);
    for (int x = (1 << A) - 1; x > 0; x --) {
        if (f[x]) {
            for (int i = 0; i < A; i ++) {
                if (x >> i & 1) {
                    f[x ^ 1 << i] |= 1;
                }
            }
        }
    }
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        printf(f[x] ? "yes\n" : "no\n");
    }
    return 0;
}
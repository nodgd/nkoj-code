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

typedef unsigned long long u64;

const int MAX_N = 100000 + 5;
const int MAX_A = 1 << 14 | 5;

int N, M, A;
u64 f[MAX_A];

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        int x = read_int();
        A = max(A, x);
        f[x >> 6] |= 1ull << (x & 63);
    }
    A = max(6, 32 - __builtin_clz(A));
    for (int x = (1 << A - 6) - 1; x >= 0; x --) {
        u64 &fx = f[x];
        for (int y = 63; y >= 0; y --) {
            if (fx >> y & 1) {
                for (int i = 0; i < 6; i ++) {
                    if (y >> i & 1) {
                        fx |= 1ull << (y ^ 1 << i);
                    }
                }
            }
        }
        for (int i = 0; i < A - 6; i ++) {
            if (x >> i & 1) {
                f[x ^ 1 << i] |= fx;
            }
        }
    }
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        x = f[x >> 6] >> (x & 63) & 1;
        printf(x ? "yes\n" : "no\n");
    }
    return 0;
}
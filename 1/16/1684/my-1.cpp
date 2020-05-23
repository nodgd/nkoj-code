#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_int64() {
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

i64 N, Q, B, b[75];

int main() {
    N = read_int64();
    Q = read_int64();
    B = 0;
    for (int i = 1; i <= N; i ++) {
        i64 a = read_int64();
        for (int j = 1; j <= B; j ++) {
            a = min(a, a ^ b[j]);
        }
        if (a) {
            b[++ B] = a;
        }
    }
    for (int i = 1; i <= Q; i ++) {
        i64 x = read_int64();
        i64 y = x;
        for (int j = 1; j <= B; j ++) {
            x = max(x, x ^ b[j]);
            y = min(y, y ^ b[j]);
        }
        printf("%lld %lld\n", x, y);
    }
    return 0;
}
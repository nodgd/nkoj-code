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

typedef long long i64;
const i64 INF64 = 1e18;

int N, S;
i64 sx, x[3], f[2][8];

inline void umin(i64 &a, i64 b) {
    a = a > b ? b : a;
}

int main() {
    N = read_int();
    for (int i = 0; i < 2; i ++) {
        for (int s = 0; s < 8; s ++) {
            f[i][s] = INF64;
        }
    }
    f[0][0] = 0;
    for (int i = 1; i <= N; i ++) {
        x[0] = read_int(), x[1] = read_int(), x[2] = read_int();
        sx = x[0] + x[1] + x[2];
        S |= (x[0] ? 1 : 0) | (x[1] ? 2 : 0) | (x[2] ? 4 : 0);
        for (int s = 0; s < 8; s ++) {
            for (int j = 0; j < 3; j ++) {
                umin(f[i & 1][s | 1 << j], f[~i & 1][s] + sx - x[j]);
            }
            f[~i & 1][s] = INF64;
        }
    }
    printf("%lld\n", f[N & 1][S]);
    return 0;
}
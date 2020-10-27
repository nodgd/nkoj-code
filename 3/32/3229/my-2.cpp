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

const int M = 16;
const int B = 9;
const int B1 = (1 << M - B) - 1;
const int B2 = (1 << B) - 1;
const i64 INF64 = 1e18;

int N, bc[1 << 10 | 5];
i64 mf[B1 + 5][B2 + 5], ans;

inline void update_max(i64 &x, i64 y) {
    x = x < y ? y : x;
}

int main() {
    for (int x = 1; x <= B2; x ++) {
        bc[x] = bc[x >> 1] + (x & 1);
    }
    for (int x = 0; x <= B1; x ++) {
        for (int y = 0; y <= B2; y ++) {
            mf[x][y] = -INF64;
        }
    }
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        int a = read_int();
        int x = a >> B, y = a & B2;
        i64 v = 0;
        for (int z = 0; z <= B2; z ++) {
            update_max(v, mf[x][z] + (y ^ z) + bc[y ^ z]);
        }
        for (int z = 0; z <= B1; z ++) {
            update_max(mf[z][y], v + ((x ^ z) << B) + bc[x ^ z]);
        }
        ans = ans < v ? v : ans;
    }
    printf("%lld\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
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

int main() {
    int N = read_int();
    long long a = N * (N + 1ll) >> 1;
    long long b = N * (N + 1ll) * (N << 1 | 1) / 6;
    for (int i = 3; i <= N; i ++) {
        int x = read_int();
        a -= x;
        b -= 1ll * x * x;
    }
    b = sqrt(b * 2 - a * a) + 0.5;
    printf("%lld %lld\n", a - b >> 1, a + b >> 1);
    return 0;
}
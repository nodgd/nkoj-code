#include <stdio.h>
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

//二分慢速乘
i64 multi_mod(i64 a, i64 b, i64 p) {
    i64 c = 0;
    while (b) {
        if (b & 1) {
            c = (c + a) % p;
        }
        a = (a + a) % p;
        b >>= 1;
    }
    return c;
}

//二分快速幂
i64 power_mod(i64 a, i64 b, i64 p) {
    i64 c = 1;
    while (b) {
        if (b & 1) {
            c = multi_mod(c, a, p);
        }
        a = multi_mod(a, a, p);
        b >>= 1;
    }
    return c;
}

i64 exgcd(i64 a, i64 b, i64 &x, i64 &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    } else {
        i64 d = exgcd(b, a % b, y, x);
        y -= a / b * x;
        return d;
    }
}

int main() {
    i64 N, M, L, x, y;
    scanf("%lld%lld%lld", &N, &M, &L);
    M = power_mod(2, M, N + 1);
    exgcd(M, N + 1, x, y);
    x = (x + N + 1) % (N + 1);
    y = multi_mod(x, L, N + 1);
    printf("%lld\n", y);
    return 0;
}
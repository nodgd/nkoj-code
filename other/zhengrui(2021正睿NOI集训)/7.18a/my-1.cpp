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
const int MAX_N = 100000 + 5;
const int P = 998244353;

int N;
struct Point {
    int x, y;
} p[MAX_N];

namespace sub1 {
    void main() {
        for (int i = 1; i <= N; i ++) {
            long long res = 1;
            for (int j = 1; j <= N; j ++) {
                if (i != j) {
                    int d = (1ll * (p[i].x - p[j].x) * (p[i].x - p[j].x) + 1ll * (p[i].y - p[j].y) * (p[i].y - p[j].y)) % P;
                    res = res * d % P;
                }
            }
            printf("%lld\n", res);
        }
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        p[i].x = read_int();
        p[i].y = read_int();
    }
    if (N <= 2000) {
        sub1::main();
    } else {

    }
    return 0;
}
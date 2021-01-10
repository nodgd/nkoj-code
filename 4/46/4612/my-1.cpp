#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
typedef double f64;
inline f64 read_f64() {
    f64 x = 0;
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
    if (ch == '.') {
        f64 y = 0.1;
        for (ch = read_char(); ch >= '0' && ch <= '9'; ch = read_char(), y *= 0.1) {
            x += y * (ch - '0');
        }
    }
    return flag ? -x : x;
}

const int MAX_2N = 1 << 20 | 5;

int N;
char sgn[MAX_2N];
f64 ans, p[MAX_2N];

int main() {
    N = read_f64();
    for (int i = 0; i < 1 << N; i ++) {
        p[i] = read_f64();
    }
    for (register int m = 1; m < 1 << N; m <<= 1) {
        for (register int k = 0; k < 1 << N; k += m << 1) {
            for (register int i = k; i < k + m; i ++) {
                p[i + m] += p[i];
            }
        }
    }
    sgn[0] = -1;
    for (int i = 1, s = (1 << N) - 1; i < 1 << N; i ++) {
        sgn[i] = -sgn[i & i - 1];
        ans += sgn[i] / (1 - p[s - i]);
    }
    if (ans < 1e9) {
        printf("%.20lf\n", ans);
    } else {
        printf("-1\n");
    }
    return 0;
}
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

const int MAX_N = 16 + 5;
const int MAX_2N = 1 << 16 | 5;

int N, K, a[MAX_N];
i64 f[MAX_2N][MAX_N], ans;

int main() {
    N = read_int();
    K = read_int();
    for (int i = 0; i < N; i ++) {
        a[i] = read_int();
    }
    for (int S = 1; S < 1 << N; S ++) {
        for (int i = 0; i < N; i ++) {
            if (S >> i & 1) {
                if (S == 1 << i) {
                    f[S][i] = 1;
                } else {
                    for (int j = 0; j < N; j ++) {
                        if (i != j && (S >> j & 1) && abs(a[i] - a[j]) > K) {
                            f[S][i] += f[S ^ 1 << i][j];
                        }
                    }
                }
            }
        }
    }
    for (int i = 0, S = (1 << N) - 1; i < N; i ++) {
        ans += f[S][i];
    }
    printf("%lld\n", ans);
    return 0;
}
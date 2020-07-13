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
const int MAX_M = 23 + 5;
const int MAX_2M = 1 << 23 | 5;
const int INF32 = 1e9;

int N, M, K;
int a[MAX_N], ca[MAX_M][MAX_M];
int f[MAX_2M];

int main() {
    N = read_int();
    M = read_int();
    K = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int() - 1;
    }
    for (int i = 1; i < N; i ++) {
        if (a[i] != a[i + 1]) {
            ca[a[i]][a[i + 1]] ++;
        }
    }
    for (int S = 1; S < 1 << M; S ++) {
        f[S] = INF32;
    }
    for (int S = 0; S < 1 << M; S ++) {
        int cnt = __builtin_popcount(S);
        int tf = f[S];
        // printf("f[%d]=%d\n", S, f[S]);
        for (int i = 0; i < M; i ++) {
            if (S >> i & 1) {
                for (int j = 0; j < M; j ++) {
                    if (~S >> j & 1) {
                        tf += ca[i][j];
                    }
                }
            }
        }
        for (int i = 0; i < M; i ++) {
            if (~S >> i & 1) {
                int c0 = 0, c1 = 0;
                for (int j = 0; j < M; j ++) {
                    if (S >> j & 1) {
                        c0 += ca[i][j];
                    } else {
                        c1 += ca[j][i];
                    }
                }
                f[S | 1 << i] = min(f[S | 1 << i], tf + (c1 + c0) * K * (cnt + 1));
            }
        }
    }
    printf("%d\n", f[(1 << M) - 1]);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
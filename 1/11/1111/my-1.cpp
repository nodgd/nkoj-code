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

const int MAX_N = 100 + 5;
const int INF32 = 999999999;

int M, N, K;
int w[MAX_N][MAX_N];
int f[MAX_N][MAX_N];

int main() {
    M = read_int();
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        int l = read_int();
        int r = read_int();
        int v = read_int();
        for (int j = 1; j <= l; j ++) {
            for (int k = r; k <= M; k ++) {
                w[j][k] += v;
            }
        }
    }
    K = read_int();
    f[0][0] = 0;
    for (int i = 1; i <= K; i ++) {
        for (int j = 1; j <= M; j ++) {
            f[i][j] = -INF32;
            for (int k = i - 1; k < j; k ++) {
                f[i][j] = max(f[i][j], f[i - 1][k] + w[k + 1][j]);
            }
        }
    }
    printf("%d\n", f[K][M]);
    return 0;
}
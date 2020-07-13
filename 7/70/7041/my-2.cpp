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

int N, M, K, M0, U0;
int a[MAX_N], ca[MAX_M][MAX_M];
typedef int IntG[1 << 12 | 5][MAX_M];
IntG gl0, gl1, gr0, gr1;
int ga[MAX_M];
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
            ga[a[i + 1]] ++;
        }
    }
    M0 = M + 1 >> 1;
    U0 = (1 << M0) - 1;
    for (int S = 0; S < 1 << M0; S ++) {
        for (int i = 0; i < M; i ++) {
            if (~S >> i & 1) {
                for (int j = 0; j < M0; j ++) {
                    if (S >> j & 1) {
                        gl0[S][i] += ca[i][j];
                        gr0[S][i] += ca[j][i];
                    }
                }
            }
        }
    }
    for (int S = 0; S < 1 << M - M0; S ++) {
        for (int i = 0; i < M; i ++) {
            if (~(S << M0) >> i & 1) {
                for (int j = M0; j < M; j ++) {
                    if ((S << M0) >> j & 1) {
                        gl1[S][i] += ca[i][j];
                        gr1[S][i] += ca[j][i];
                    }
                }
            }
        }
    }
    for (int S = 1; S < 1 << M; S ++) {
        f[S] = INF32;
    }
    for (int S = 0; S < 1 << M; S ++) {
        int tf = f[S], gt[MAX_M];
        for (int i = 0; i < M; i ++) {
            if (~S >> i & 1) {
                int t = gr0[S & U0][i] + gr1[S >> M0][i];
                tf += t;
                gt[i] = gl0[S & U0][i] + gl1[S >> M0][i] + ga[i] - t;
            }
        }
        int kcnt = K * (1 + __builtin_popcount(S));
        for (int i = 0; i < M; i ++) {
            if (~S >> i & 1) {
                f[S | 1 << i] = min(f[S | 1 << i], tf + gt[i] * kcnt);
            }
        }
    }
    printf("%d\n", f[(1 << M) - 1]);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
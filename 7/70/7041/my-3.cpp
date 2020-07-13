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
const int M0 = 12;
const int U0 = (1 << 12) - 1;

int N, M, K;
int a[MAX_N], ca[MAX_M][MAX_M];
typedef int IntG[U0 + 5][MAX_M];
IntG go0, go1, gi0, gi1;
int go[MAX_M], gi[MAX_M];
int fc[U0 + 5], f[MAX_2M];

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
            go[a[i]] ++;
            gi[a[i + 1]] ++;
        }
    }
    for (int S = 1; S < 1 << M0; S ++) {
        fc[S] = fc[S >> 1] + (S & 1);
    }
    for (int S = 0; S < 1 << M0; S ++) {
        for (int i = 0; i < M; i ++) {
            if (~S >> i & 1) {
                for (int j = 0; j < M0; j ++) {
                    if (S >> j & 1) {
                        go0[S][i] += ca[i][j];
                        gi0[S][i] += ca[j][i];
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
                        go1[S][i] += ca[i][j];
                        gi1[S][i] += ca[j][i];
                    }
                }
            }
        }
    }
    for (register int S = 1; S < 1 << M; S ++) {
        f[S] = INF32;
    }
    for (register int S = 0; S < 1 << M; S ++) {
        register int fS = f[S];
        register int cnt = 1 + fc[S & U0] + fc[S >> M0];
        register int* go0S = go0[S & U0];
        register int* go1S = go1[S >> M0];
        register int* gi0S = gi0[S & U0];
        register int* gi1S = gi1[S >> M0];
        for (register int i = 0; i < M; i ++) {
            f[S | 1 << i] = min(f[S | 1 << i], fS + cnt * (K * gi[i] - go[i] + (1 + K) * (*go0S + *go1S) + (1 - K) * (*gi0S + *gi1S)));
            ++ go0S, ++ go1S, ++ gi0S, ++ gi1S;
        }
    }
    printf("%d\n", f[(1 << M) - 1]);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
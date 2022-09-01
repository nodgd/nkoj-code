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

const int MAX_N = 500 + 5;

mt19937 Rand(0x9701);
int T, N, M, K;
int a[MAX_N][MAX_N], b[MAX_N][MAX_N], c[MAX_N][MAX_N];
int f[MAX_N], g1[MAX_N], g2[MAX_N];

int main() {
    for (T = read_int(); T --; ) {
        N = read_int(), M = read_int(), K = read_int();
        for (int i = 0; i < N; i ++) {
            for (int j = 0; j < M; j ++) {
                a[i][j] = read_int();
            }
        }
        for (int i = 0; i < M; i ++) {
            for (int j = 0; j < K; j ++) {
                b[i][j] = read_int();
            }
        }
        for (int i = 0; i < N; i ++) {
            for (int j = 0; j < K; j ++) {
                c[i][j] = read_int();
            }
        }

        for (int i = 0; i < K; i ++) {
            f[i] = Rand();
        }
        for (int i = 0; i < M; i ++) {
            g1[i] = 0;
            for (int j = 0; j < K; j ++) {
                g1[i] += b[i][j] * f[j];
            }
        }
        for (int i = 0; i < N; i ++) {
            g2[i] = 0;
            for (int j = 0; j < M; j ++) {
                g2[i] += a[i][j] * g1[j];
            }
        }
        for (int i = 0; i < N; i ++) {
            g1[i] = 0;
            for (int j = 0; j < K; j ++) {
                g1[i] += c[i][j] * f[j];
            }
        }

        int ok = 1;
        for (int i = 0; i < N; i ++) {
            ok &= g1[i] == g2[i];;
        }
        printf(ok ? "YES\n" : "NO\n");
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
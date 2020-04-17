#include <bits/stdc++.h>

using namespace std;

const int MAX_K = 5;
const int MAX_L = 5 * (30 + 1);
const int P = 998244353;

int K, N, M, L;
int a[MAX_K][MAX_K];

struct Matrix {
    int x[MAX_L][MAX_L];
    void operator *= (const Matrix &b) {
        static __int128_t y[MAX_L][MAX_L];
        for (int i = 0; i < L; i ++) {
            for (int k = 0; k < L; k ++) {
                long long xik = x[i][k];
                for (int j = 0; j < L; j ++) {
                    y[i][j] += xik * b.x[k][j];
                }
            }
        }
        for (int i = 0; i < L; i ++) {
            for (int j = 0; j < L; j ++) {
                x[i][j] = y[i][j] % P;
                y[i][j] = 0;
            }
        }
    }
    void power(int b) {
        static Matrix c;
        memset(c.x, 0, sizeof(c.x));
        for (int i = 0; i < L; i ++) {
            c.x[i][i] = 1;
        }
        while (b) {
            if (b & 1) {
                c *= *this;
            }
            *this *= *this;
            b >>= 1;
        }
        *this = c;
    }
};

Matrix B1, C;

int main() {
    scanf("%d%d%d", &K, &N, &M);
    for (int i = 0; i < K; i ++) {
        for (int j = 0; j < K; j ++) {
            scanf("%d", &a[i][j]);
        }
    }
    L = K * (N + 1);
    for (int p = 0; p <= N; p ++) {
        for (int i = 0; i < K; i ++) {
            for (int j = 0; j < K; j ++) {
                B1.x[p * K + i][j] = a[i][j];
            }
        }
    }
    for (int p = 0; p <= N; p ++) {
        for (int i = 0; i < K; i ++) {
            for (int j = 0; j < K; j ++) {
                C.x[p * K + i][j] = a[i][j];
            }
        }
        for (int q = 1; q <= p; q ++) {
            for (int i = 0; i < K; i ++) {
                C.x[p * K + i][q * K + i] = 1;
            }
        }
    }
    C.power(M);
    C *= B1;
    for (int i = 0; i < K; i ++) {
        for (int j = 0; j < K; j ++) {
            int x = (C.x[N * K + i][j] - C.x[i][j] + P) % P;
            printf("%d%c", x, j + 1 < K ? ' ' : '\n');
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
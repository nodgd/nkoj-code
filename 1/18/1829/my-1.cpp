#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int P = 7777777;
const int MAX_K = 10;

int N, K;
struct Matrix {
    int x[MAX_K][MAX_K];
    void operator *= (const Matrix &m) {
        static i64 y[MAX_K][MAX_K];
        for (int i = 0; i < K; i ++) {
            for (int j = 0; j < K; j ++) {
                y[i][j] = 0;
                for (int k = 0; k < K; k ++) {
                    y[i][j] += 1ll * x[i][k] * m.x[k][j];
                }
            }
        }
        for (int i = 0; i < K; i ++) {
            for (int j = 0; j < K; j ++) {
                x[i][j] = y[i][j] % P;
            }
        }
    }
    void power(int b) {
        Matrix c;
        memset(c.x, 0, sizeof(c.x));
        for (int i = 0; i < K; i ++) {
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

int main() {
    scanf("%d%d", &K, &N);
    Matrix a;
    memset(a.x, 0, sizeof(a.x));
    for (int i = 0; i < K; i ++) {
        a.x[0][i] = 1;
        a.x[i][i ? i - 1 : 0] = 1;
    }
    if (N <= K) {
        printf("%d\n", (1 << N - 1) % P);
    } else {
        a.power(N - K);
        int ans = 0;
        for (int j = 0; j < K; j ++) {
            ans = (ans + (1ll << K - 1 - j) * a.x[0][j]) % P;
        }
        printf("%d\n", ans);
    }
    return 0;
}
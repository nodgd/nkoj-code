#include <bits/stdc++.h>

using namespace std;

const int MAX_L = 5;
const int P = 998244353;

int L;

struct Matrix {
    int x[MAX_L][MAX_L];
    void operator *= (const Matrix &b) {
        static int y[MAX_L][MAX_L];
        for (int i = 0; i < L; i ++) {
            for (int k = 0; k < L; k ++) {
                for (int j = 0; j < L; j ++) {
                    y[i][j] = (y[i][j] + 1ll * x[i][k] * b.x[k][j]) % P;
                }
            }
        }
        for (int i = 0; i < L; i ++) {
            for (int j = 0; j < L; j ++) {
                x[i][j] = y[i][j];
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
    bool is_zero() {
        for (int i = 0; i < L; i ++) {
            for (int j = 0; j < L; j ++) {
                if (x[i][j]) {
                    return false;
                }
            }
        }
        return true;
    }
};

Matrix A, B;

int main() {
    srand(time(0));
    freopen("data/data8.in", "w", stdout);
    for (int i = 0; i < 1e9; i += rand());
    int K = 5;
    int N = 30;
    int M = 1 << 30;
    M = (rand() << 15 | rand()) % (M / 4) + M / 4 * 3;
    printf("%d %d %d\n", K, N, M);
    L = K;
    for (int k = 1; k <= 10000; k ++) {
        int i, j;
        do {
            i = rand() % K;
            j = rand() % K;
        } while (A.x[i][j]);
        B = A;
        int x = (rand() << 15 | rand()) % P;
        B.x[i][j] = x;
        B.power(K);
        if (B.is_zero()) {
            A.x[i][j] = x;
        }
    }
    for (int i = 0; i < K; i ++) {
        for (int j = 0; j < K; j ++) {
            A.x[i][j] = (rand() << 15 | rand()) % P;
            printf("%d%c", A.x[i][j], j + 1 < K ? ' ' : '\n');
        }
    }
    return 0;
}
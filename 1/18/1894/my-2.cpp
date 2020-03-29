#include <bits/stdc++.h>

using namespace std;

const int P = 10000;

template <int K>
struct Matrix {
    int x[K][K];
    Matrix(int v = 0) {
        memset(this, 0, sizeof(*this));
        for (int i = 0; i < K; i ++) {
            x[i][i] = v;
        }
    }
    void operator *= (const Matrix<K> m) {
        static int y[K][K];
        for (int i = 0; i < K; i ++) {
            for (int j = 0; j < K; j ++) {
                y[i][j] = 0;
                for (int k = 0; k < K; k ++) {
                    y[i][j] += x[i][k] * m.x[k][j];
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
        Matrix<K> c(1);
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
    int N;
    Matrix<2> a, b;
    a.x[0][0] = 1;
    a.x[0][1] = 1;
    a.x[1][0] = 1;
    while (scanf("%d", &N) == 1 && N >= 0) {
        if (N == 0) {
            printf("0\n");
        } else {
            b = a;
            b.power(N - 1);
            printf("%d\n", b.x[0][0]);
        }
    }
    return 0;
}
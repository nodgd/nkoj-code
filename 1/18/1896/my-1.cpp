#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

int N, P;

template<int SIZE>
struct Matrix {
    int x[SIZE][SIZE];
    void operator *= (const Matrix<SIZE> &m) {
        static i64 y[SIZE][SIZE];
        for (int i = 0; i < SIZE; i ++) {
            for (int j = 0; j < SIZE; j ++) {
                y[i][j] = 0;
                for (int k = 0; k < SIZE; k ++) {
                    y[i][j] += 1ll * x[i][k] * m.x[k][j];
                }
            }
        }
        for (int i = 0; i < SIZE; i ++) {
            for (int j = 0; j < SIZE; j ++) {
                x[i][j] = y[i][j] % P;
            }
        }
    }
    void power(int b) {
        Matrix<SIZE> c = (Matrix<SIZE>) {
            1, 0, 0, 0, 0,
            0, 1, 0, 0, 0,
            0, 0, 1, 0, 0,
            0, 0, 0, 1, 0,
            0, 0, 0, 0, 1,
        };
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
    scanf("%d%d", &N, &P);
    Matrix<5> a = (Matrix<5>) {
        1, 2, 1, 1, 0,
        1, 1, 0, 0, 0,
        1, 0, 0, 0, 1,
        1, 0, 0, 0, 0,
        0, 0, 1, 0, 0,
    };
    a.power(N);
    printf("%d\n", a.x[0][0]);
    return 0;
}
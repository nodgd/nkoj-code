#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef __int128_t i128;

i64 N, P;

template<int SIZE>
struct Matrix {
    i64 x[SIZE][SIZE];
    void operator *= (const Matrix<SIZE> &m) {
        i128 y[SIZE][SIZE];
        for (int i = 0; i < SIZE; i ++) {
            for (int j = 0; j < SIZE; j ++) {
                y[i][j] = 0;
                for (int k = 0; k < SIZE; k ++) {
                    y[i][j] += (i128)x[i][k] * m.x[k][j];
                }
            }
        }
        for (int i = 0; i < SIZE; i ++) {
            for (int j = 0; j < SIZE; j ++) {
                x[i][j] = y[i][j] % P;
            }
        }
    }
    void power(i64 b) {
        Matrix<SIZE> c;
        memset(c.x, 0, sizeof(c.x));
        for (int i = 0; i < SIZE; i ++) {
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
    int p, q, r, t;
    int u, v, w;
    int x, y, z;
    scanf("%lld%lld", &N, &P);
    scanf("%d%d%d%d", &p, &q, &r, &t);
    scanf("%d%d%d", &u, &v, &w);
    scanf("%d%d%d", &x, &y, &z);

    Matrix<11> a = (Matrix<11>) {
        p, 1, 1, q, 0, 0, r, t, 1, 0, 0,
        1, u, 1, 0, v, 0, 0, 0, 0, 1, 0,
        1, 1, x, 0, 0, y, 0, 1, 2, 0, 1,
        1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 1, 2, 1, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, w, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, z,
    };
    a.power(N - 2);
    i64 f2[11] = {3, 3, 3, 1, 1, 1, 1, 1, 1, w, z};
    i64 fn[11] = {};
    for (int i = 0; i < 3; i ++) {
        for (int k = 0; k < 11; k ++) {
            fn[i] += a.x[i][k] * f2[k];
        }
        fn[i] %= P;
    }
    printf("nodgd %lld\n", fn[0]);
    printf("Ciocio %lld\n", fn[1]);
    printf("Nicole %lld\n", fn[2]);
    return 0;
}
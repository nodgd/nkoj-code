#pragma GCC optimize(3)
#include <bits/stdc++.h>

using namespace std;

typedef __int128_t i128;

const int MAX_M = 100 + 5;
const int P = 1000000007;

int N, M;
struct Matrix {
    int x[MAX_M][MAX_M];
    Matrix() {
        memset(this, 0, sizeof(*this));
    }
    void operator *= (const Matrix &b) {
        static i128 y[MAX_M][MAX_M];
        for (int i = 0; i <= M; i ++) {
            for (int k = 0; k <= M; k ++) {
                for (int j = 0; j <= M; j ++) {
                    y[i][j] += (i128) x[i][k] * b.x[k][j];
                }
            }
        }
        for (int i = 0; i <= M; i ++) {
            for (int j = 0; j <= M; j ++) {
                x[i][j] = y[i][j] % P;
                y[i][j] = 0;
            }
        }
    }
    void power(int b) {
        Matrix c;
        for (int i = 0; i <= M; i ++) {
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
    scanf("%d%d", &N, &M);
    Matrix a;
    for (int i = 0; i <= M; i ++) {
        a.x[i][0] = 1;
        a.x[0][i] = 1;
    }
    for (int i = 1; i <= M; i ++) {
        for (int j = 1; j <= M; j ++) {
            int t;
            scanf("%d", &t);
            a.x[i][j] = !t;
        }
    }
    a.power(N + 1);
    printf("%d\n", a.x[0][0]);
    return 0;
}
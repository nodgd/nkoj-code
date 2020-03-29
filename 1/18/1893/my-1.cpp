#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 50 + 5;

int N, M, K, P, A, B;
struct Matrix {
    int x[MAX_N][MAX_N];
    void operator *= (const Matrix &m) {
        static i64 y[MAX_N][MAX_N];
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                y[i][j] = 0;
                for (int k = 1; k <= N; k ++) {
                    y[i][j] += 1ll * x[i][k] * m.x[k][j];
                }
            }
        }
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                x[i][j] = y[i][j] % P;
            }
        }
    }
    void power(int b) {
        Matrix c;
        memset(c.x, 0, sizeof(c.x));
        for (int i = 1; i <= N; i ++) {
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
    scanf("%d%d%d%d", &N, &M, &K, &P);
    scanf("%d%d", &A, &B);
    Matrix a;
    memset(a.x, 0, sizeof(a.x));
    for (int x, y; M --; ) {
        scanf("%d%d", &x, &y);
        a.x[x][y] ++;
    }
    a.power(K);
    printf("%d\n", a.x[A][B]);
    return 0;
}

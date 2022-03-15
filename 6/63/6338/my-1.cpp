#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int P = 998244353;

struct Matrix {
    int x[3][3];
    void operator *= (const Matrix &b) {
        static i64 y[3][3];
        for (int i = 0; i < 3; i ++) {
            for (int k = 0; k < 3; k ++) {
                for (int j = 0; j < 3; j ++) {
                    y[i][j] += 1ll * x[i][k] * b.x[k][j];
                }
            }
        }
        for (int i = 0; i < 3; i ++) {
            for (int j = 0; j < 3; j ++) {
                x[i][j] = y[i][j] % P;
                y[i][j] = 0;
            }
        }
    }
    void power(i64 n) {
        Matrix c = (Matrix) {1, 0, 0, 0, 1, 0, 0, 0, 1};
        for (; n; n >>= 1) {
            if (n & 1) c *= *this;
            *this *= *this;
        }
        *this = c;
    }
};

int main() {
    long long T, N;
    for (scanf("%lld", &T); T --; ) {
        scanf("%lld", &N);
        Matrix a = (Matrix) {2, 0, 1, 0, 1, 1, 0, 1, 0};
        a.power(N - 1);
        int ans = (a.x[0][1] + a.x[0][2]) % P;
        printf("%d\n", ans);
    }
    return 0;
}
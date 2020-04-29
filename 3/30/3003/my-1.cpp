#include <bits/stdc++.h>

using namespace std;

const int K = 9;
const int P = 1000000007;

struct Matrix {
    int x[K][K];
    void operator *= (const Matrix &m) {
        static int y[K][K];
        for (int i = 0; i < K; i ++) {
            for (int k = 0; k < K; k ++) {
                for (int j = 0; j < K; j ++) {
                    y[i][j] = (y[i][j] + 1ll * x[i][k] * m.x[k][j]) % P;
                }
            }
        }
        for (int i = 0; i < K; i ++) {
            for (int j = 0; j < K; j ++) {
                x[i][j] = y[i][j];
                y[i][j] = 0;
            }
        }
    }
    void power(int b) {
        static Matrix c;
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

//[RW, RY, BW, BY, WR, WB, YR, YB, sum[i-1]] ^ T
Matrix a = (Matrix) {
    0, 0, 0, 0, 1, 0, 1, 0, 0,
    0, 0, 0, 0, 1, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 1, 0, 1, 0,
    0, 0, 0, 0, 0, 1, 0, 1, 0,
    1, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 1, 0, 0, 0, 0, 0, 0,
    0, 1, 0, 1, 0, 0, 0, 0, 0,
    0, 1, 0, 1, 0, 0, 0, 0, 0,
    1, 1, 1, 1, 1, 1, 1, 1, 1,
};
Matrix f = (Matrix) {
    1, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 0, 0, 0, 0, 0, 0, 0, 0,
    5, 0, 0, 0, 0, 0, 0, 0, 0,
};

int solve(int n) {
    if (n == 0) {
        return 1;
    }
    Matrix aa = a;
    aa.power(n - 1);
    aa *= f;
    return aa.x[8][0];
}

int main() {
    long long L, R, ans = 0;
    scanf("%lld%lld", &L, &R);
    ans += solve(R);
    ans -= solve(L - 1);
    L = (L | 1) + 1 >> 1;
    R = R + (R & 1) >> 1;
    ans += solve(R);
    ans -= solve(L - 1);
    ans = (ans % P + P) % P;
    ans = ans & 1 ? ans + P >> 1 : ans >> 1;
    printf("%lld\n", ans);
    return 0;
}
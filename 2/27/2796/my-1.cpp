#include <bits/stdc++.h>

using namespace std;

const int MAX_M = 100 + 5;
const int P = 1000000007;

int N, M;
struct Matrix {
    int v[MAX_M][MAX_M];
};

void matmul(Matrix &c, const Matrix &a, const Matrix &b) {
    static int t[MAX_M][MAX_M];
    for (int i = 0; i <= M; i ++) {
        for (int j = 0; j <= M; j ++) {
            t[i][j] = 0;
        }
    }
    for (int i = 0; i <= M; i ++) {
        for (int k = 0; k <= M; k ++) {
            for (int j = 0; j <= M; j ++) {
                t[i][j] = (t[i][j] + 1ll * a.v[i][k] * b.v[k][j]) % P;
            }
        }
    }
    for (int i = 0; i <= M; i ++) {
        for (int j = 0; j <= M; j ++) {
            c.v[i][j] = t[i][j];
        }
    }
}

int main() {
    scanf("%d%d", &N, &M);
    static Matrix A, C;
    for (int i = 1; i <= M; i ++) {
        static char buf[MAX_M];
        scanf("%s", buf + 1);
        for (int j = 1; j <= M; j ++) {
            A.v[i][j] = '1' - buf[j];
        }
    }
    for (int i = 0; i <= M; i ++) {
        A.v[0][i] = 1;
        A.v[i][0] = 1;
        C.v[i][i] = 1;
    }
    N --;
    while (N) {
        if (N & 1) {
            matmul(C, C, A);
        }
        matmul(A, A, A);
        N >>= 1;
    }
    long long ans = 0;
    for (int i = 0; i <= M; i ++) {
        for (int j = 0; j <= M; j ++) {
            ans += C.v[i][j];
        }
    }
    printf("%lld\n", ans % P);
    return 0;
}
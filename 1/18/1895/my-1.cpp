#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;
const int MAX_V = 1000 + 5;
const int INF32 = 999999999 + 999;

int N, M, K, S, E, vid[MAX_V];
struct Matrix {
    int x[MAX_N][MAX_N];
    Matrix() {
        for (int i = 0; i < MAX_N; i ++) {
            for (int j = 0; j < MAX_N; j ++) {
                x[i][j] = INF32;
            }
        }
    }
    void operator *= (const Matrix &b) {
        Matrix c;
        for (int i = 1; i <= N; i ++) {
            for (int k = 1; k <= N; k ++) {
                for (int j = 1; j <= N; j ++) {
                    c.x[i][j] = min(c.x[i][j], x[i][k] + b.x[k][j]);
                }
            }
        }
        *this = c;
    }
    void power(int b) {
        Matrix c;
        for (int i = 1; i <= N; i ++) {
            c.x[i][i] = 0;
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
    scanf("%d%d%d%d", &K, &M, &S, &E);
    Matrix a;
    while (M --) {
        int x, y, z;
        scanf("%d%d%d", &z, &x, &y);
        vid[x] = vid[x] ? vid[x] : ++ N;
        vid[y] = vid[y] ? vid[y] : ++ N;
        a.x[vid[x]][vid[y]] = z;
        a.x[vid[y]][vid[x]] = z;
    }
    a.power(K);
    printf("%d\n", a.x[vid[S]][vid[E]]);
    return 0;
}
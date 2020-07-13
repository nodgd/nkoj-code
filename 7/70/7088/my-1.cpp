#include <bits/stdc++.h>

using namespace std;

const int P = 1000000007;

int N, K;
int f[55][55][2505];

int main() {
    scanf("%d%d", &N, &K);
    f[1][0][0] = 1;
    f[1][1][1] = 1;
    for (int i = 1; i < N; i ++) {
        for (int j = 0; j <= i && j <= N - i; j ++) {
            int km = (i + i - j + 1) * j / 2 + (i - j >> 1) * (i - j + 1 >> 1);
            for (int k = 0; k <= km; k ++) {
                int f0 = f[i][j][k], *f1;
                if (f0) {
                    f1 = &f[i + 1][j][k + j];
                    *f1 = (*f1 + f0) % P;
                    f1 = &f[i + 1][j + 1][k + j + 1];
                    *f1 = (*f1 + f0) % P;
                    f1 = &f[i + 1][j][k + j];
                    *f1 = (*f1 + 2ll * j * f0) % P;
                    f1 = &f[i + 1][j - 1][k + j - 1];
                    *f1 = (*f1 + 1ll * j * j * f0) % P;
                }
            }
        }
    }
    printf("%d\n", K & 1 ? 0 : f[N][0][K >> 1]);
    return 0;
}
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;

int N;
double f[MAX_N][MAX_N << 1], f0;

int main() {
    scanf("%d", &N);
    f0 = 0;
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j <= N - i << 1; j ++) {
            f[i][j] = (f[i - 1][j + 2] + 1) * i / (i + j) + (f[i][max(j - 1, 0)] + 1) * j / (i + j);
        }
        f0 = f0 + 3 - 2.0 / i;
        printf("i=%d, f0=%7.4lf\n", i, f0);
        for (int j = 0; j <= N - i << 1; j ++) {
            printf("%7.4lf   ", f[i][j]);
        }
        printf("\n");
        for (int j = 0; j <= N - i << 1; j ++) {
            printf("%7.4lf   ", f[i][0] + i / (i + 1.0) * j);
        }
        printf("\n");

    }
    printf("%d\n", f[N & 1][0]);
    return 0;
}
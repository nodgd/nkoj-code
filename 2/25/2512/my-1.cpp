#include <bits/stdc++.h>

using namespace std;

const int P = 1e8;

int N, f[2][105];

int main() {
    scanf("%d", &N);
    f[1][0] = 1;
    f[0][0] = 5;
    int len = 0;
    for (int i = 3; i <= N; i ++) {
        int *f0 = f[i & 1], *f1 = f[~i & 1];
        for (int j = 0, ov = 2; j <= len || ov; j ++) {
            len = len < j ? j : len;
            f0[j] = 3 * f1[j] - f0[j] + ov;
            ov = (f0[j] + P) / P - 1;
            f0[j] -= ov * P;
        }
    }
    int* fn = f[N & 1];
    printf("%d", fn[len]);
    for (int j = len - 1; j >= 0; j --) {
        printf("%08d", fn[j]);
    }
    printf("\n");
    return 0;
}
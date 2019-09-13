#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;

typedef unsigned long long u64;

int N;
u64 f[MAX_N][MAX_N];

int main() {
    scanf("%d", &N);
    f[0][0] = 1;
    for (int i = 1; i <= N; i ++) {
        f[i][0] = 1;
        for (int j = 1; j + j <= i; j ++) {
            f[i][j] = f[i - 1][j - 1] + f[i - 1][j];
        }
        u64 sf = 0;
        for (int j = 0; j + j <= i; j ++) {
            sf += f[i][j];
        }
        printf("sf[%d] = %llu\n", i, sf);
    }
    return 0;
}
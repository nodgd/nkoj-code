#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_D = 100 + 5;
const i64 INF32 = 2.1e9;

int D, B;
i64 f[MAX_D][MAX_D];

int main() {
    D = 10;
    B = 10;
    for (int d = 0; d <= D; d ++) {
        printf("f[%d] = ", d);
        for (int b = 0; b <= B; b ++) {
            f[d][b] = !d || !b ? 1 : min(f[d - 1][b - 1] + f[d - 1][b], INF32);
            printf("%6lld", f[d][b]);
        }
        printf("\n");
    }
    return 0;
}
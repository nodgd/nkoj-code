#include <bits/stdc++.h>

using namespace std;

int x[2000 * 2000 + 5];

int main() {
    int N = 2000;
    int M = 2000;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N * M; i ++) {
        x[i] = (rand() << 15 | rand()) % 1000000000 + 1;
    }
    sort(x + 1, x + 1 + N * M);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            printf("%d ", x[(i - 1) * M + j]);
        }
        printf("\n");
    }
    return 0;
}
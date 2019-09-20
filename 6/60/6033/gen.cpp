#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    int N = 4;
    int M = 4;
    int x0 = rand() % N + 1;
    int y0 = rand() % M + 1;
    int T = rand() % 20 + 2 & ~1;
    printf("%d %d %d %d %d\n", N, M, x0, y0, T);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            int t = rand() % 10 + 1;
            if (i == x0 && j == y0) {
                t = 0;
            }
            printf("%d%c", t, j < M ? ' ' : '\n');
        }
    }
    return 0;
}
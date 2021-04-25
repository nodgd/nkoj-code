#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int N = 500;
    int M = 500;
    int K = 20;
    int V = 1e6;
    printf("%d %d %d\n", N, M, K);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j < M; j ++) {
            int t = (rand() << 15 | rand()) % V + 1;
            printf("%d%c", t, j + 1 < M ? ' ' : '\n');
        }
    }
    for (int i = 1; i < N; i ++) {
        for (int j = 1; j <= M; j ++) {
            int t = (rand() << 15 | rand()) % V + 1;
            printf("%d%c", t, j < M ? ' ' : '\n');
        }
    }
    return 0;
}
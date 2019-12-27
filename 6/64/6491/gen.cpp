#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data7.in", "w", stdout);
    int N, M, T;
    static int d[20][20], D;
    N = 15;
    D = 10000000;
    T = (rand() << 15 | rand()) % D + 1;
    M = (rand() << 15 | rand()) % T + 1;
    printf("%d %d %d\n", N, M, T);
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < i; j ++) {
            d[i][j] = rand() + 100000;
            if (rand() % 10 == 0) {
                d[i][j] = (rand() << 15 | rand()) % D + 1;
            }
            d[j][i] = d[i][j];
        }
    }
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < N; j ++) {
            printf("%d%c", d[i][j], j + 1 < N ? ' ' : '\n');
        }
    }
    return 0;
}
#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    freopen("data/data6.in", "w", stdout);
    int N = 200000;
    int M = 200000;
    int P = 1000000008;
    // P = 10001;
    printf("%d %d\n", N, M);
    for (int i = 0; i < N; i ++) {
        int x = (rand() << 15 | rand()) % P;
        printf("%d%c", x, i + 1 < N ? ' ' : '\n');
    }
    for (int i = 0; i < M; i ++) {
        int x = (rand() << 15 | rand()) % P;
        printf("%d%c", x, i + 1 < N ? ' ' : '\n');
    }
    return 0;
}
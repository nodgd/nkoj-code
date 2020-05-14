#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int N = 5;
    int M = 5;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int x = (rand() << 15 | rand()) % N + 1;
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int j = (rand() << 15 | rand()) % N + 1;
        int x = (rand() << 15 | rand()) % N + 1;
        printf("%d %d\n", j, x);
    }
    return 0;
}
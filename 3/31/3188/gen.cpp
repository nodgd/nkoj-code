#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int N, M;
    N = 10;
    M = 6;
    printf("%d\n", N);
    for (int i = 2; i <= N; i ++) {
        int j = i - 1 - rand() % 3;
        j = j < 1 ? 1 : j;
        printf("%d %d\n", j, i);
    }
    printf("%d\n", M);
    for (int i = 1; i <= M; i ++) {
        int op = rand() % 3 + 1;
        int u = (rand() << 15 | rand()) % N + 1;
        int v = (rand() << 15 | rand()) % N + 1;
        printf("%d %d %d\n", op, u, v);
    }
    return 0;
}
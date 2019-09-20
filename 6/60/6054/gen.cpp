#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    freopen("datax1.in", "w", stdout);
    int N = 100000;
    int C = 20;
    printf("%d %d\n", N, C);
    for (int i = 1; i <= N; i ++) {
        int a = rand() << 15 | rand();
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        int b = rand() << 15 | rand();
        printf("%d%c", b, i < N ? ' ' : '\n');
    }
    int M = 100000;
    printf("%d\n", M);
    for (int i = 1; i <= M; i ++) {
        int k = rand() << 15 | rand();
        k = k % N + 1;
        int x = rand() << 15 | rand();
        int y = rand() << 15 | rand();
        printf("%d %d %d\n", k, x, y);
    }
    return 0;
}
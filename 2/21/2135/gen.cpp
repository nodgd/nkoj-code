#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data20.in", "w", stdout);
    int N = 1000000;
    int M = 1e9;
    M -= (rand() << 15 | rand()) % (M / 3);
    int X = 1 << 30;
    printf("%d %d\n", N, M);
    for (int i = 2; i <= N; i ++) {
        int j = min(i - 1, rand() % 10 + 1);
        if (i > N * 0.33) j = i - 1;
        if (j > N * 0.67) j = (rand() << 15 | rand()) % (i - 1) + 1;
        printf("%d%c", j, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        int x = (rand() << 15 | rand()) % X;
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    return 0;
}
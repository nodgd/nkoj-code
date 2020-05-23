#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    for (int i = 1; i < 1e9; i += rand());
    int N = 100000;
    int W = 10000;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int w = (rand() << 15 | rand()) % W;
        printf("%d%c", w, i < N ? ' ' : '\n');
    }
    for (int i = 2; i <= N; i ++) {
        // int j = max(1, i - 1 - rand() % 10);
        int j = i - 1;
        printf("%d %d\n", i, j);
    }
    return 0;
}
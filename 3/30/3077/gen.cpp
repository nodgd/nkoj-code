#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int N = 5;
    int W = 5;
    int B = 1;
    printf("%d %d %d\n", N, W, B);
    for (int i = 1; i <= W + B; i ++) {
        int x = (rand() << 15 | rand()) % N + 1;
        int y = (rand() << 15 | rand()) % (N - 1) + 1;
        y += y >= x;
        // x = i, y = i < N ? i + 1 : 1;
        printf("%d %d\n", x, y);
    }
    return 0;
}
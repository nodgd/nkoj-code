#include <bits/stdc++.h>

using namespace std;

int xx[500 + 5];

int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    int N = 6;
    int M = 10;
    int X = 100;
    for (int i = 1; i <= M; i ++) {
        xx[i] = (rand() << 15 | rand()) % X;
    }
    printf("%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        int x = xx[rand() % (M / 2) + 1];
        int y = rand() % N + 1;
        int z = rand() % (N - 1) + 1;
        z += z >= y;
        printf("%d %d %d\n", x, y, z);
    }
    return 0;
}
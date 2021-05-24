#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int N = 1000;
    int M = 5000;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        int x, y;
        do {
            x = (rand() << 15 | rand()) % N + 1;
            y = (rand() << 15 | rand()) % N + 1;
        } while (x == y);
        printf("%d %d\n", x, y);
    }
    return 0;
}
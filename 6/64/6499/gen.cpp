#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data12.in", "w", stdout);
    int N = 100000;
    int X = 1;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int x = (rand() << 15 | rand()) % X + 1;
        int y = (rand() << 15 | rand()) % X + 1;
        // x = X - (rand() << 15 | rand()) % (X / 10);
        // y = X - (rand() << 15 | rand()) % (X / 10);
        printf("%d %d\n", x, y);
    }
    return 0;
}
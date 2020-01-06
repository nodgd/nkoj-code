#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data10.in", "w", stdout);
    int N = 300000;
    int X = 15000000;
    printf("%d\n", N);
    int p = 71;
    for (int i = 1; i <= N; i ++) {
        int x;
        while (true) {
            x = (rand() << 15 | rand()) % X + 1;
            if (rand() % 100 != 0) {
                x -= x % p;
            }
            if (1 <= x && x <= X) {
                break;
            }
        }
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    return 0;
}
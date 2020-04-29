#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data13.in", "w", stdout);
    int N = 40000;
    int Q = 80000;
    int V = 100000000;
    // V = 1;
    printf("%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        int x = (rand() << 15 | rand()) % (V + 1);
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    int y0 = (rand() << 15 | rand()) % (V + 1);
    for (int i = 1; i <= N; i ++) {
        int y = (rand() << 15 | rand()) % (V + 1);
        // y = y0;
        printf("%d%c", y, i < N ? ' ' : '\n');
    }
    int z0 = (rand() << 15 | rand()) % (V + 1);
    for (int i = 1; i <= N; i ++) {
        int z = (rand() << 15 | rand()) % (V + 1);
        // z = z0;
        printf("%d%c", z, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= Q; i ++) {
        int x = (rand() << 15 | rand()) % (V + 1);
        int a = (rand() << 15 | rand()) % N + 1;
        int y = (rand() << 15 | rand()) % (V + 1);
        int b = (rand() << 15 | rand()) % N + 1;
        int z = (rand() << 15 | rand()) % (V + 1);
        int c = (rand() << 15 | rand()) % N + 1;
        printf("%d %d %d %d %d %d\n", x, a, y, b, z, c);
    }
    return 0;
}
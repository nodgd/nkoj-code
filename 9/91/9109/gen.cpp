#include <bits/stdc++.h>

using namespace std;

int main() {
    mt19937 Rand(time(0));
    freopen("5.in", "w", stdout);
    int N = 50000;
    int X = 1000000;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int x, y;
        double t;
        do {
            x = Rand() % (X << 1 | 1) - X;
            y = Rand() % (X << 1 | 1) - X;
        } while (1ll * x * y > 0);
        y = -x;
        printf("%d %d\n", x, y);
    }
    return 0;
}
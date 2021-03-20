#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    int T = 100;
    printf("%d\n", T);
    for (int i = 1; i <= T; i ++) {
        int x = rand() % (200 / i) + 1;
        int y = rand() % (300 / i);
        int u = rand() % (200 / i) + 1;
        int v = rand() % (300 / i);
        printf("%d.%d %d.%d\n", x, y, u, v);
    }
    return 0;
}
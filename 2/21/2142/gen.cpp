#include <bits/stdc++.h>

using namespace std;

int e[30];

int main() {
    srand(time(0));
    freopen("data/data20.in", "w", stdout);
    int n = 26;
    int m = n * 6;
    m = n * (n - 1) >> 1;
    printf("%d %d\n", n, m);
    for (int i = 1; i <= m; i ++) {
        int x, y;
        do {
            x = rand() % n + 1;
            y = rand() % n + 1;
            // y = (x + rand() % 6) % n + 1;
        } while (x == y || (e[x] >> y & 1));
        printf("%d %d\n", x, y);
        e[x] |= 1 << y;
        e[y] |= 1 << x;
    }
    return 0;
}
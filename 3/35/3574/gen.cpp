#include <bits/stdc++.h>

using namespace std;

int a[50000 + 5];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int n = 6;
    int m = 6;
    int V = 6;
    printf("%d %d\n", n, m);
    for (int i = 1; i <= n; i ++) {
        int j = (rand() << 15 | rand()) % n + 1;
        a[i] = a[j];
        a[j] = i;
    }
    for (int i = 1; i <= n; i ++) {
        printf("%d%c", a[i], i < n ? ' ' : '\n');
    }
    for (int i = 1; i <= m; i ++) {
        int op = rand() % 4;
        int l = rand() % n + 1;
        int r = rand() % n + 1;
        swap(l, l < r ? l : r);
        int x = (rand() << 15 | rand()) % V;
        int y = (rand() << 15 | rand()) % V;
        if (op < 2) {
            printf("%d %d %d %d %d\n", op, l, r, x, y);
        } else {
            printf("%d %d %d\n", op, l, r);
        }
    }
    return 0;
}
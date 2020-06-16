#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("data/data5.in", "w", stdout);
    int N = 100000;
    int M = 100000;
    int X = 1;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int x = (rand() << 15 | rand()) % X + 1;
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int op = rand() % 2 + 1;
        int l = (rand() << 15 | rand()) % N + 1;
        int r = (rand() << 15 | rand()) % N + 1;
        swap(l, l > r ? r : l);
        int x = (rand() << 15 | rand()) % X + 1;
        if (op == 1) {
            printf("%d %d %d %d\n", op, l, r, x);
        } else {
            printf("%d %d %d\n", op, l, r);
        }
    }
    return 0;
}
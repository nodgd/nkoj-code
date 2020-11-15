#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    int N = 100000;
    int M = 100000;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int x = (rand() << 15 | rand()) % N + 1;
        if (rand() % 2) x = (x - 1) / 1000 + 1;
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int op = rand() % 2 + 1;
        if (op == 1) {
            int k = (rand() << 15 | rand()) % N + 1;
            int x = (rand() << 15 | rand()) % N + 1;
            if (rand() % 2) x = (x - 1) / 1000 + 1;
            printf("%d %d %d\n", op, k, x);
        } else {
            int l = (rand() << 15 | rand()) % N + 1;
            int r = (rand() << 15 | rand()) % N + 1;
            if (l > r) swap(l, r);
            printf("%d %d %d\n", op, l, r);
        }
    }
    return 0;
}
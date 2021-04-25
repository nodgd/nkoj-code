#include <bits/stdc++.h>

using namespace std;

int N, M, A;

int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    N = 1000;
    M = 1000;
    A = 1000;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int x = (rand() << 15 | rand()) % A + 1;
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int op = rand() % 2 + 1;
        if (N == 1) op = i % 2 + 1;
        int l = (rand() << 15 | rand()) % N + 1;
        int r = (rand() << 15 | rand()) % N + 1;
        if (l > r) swap(l, r);
        int x = (rand() << 15 | rand()) % A + 1;
        if (op == 1) {
            printf("%d %d %d %d\n", op, l, r, x);
        } else {
            printf("%d %d %d\n", op, l, r);
        }
    }
    return 0;
}
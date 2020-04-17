#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 150000 + 5;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in ", "w", stdout);
    int N = 6;
    int M = 5;
    int P = 21;
    int V = 7;
    printf("%d %d %d\n", N, M, P);
    for (int i = 1; i <= N; i ++) {
        int x = (rand() << 15 | rand()) % V + 1;
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int op = rand() % 3 + 1;
        int l = (rand() << 15 | rand()) % N + 1;
        int r = (rand() << 15 | rand()) % N + 1;
        if (l > r) swap(l, r);
        if (op == 1) {
            int x = (rand() << 15 | rand()) % V + 1;
            printf("%d %d %d %d\n", op, l, r, x);
        } else if (op == 2) {
            printf("%d %d %d\n", op, l, r);
        } else {
            printf("%d %d %d\n", op, l, r);
        }
    }
    return 0;
}
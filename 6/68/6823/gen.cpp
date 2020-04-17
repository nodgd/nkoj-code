#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 150000 + 5;

int A, a[MAX_N];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data20.in ", "w", stdout);
    int N = 150000;
    int M = 150000;
    int P = 20 + rand() % 30;
    int V = 300000;
    printf("%d %d %d\n", N, M, P);
    A = 100 / P + 1;
    for (int i = 1; i <= A; i ++) {
        a[i] = (rand() << 15 | rand()) % V + 1;
    }
    for (int i = 1; i <= N; i ++) {
        int x = (rand() << 15 | rand()) % V + 1;
        if (rand() % 20) x = a[rand() % A + 1];
        printf("%d%c", x, i < N ? ' ' : '\n');
        if (rand() % 2000 == 0) a[rand() % A + 1] = (rand() << 15 | rand()) % V + 1;
    }
    for (int i = 1; i <= M; i ++) {
        int op = rand() % 3 + 1;
        if (op == 1) {
            int len = (rand() << 15 | rand()) % N + 1;
            if (rand() % 3) len = (N - 1) / len + 1;
            int l = (rand() << 15 | rand()) % (N - len + 1) + 1;
            int r = l + len - 1;
            int x = (rand() << 15 | rand()) % V + 1;
            printf("%d %d %d %d\n", op, l, r, x);
        } else if (op == 2) {
            int len = (rand() << 15 | rand()) % N + 1;
            if (rand() % 3) len = (N - 1) / len + 1;
            int l = (rand() << 15 | rand()) % (N - len + 1) + 1;
            int r = l + len - 1;
            printf("%d %d %d\n", op, l, r);
        } else {
            int len = (rand() << 15 | rand()) % N + 1;
            if (rand() % 3) len = (N - 1) / len + 1;
            int l = (rand() << 15 | rand()) % (N - len + 1) + 1;
            int r = l + len - 1;
            printf("%d %d %d\n", op, l, r);
        }
    }
    return 0;
}
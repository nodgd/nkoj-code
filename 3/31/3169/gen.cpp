#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    int N = 10;
    int Root = rand() % N + 1;
    int Q = 5;
    int A = 10;
    printf("%d %d\n", N, Root);
    for (int i = 1; i <= N; i ++) {
        int a = rand() % A;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 2; i <= N; i ++) {
        int j = rand() % (i - 1) + 1;
        printf("%d %d\n", i, j);
    }
    printf("%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int op = rand() % 4;
        int x = rand() % N + 1;
        int y = rand() % N + 1;
        int v = rand() % A;
        if (op == 0) {
            printf("%d %d %d %d\n", op, x, y, v);
        } else if (op == 1) {
            printf("%d %d %d\n", op, x, v);
        } else if (op == 2) {
            printf("%d %d\n", op, x);
        } else {
            printf("%d %d %d\n", op, x, y);
        }
    }
    return 0;
}
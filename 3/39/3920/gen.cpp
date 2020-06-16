#include <bits/stdc++.h>

using namespace std;

int main() {
    {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        srand(x);
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
    }
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int N = 20;
    int M = 3;
    int Q = 20;
    int X = 20;
    printf("%d %d %d\n", N, M, Q);
    for (int i = 1; i <= N; i ++) {
        int x = rand() % (X << 1 | 1) - X;
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= Q; i ++) {
        int op = rand() % 3;
        op += N == 100000 && op == 0;
        int k = (rand() << 15 | rand()) % N + 1;
        int l = (rand() << 15 | rand()) % N + 1;
        int r = (rand() << 15 | rand()) % N + 1;
        swap(l, l > r ? r : l);
        int x = rand() % (X << 1 | 1) - X;
        if (op == 0) {
            N ++;
            printf("%d %d\n", op, x);
        } else if (op == 1) {
            printf("%d %d %d\n", op, k, x);
        } else {
            int m = rand() % min(r - l + 1, M) + 1;
            printf("%d %d %d %d\n", op, l, r, m);
        }
    }
    return 0;
}
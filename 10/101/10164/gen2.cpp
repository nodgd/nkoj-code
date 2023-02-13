#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;

int main() {
    if (1) {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        Rand.seed(x);
    }

    // int N = 100000;
    // int M = 100000;
    // int A = 1e9;
    int N = 500000;
    int M = 300000;
    int A = 1e9;

    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int a = Rand() % A + 1;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        int b = Rand() % N + 1;
        printf("%d%c", b, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int op = Rand() % 3 + 1;
        int l = Rand() % N + 1;
        int r = Rand() % N + 1;
        if (l > r) swap(l, r);
        if (i <= M * 0.9 && op == 2) {
            if (Rand() % 100 == 0) {
                op = Rand() % 2 ? 1 : 3;
            } else {
                r = l + Rand() % 3;
                r = min(r, N);
            }
        }
        int x = 0;
        if (op == 1) x = Rand() % A + 1;
        if (op == 2) x = Rand() % N + 1;
        if (op == 3) {
            printf("%d %d %d\n", op, l, r);
        } else {
            printf("%d %d %d %d\n", op, l, r, x);
        }
    }
    return 0;
}
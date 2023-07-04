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

    int N = 3e5;
    int M = 3e5;
    int B = 1e9;
    (Rand() & 1 ? N : M) -= Rand() % max(1, N / 100);
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int x = Rand() % 3;
        printf("%d", x);
    }
    printf("\n");

    for (int i = 1; i <= M; i ++) {
        int op = Rand() % 2 + 1, l, r, p;
        if (op == 1) {
            l = Rand() % N + 1;
            r = Rand() % 3;
            printf("%d %d %d\n", op, l, r);
        } else {
            l = Rand() % N + 1;
            r = Rand() % N + 1;
            if (l > r) swap(l, r);
            p = Rand() % (B + 1);
            if (Rand() % (M / 5) == 0) p = 0;
            printf("%d %d %d %d\n", op, l, r, p);
        }
    }
    return 0;
}
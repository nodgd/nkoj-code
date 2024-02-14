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

    int N = 50000;
    int M = 50000;
    int A = 1e9;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int x = Rand() % (A + 1);
        printf("%d%c", x, i < N ? ' ' : '\n');
    }

    for (int i = 1; i <= M; i ++) {
        int op = Rand() % 5 + 1;
        int l = Rand() % N + 1;
        int r = Rand() % N + 1;
        if (l > r) swap(l, r);
        int k = Rand() % (r - l + 1) + 1;
        int p = Rand() % N + 1;
        int x = Rand() % (A + 1);
        if (op == 1) {
            printf("%d %d %d %d\n", op, l, r, x);            
        } else if (op == 2) {
            printf("%d %d %d %d\n", op, l, r, k);
        } else if (op == 3) {
            printf("%d %d %d\n", op, p, x);
        } else {
            printf("%d %d %d %d\n", op, l, r, x);
        }
    }
    return 0;
}
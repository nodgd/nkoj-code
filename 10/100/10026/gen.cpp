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
    int N = 3;
    int Q = 4;
    printf("%d %d\n", N, Q);
    for (int i = 2; i <= N; i ++) {
        int j = i - 1;
        printf("%d %d\n", j, i);
    }
    printf("\n");
    for (int i = 1; i <= Q; i ++) {
        int op = Rand() % 2 + 1;
        int x = Rand() % (op == 1 ? N : N - 1) + 1;
        printf("%d %d\n", op, x);
    }
    return 0;
}
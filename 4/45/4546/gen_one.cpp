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

    int N = 4;
    int M = 4;
    int Q = 3;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int a = Rand() % M;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 2; i <= N; i ++) {
        int j = Rand() % (i - 1) + 1;
        printf("%d %d\n", j, i);
    }
    printf("%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int op = i <= 2 ? 1 : 2;
        int x = Rand() % N + 1;
        int y = Rand() % M;
        if (op == 1) {
            printf("Change %d %d\n", x, y);
        } else {
            printf("Query %d\n", y);
        }
    }
    return 0;
}
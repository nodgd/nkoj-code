#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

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

    freopen("datax.in", "w", stdout);
    int T = 2;
    printf("%d\n", T);
    for (; T --; ) {
        int N = 100000;
        int M = 100000;
        int V = 1e9;
        printf("%d %d\n", N, M);
        for (int i = 2; i <= N; i ++) {
            int j = Rand() % (i - 1) + 1;
            printf("%d%c", j, i < N ? ' ' : '\n');
        }
        for (int i = 1; i <= N; i ++) {
            int v = Rand() % V + 1;
            printf("%d%c", v, i < N ? ' ' : '\n');
        }
        for (int i = 1; i <= M; i ++) {
            int op = Rand() % 2 + 1;
            int x = Rand() % N + 1;
            int v = Rand() % V + 1;
            if (op == 1) {
                printf("%d %d %d\n", op, x, v);
            } else {
                printf("%d %d\n", op, x);
            }
        }
    }
    return 0;
}
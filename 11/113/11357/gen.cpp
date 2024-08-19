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

    int N = 20;
    int M = 5;
    int W = 1e6;
    printf("%d %d %d\n", N, M, W);
    for (int i = 1; i <= N; i ++) {
        int h = Rand() % (W - 1) + 1;
        printf("%d%c", h, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int p = Rand() % N + 1;
        int j = Rand() % (W - 1) + 1;
        printf("%d %d\n", p, j);
    }
    return 0;
}
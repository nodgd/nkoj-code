#include <bits/stdc++.h>

using namespace std;

int main() {
    mt19937 Rand;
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
        for (int i = 1; i < 1e9; i += rand());
    }
    int N = 20;
    int T = 5000;
    int K = 50;
    int W = 30;
    int V = 200;
    printf("%d %d %d\n", N, T, K);
    for (int i = 1; i <= N; i ++) {
        int w = Rand() % W + 1;
        printf("%d%c", w, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        int v = Rand() % V + 1;
        printf("%d%c", v, i < N ? ' ' : '\n');
    }
    return 0;
}
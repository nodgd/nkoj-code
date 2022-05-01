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
    freopen("datax.in", "w", stdout);

    int N = 100000;
    int M = 100000;
    int A = 50000;
    printf("%d %d %d\n", N, M, 0);
    for (int i = 1; i <= N; i ++) {
        int a = Rand() % A + 1;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int K = 1;
        for (; K < N && (Rand() & 2); K ++);
        printf("%d\n", K);
        int t = N / K;
        for (int j = 1; j <= K; j ++) {
            int l = Rand() % (N - t + 1) + 1;
            int r = l + Rand() % t;
            printf("%d %d\n", l, r);
        }
    }
    return 0;
}
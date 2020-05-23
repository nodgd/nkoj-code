#include <bits/stdc++.h>

using namespace std;

int main() {
    {
        int t = 0;
        FILE* f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &t);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", t + 1);
        srand(t);
        for (int i = 1; i <= 1e9; i += rand());
    }
    freopen("datax.in", "w", stdout);
    int N = 4;
    int M = 3;
    int K = 6;
    int S = 10;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        int k = (rand() << 15 | rand()) % N + 1;
        printf("%d%c", k, i < M ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        int k = (rand() << 15 | rand()) % S + 1;
        printf("%d%c", k, i < N ? ' ' : '\n');
    }
    printf("%d\n", K);
    for (int i = 1; i <= K; i ++) {
        int l = (rand() << 15 | rand()) % M + 1;
        int r = (rand() << 15 | rand()) % M + 1;
        int a = (rand() << 15 | rand()) % (S * 2) + 1;
        printf("%d %d %d\n", l, r, a);
    }
    return 0;
}
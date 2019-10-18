#include <bits/stdc++.h>

using namespace std;

int main() {
    {
        int sv = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &sv);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", sv + 1);
        fclose(f);
        for (int i = 0; i < 1e9; i += rand());
        srand(sv);
    }
    FILE* f = fopen("datax.in", "w");
    int N = 6;
    int M = 0;
    fprintf(f, "%d\n", N);
    for (int i = 2; i <= N; i ++) {
        int j = (rand() << 15 ^ rand()) % (i - 1) + 1;
        int x = rand() % 5 + 1;
        M += j == 1;
        fprintf(f, "%d %d %d\n", j, i, x);
    }
    fprintf(f, "%d\n", M);
    for (int i = 1; i <= M; i ++) {
        int j = (rand() << 15 ^ rand()) % (N - 1) + 2;
        fprintf(f, "%d%c", j, i < M ? ' ' : '\n');
    }
    fclose(f);
    return 0;
}
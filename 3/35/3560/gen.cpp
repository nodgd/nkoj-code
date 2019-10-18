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
        fclose(f);
        srand(t);
        for (int i = 0; i < 1e9; i += rand());
    }
    FILE* f = fopen("datax.in", "w");
    int N = 6;
    int M = 4;
    int C = 5;
    fprintf(f, "%d %d\n", N, M);
    for (int i = 2; i <= N; i ++) {
        int j = rand() % (i - 1) + 1;
        int t = rand() % C  + 1;
        fprintf(f, "%d %d %d\n", i, j, t);
    }
    for (int i = 1; i <= M; i ++) {
        int x = rand() % N + 1;
        int y = rand() % N + 1;
        if (x == y) {
            y = y % N + (y == N);
        }
        fprintf(f, "%d %d\n", x, y);
    }
    fclose(f);
    return 0;
}
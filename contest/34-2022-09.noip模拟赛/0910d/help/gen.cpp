#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;
const int MAX_N = 100000 + 5;

int N, d[MAX_N];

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
        for (int i = 1; i < 1e9; i += Rand() & 0xffff);
    }

    int N = 20;
    int D = 10;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        d[i] = Rand() % (D * 2 + 1) - D;
        printf("%d%c", d[i], i < N ? ' ' : '\n');
    }
    printf("\n");
    printf("%d\n", D * 3 + 1);
    for (int y = 0; y <= D * 3; y ++) {
        printf("%d\n", y);
    }
    return 0;
}
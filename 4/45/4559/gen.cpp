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

    int N = 6;
    int K = 50;
    int C = 3;
    int V = 8;

    freopen("datax.in", "w", stdout);
    printf("%d %d\n", N, K);
    for (int i = 1; i <= N; i ++) {
        int c = Rand() % (C - 1) + 2;
        int v = Rand() % V + 1;
        printf("%d %d\n", c, v);
    }
    return 0;
}
#include <bits/stdc++.h>

using namespace std;

int main() {
    mt19937 Rand;
    {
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
    int N = 1000;
    printf("%d\n", N);
    for (int i = 2; i <= N; i ++) {
        int j = i - 1 - Rand() % 5;
        j = max(j, 1);
        printf("%d %d\n", i, j);
    }
    return 0;
}
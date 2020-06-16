#include <bits/stdc++.h>

using namespace std;

int main() {
    {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        srand(x);
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
    }
    for (int i = 1; i <= 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int N = 10;
    int K = 2;
    printf("%d %d\n", N, K);
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.25) j = i - 1;
        if (i > N * 0.50) j = rand() % 4 + 1;
        if (i > N * 0.75) ;j = (rand() << 15 | rand()) % (i - 1) + 1;

        j = max(1, min(i - 1, j));
        printf("%d %d\n", i, j);
    }
    return 0;
}
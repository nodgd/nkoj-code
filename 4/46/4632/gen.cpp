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
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        srand(x);
        for (int i = 1; i < 1e9; i += rand());
    }

    freopen("datax.in", "w", stdout);
    int N = 6;
    int K = 2;
    int A = max(2, N / 10);
    printf("%d %d\n", N, K);
    for (int i = 1; i <= N; i ++) {
        int x = (rand() << 15 | rand()) % A + 1;
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    return 0;
}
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
    }
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int D = 4;
    int N = rand() % ((1 << D) - 1) + 1;
    static int a[1 << 10 | 5];
    printf("%d %d\n", D, N);
    for (int i = 1, x; i <= N; i ++) {
        do {
            x = (rand() << 15 | rand()) % (1 << D);
        } while (a[x] || x == 0);
        a[x] = 1;
        for (int j = 0; j < D; j ++) {
            printf("%d", x >> j & 1);
        }
        printf("\n");
    }
    return 0;
}
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50000 + 5;

int N, x[MAX_N], y[MAX_N], z[MAX_N];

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
        srand(x);
        for (int i = 1; i < 1e9; i += rand());
    }

    freopen("datax.in", "w", stdout);
    N = 5000;
    int X = 1e8;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        x[i] = (rand() << 15 | rand()) % (X << 1 | 1) - X;
        y[i] = (rand() << 15 | rand()) % (X << 1 | 1) - X;
        z[i] = (rand() << 15 | rand()) % (X << 1 | 1) - X;
        printf("%d %d %d\n", x[i], y[i], z[i]);
    }
    return 0;
}
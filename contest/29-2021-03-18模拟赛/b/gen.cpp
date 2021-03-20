#include <bits/stdc++.h>

using namespace std;

int deg[500000 + 5];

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
    freopen("data/data10.in", "w", stdout);
    int N = 500000;
    double s = 0;
    printf("%d\n", N);
    for (int i = 2, j; i <= N; i ++) {
        if (i <= N * 0.4) {
            j = (i + 1) / 3;
        } else if (i <= N * 0.7) {
            j = i - 1;
        } else if (i <= N * 0.9){
            j = i - 1 - rand() % 5;
        } else {
            j = (rand() << 15 | rand()) % (i - 1) + 1;
        }
        j = min(max(j, 1), i - 1);
        // j = i >> 1;

        // do {
        //     j = (rand() << 15 | rand()) % (i - 1) + 1;
        // } while (deg[j] && s / deg[j] * (deg[j] + 1) > 1e5);
        if (deg[j]) s = s - log10(deg[j]) + log10(deg[j] + 1);
        deg[j] ++;

        printf("%d%c", j, i < N ? ' ' : '\n');
    }
    fprintf(stderr, "s=%lf\n", s);
    return 0;
}
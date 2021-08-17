#include <bits/stdc++.h>

using namespace std;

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
    int N = 5000;

    printf("%d\n", N);
    for (int i = 2, j = 1; i <= N; i ++) {
        // if ((rand() << 15 | rand()) % 10000 == 0) {
        //     j = (rand() << 15 | rand()) % (i - 1) + 1;
        // } else if (i <= N * 0.3) {
        //     j = i - 1;
        // }
        j = (rand() << 15 | rand()) % (i - 1) + 1;
        printf("%d %d\n", j, i);
    }
    return 0;
}
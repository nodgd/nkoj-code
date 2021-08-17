#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

int p[MAX_N];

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
    for (int i = 1; i <= N; i ++) p[i] = i;
    // for (int i = 1; i <= 5; i ++) {
    //     random_shuffle(p + 2, p + N + 1);
    // }

    printf("%d\n", N);
    int len = rand() % 100 + 1;
    for (int i = 2; i <= N; i ++) {
        int j = i - 1;
        if (rand() % len == 0) {
            j = (rand() << 15 | rand()) % (i - 1) + 1;
            len = rand() % 100 + 1;
        }
        if (i > N * 0.5 && rand() % 5 == 0) {
            j = 1;
        }
        printf("%d %d\n", p[i], p[j]);
        // int j = (rand() << 15 | rand()) % (i - 1) + 1;
        // printf("%d %d\n", p[i], p[j]);
    }
    return 0;
}
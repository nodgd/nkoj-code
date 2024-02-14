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
        Rand.seed(x + 1);
    }

    int N = 5;
    int M = 10;
    int B = 5;
    printf("%d %d %d\n", N, M, B);
    for (int i = 1; i <= N; i ++) {
        int x = Rand() % B;
        printf("%x", x);
    }
    printf("\n");
    for (int i = 1; i <= M; i ++) {
        int x = Rand() % B;
        int s = Rand() % ((1 << B) - 1) + 1;
        printf("%x ", x);
        for (int j = 0; j < B; j ++) {
            if (s >> j & 1) {
                printf("%x", j);
            }
        }
        printf("\n");
    }
    return 0;
}
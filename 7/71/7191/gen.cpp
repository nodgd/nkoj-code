#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;
int ins[MAX_N];

int main() {
    mt19937 Rand;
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

    int N = 40;
    int M = 40;
    printf("%d\n", N);
    for (int i = 2; i <= N; i ++) {
        int j = Rand() % (i - 1) + 1;
        printf("%d %d\n", i, j);
    }
    printf("%d\n", M);
    for (int i = 1; i <= N; i ++) {
        int x = Rand() % N + 1;
        printf("%d %d\n", ins[x] + 1, x);
        ins[x] ^= 1;
    }
    return 0;
}
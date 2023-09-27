#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;

const int MAX_N = 200000 + 5;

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
        Rand.seed(x);
    }

    int T = 11;
    int N = 100000;
    int A = 1e5;
    printf("%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        printf("%d\n", N);
        for (int i = 2; i <= N; i ++) {
            int j = Rand() % (i - 1) + 1;
            printf("%d %d\n", i, j);
        }
        for (int i = 1; i <= N; i ++) {
            int a = Rand() % A + 1;
            int b = Rand() % A + 1;
            printf("%d %d\n", a, b);
        }
    }
    return 0;
}
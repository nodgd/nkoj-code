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
        Rand.seed(x);
    }

    int N = 5;
    int A = 10;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int x = Rand() % (A * 2 + 1) - A;
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        int x = Rand() % (A * 2 + 1) - A;
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    return 0;
}
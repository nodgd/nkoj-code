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

    int N = 1000;
    int Q = 1000;
    int X = 1000000000;

    printf("%d %d\n", N, Q);
    printf("\n");
    for (int i = 1; i <= N; i ++) {
        int x = Rand() % (X * 2 + 1) - X;
        int y = Rand() % (X * 2 + 1) - X;
        printf("%d %d\n", x, y);
    }
    printf("\n");
    for (int i = 1; i <= Q; i ++) {
        int x, y;
        do {
            x = Rand() % (X * 2 + 1) - X;
            y = Rand() % (X * 2 + 1) - X;
        } while (!x && !y);
        printf("%d %d\n", x, y);
    }
    return 0;
}
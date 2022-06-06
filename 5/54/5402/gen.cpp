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

    int N = 500000;
    int A = 500000;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int a = Rand() % A + 1;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        int b = Rand() % A + 1;
        printf("%d%c", b, i < N ? ' ' : '\n');
    }
    for (int i = 2; i <= N; i ++) {
        int x = i;
        int y = Rand() % (i - 1) + 1;
        y = x >> 1;
        int c = Rand() % A + 1;
        int d = Rand() % A + 1;
        if (Rand() & 1) swap(x, y);
        printf("%d %d %d %d\n", x, y, c, d);
    }
    return 0;
}
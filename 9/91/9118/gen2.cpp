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

    freopen("datax.in", "w", stdout);
    int N = 500000;
    int M = 500000;
    printf("%d %d\n", N, M);
    static int a[500000 + 5];
    for (int i = 1; i <= N; i ++) {
        a[i] = i;
    }
    shuffle(a + 1, a + 1 + N, Rand);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int l, r;
        do {
            l = Rand() % N + 1;
            r = Rand() % N + 1;
        } while (l >= r);
        printf("%d %d\n", l, r);
    }
    return 0;
}
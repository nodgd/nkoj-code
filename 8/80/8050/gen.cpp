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

    int N = 100000;
    int M = 100000;
    int A = 1e9;
    freopen("datax.in", "w", stdout);
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int a = Rand() % (A + 1);
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int l = Rand() % N + 1;
        int r = Rand() % N + 1;
        if (l > r) swap(l, r);
        printf("%d %d\n", l, r);
    }
    return 0;
}
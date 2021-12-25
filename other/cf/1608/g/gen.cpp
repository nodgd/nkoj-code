#include <bits/stdc++.h>

using namespace std;

int main() {
    mt19937 Rand;
    if (1) {
        int x = time(0);
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        Rand.seed(x);
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
    }
    freopen("datax.in", "w", stdout);

    int N = 100000;
    int M = 1;
    int Q = 100000;
    int L = 100000;
    int Z = 3;
    printf("%d %d %d\n", N, M, Q);
    for (int i = 2; i <= N; i ++) {
        int j = Rand() % (i - 1) + 1;
        int z = 'a' + Rand() % Z;
        printf("%d %d %c\n", i, j, z);
    }
    for (int i = 1; i <= M; i ++) {
        int l = Rand() % L + 1;
        for (int j = 1; j <= l; j ++) {
            int z = 'a' + Rand() % Z;
            printf("%c", z);
        }
        printf("\n");
    }
    for (int i = 1; i <= Q; i ++) {
        int u = Rand() % N + 1;
        int v = Rand() % N + 1;
        while (u == v) v = Rand() % N + 1;
        int l = Rand() % M + 1;
        int r = Rand() % M + 1;
        if (l > r) swap(l, r);
        printf("%d %d %d %d\n", u, v, l, r);
    }
    return 0;
}
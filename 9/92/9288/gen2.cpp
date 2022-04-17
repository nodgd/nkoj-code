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
    int N = 100;
    int L = 10;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int l = Rand() % (L << 1 | 1) - L;
        int r = Rand() % (L << 1 | 1) - L;
        if (l > r) swap(l, r);
        printf("%d %d\n", l, r);
    }
    return 0;
}
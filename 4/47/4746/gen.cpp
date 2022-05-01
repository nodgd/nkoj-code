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
    int N = 3000;
    int K = 10;
    int Q = 100;
    int X = 1000000000;
    int T = 1000000000;
    printf("%d %d %d\n", N, K, Q);
    for (int i = 1; i <= N; i ++) {
        int x = Rand() % X + 1;
        int c = Rand() % K + 1;
        int l = Rand() % T + 1;
        int r = Rand() % T + 1;
        if (l > r) swap(l, r);
        printf("%d %d %d %d\n", x, c, l, r);
    }
    for (int i = 1; i <= Q; i ++) {
        int x = Rand() % X + 1;
        int t = Rand() % T + 1;
        printf("%d %d\n", x, t);
    }
    return 0;
}
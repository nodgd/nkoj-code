#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand;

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

    int N = 30;
    int A = 1e9;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int a = Rand() % (A / 10 + 1);
        int b = A - Rand() % (A / 10 + 1);
        if (i < N ^ a < b) swap(a, b);
        printf("%d %d\n", a, b);
    }
    return 0;
}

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

    int n = 5 + Rand() % 9;
    int m = Rand() % n + 1;
    int v = 2;
    for (int i = 1; i <= n; i ++) {
        int x = Rand() % v + 1;
        printf("%d", x);
    }
    printf("\n%d\n", m);
    return 0;
}
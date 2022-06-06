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
    int N = 7;
    int V = 7;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int x = Rand() % V + 1;
        int y = Rand() % V + 1;
        int z = Rand() % V + 1;
        printf("%d %d %d\n", x, y, z);
    }
    return 0;
}
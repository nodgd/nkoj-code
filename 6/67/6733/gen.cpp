#include <bits/stdc++.h>

using namespace std;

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
        srand(x);
        for (int i = 1; i < 1e9; i += rand());
    }
    
    freopen("datax.in", "w", stdout);
    int N = 3000;
    int A = 1e5;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int a = (rand() << 15 | rand()) % (A * 2 + 1) - A;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        int b = (rand() << 15 | rand()) % (A * 2 + 1) - A;
        printf("%d%c", b, i < N ? ' ' : '\n');
    }
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        printf("%d %d\n", i, j);
    }
    return 0;
}
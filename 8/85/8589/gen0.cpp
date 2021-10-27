#include <bits/stdc++.h>

using namespace std;


int main() {
    {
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
    }
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    
    int N = 200000;
    int Q = 2000000;
    int A = 1e6;
    printf("%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        int x = (rand() << 15 | rand()) % (A + 1);
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= Q; i ++) {
        int k = (rand() << 15 | rand()) % N + 1;
        int m = (rand() << 15 | rand());
        printf("%d %d\n", k, m);
    }
    return 0;
}
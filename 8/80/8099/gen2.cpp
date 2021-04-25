#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int a[MAX_N << 2], c[MAX_N << 2];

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
    int N = 100;
    for (int i = 1; i <= N * 4; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        a[i] = a[j], a[j] = i;
    }
    for (int i = 1, j = 1; i <= N * 4; i += 4, j ++) {
        c[a[i]] = c[a[i + 1]] = c[a[i + 2]] = c[a[i + 3]] = j;
    }
    printf("%d\n", N);
    for (int i = 1; i <= N * 4; i ++) {
        printf("%d%c", c[i], i < N * 4 ? ' ' : '\n');
    }
    return 0;
}
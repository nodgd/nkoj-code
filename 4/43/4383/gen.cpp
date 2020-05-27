#include <bits/stdc++.h>

using namespace std;

int a[30005];

int main() {
    {
        int x = 0;
        FILE* f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        srand(x);
        for (int i = 0; i < 1e9; i += rand());
    }
    freopen("datax.in", "w", stdout);
    int N = 6;
    int M = 8;
    int K = N / 2;
    int Z = 5;
    printf("%d %d %d\n", N, M, K);
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        a[i] = a[j];
        a[j] = i;
    }
    for (int i = 1; i <= M; i ++) {
        int x, y;
        if (i < N) {
            x = a[i + 1];
            y = a[(rand() << 15 | rand()) % i + 1];
        } else {
            do {
                x = (rand() << 15 | rand()) % N + 1;
                y = (rand() << 15 | rand()) % N + 1;
            } while (x == y);
        }
        int z = (rand() << 15 | rand()) % Z + 1;
        printf("%d %d %d\n", x, y, z);
    }
    return 0;
}
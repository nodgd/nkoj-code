#include <bits/stdc++.h>

using namespace std;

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
    int N = 4;
    int M = 4;
    int Q = 4;
    int Z = 8;
    int K = 40;
    printf("%d %d %d\n", N, M, Q);
    for (int i = 2; i <= N; i ++) {
        int j = max(1, i - 1 - rand() % 5);
        int z = (rand() << 15 | rand()) % Z;
        printf("%d %d %d\n", i, j, z);
    }
    printf("\n");
    for (int i = 1; i <= M; i ++) {
        int x = (rand() << 15 | rand()) % N + 1;
        int y = (rand() << 15 | rand()) % N + 1;
        int z = (rand() << 15 | rand()) % Z;
        printf("%d %d %d\n", x, y, z);
    }
    printf("\n");
    for (int i = 1; i <= Q; i ++) {
        int x = (rand() << 15 | rand()) % N + 1;
        int y = (rand() << 15 | rand()) % N + 1;
        int l = (rand() << 15 | rand()) % M + 1;
        int r = (rand() << 15 | rand()) % M + 1;
        swap(l, l > r ? r : l);
        r = min(r, l + K - 1);
        printf("%d %d %d %d\n", x, y, l, r);
    }
    return 0;
}
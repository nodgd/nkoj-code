#include <bits/stdc++.h>

using namespace std;

int f[100000 + 5];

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
    int N = 8;
    int V = 10;
    int M = rand() % N + 1;
    int K = rand() % (N + 1);
    printf("%d %d %d\n", N, M, K);
    for (int i = 1; i <= N; i ++) {
        int x = rand() % (V + 1);
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    for (int k = 1; k <= 2; k ++) {
        int A = rand() % (N + 1 - K) + K;
        printf("%d\n", A);
        for (int i = 1, j; i <= A; i ++) {
            do {
                j = rand() % N + 1;
            } while (f[j] & k);
            printf("%d%c", j, i < A ? ' ' : '\n');
            f[j] |= k;
        }
    }
    return 0;
}
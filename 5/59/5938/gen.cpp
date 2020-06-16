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
        srand(x);
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
    }
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int N = 100000;
    int M = 100000;
    long long W = 1e13;
    printf("%d %d %lld\n", N, M, W);
    for (int i = 2; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % (i - 1) + 1;
        j = max(1, i - 1 - rand() % 5);
        if (i % (N / 4) == 0) j = 1;
        long long w = ((long long)(rand() << 15 | rand()) << 15 | rand()) % W;
        printf("%d %d %lld\n", i, j, w);
    }
    for (int i = 1; i <= M; i ++) {
        int k = (rand() << 15 | rand()) % (N - 1);
        long long w = ((long long)(rand() << 15 | rand()) << 15 | rand()) % W;
        printf("%d %lld\n", k, w);
    }
    return 0;
}
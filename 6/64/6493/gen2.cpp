#include <bits/stdc++.h>

using namespace std;

int a[200000 + 5];

int main() {
    {
        int t = 0;
        FILE* f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &t);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", t + 1);
        fclose(f);
        srand(t);
    }
    freopen("datax.in", "w", stdout);
    int N = 10;
    int M = 10;
    int A = 10;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        a[i] = (rand() << 15 | rand()) % A + 1;
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }

    for (int i = 1; i <= M; i ++) {
        int l = (rand() << 15 | rand()) % N + 1;
        int r = (rand() << 15 | rand()) % N + 1;
        if (l > r) swap(l, r);
        printf("%d %d\n", l, r);
    }
    return 0;
}
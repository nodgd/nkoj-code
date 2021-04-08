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
        for (int i = 1; i < 1e9; i += rand());
    }
    freopen("datax.in", "w", stdout);
    int N = 100000;
    int M = 100000;
    int V = 100000;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int a = (rand() << 15 | rand()) % V + 1;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int op = rand() % 2;
        int l = (rand() << 15 | rand()) % N + 1;
        int r = (rand() << 15 | rand()) % N + 1;
        if (l > r) swap(l, r);
        int x = (rand() << 15 | rand()) % V + 1;
        int y = (rand() << 15 | rand()) % V + 1;
        printf("%d %d %d %d %d\n", op, l, r, x, y);
    }
    return 0;
}
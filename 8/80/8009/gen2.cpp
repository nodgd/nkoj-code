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
        for (int i = 1; i <= 1e9; i += rand());
    }
    freopen("datax.in", "w", stdout);

    int N = 100000;
    int Q = 100000;
    int X = (1 << 24) - 1;
    printf("%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        int a = (rand() << 15 | rand()) % X + 1;
        int b = (rand() << 15 | rand()) % X + 1;
        printf("%d %d\n", a, b);
    }
    for (int i = 1; i <= Q; i ++) {
        int l = (rand() << 15 | rand()) % N + 1;
        int r = (rand() << 15 | rand()) % N + 1;
        if (l > r) swap(l, r);
        int c = (rand() << 15 | rand()) % X + 1;
        int d = (rand() << 15 | rand()) % X + 1;
        printf("%d %d %d %d\n", l, r, c, d);
    }
    return 0;
}
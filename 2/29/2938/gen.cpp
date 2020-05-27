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
    int N = 1000;
    int M = 1000;
    int X = 40000;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int x0 = (rand() << 15 | rand()) % (X << 1 | 1) - X;
        int y0 = (rand() << 15 | rand()) % (X << 1 | 1) - X;
        int x1 = (rand() << 15 | rand()) % (X << 1 | 1) - X;
        int y1 = (rand() << 15 | rand()) % (X << 1 | 1) - X;
        swap(x0, x0 > x1 ? x1 : x0);
        swap(y0, y0 > y1 ? y1 : y0);
        int d = (rand() << 15 | rand()) % max(1, X / 1000);
        if (rand() % 2) {
            x1 = min(x1, x0 + d);
        } else {
            y1 = min(y1, y0 + d);
        }
        printf("%d %d %d %d\n", x0, y0, x1, y1);
    }
    printf("%d\n", M);
    for (int i = 1; i <= M; i ++) {
        int r = (rand() << 15 | rand()) % (X + 1);
        printf("%d\n", r);
    }
    return 0;
}
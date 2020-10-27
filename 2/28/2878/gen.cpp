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
    int N = 5;
    int X = 10;
    int n = 0;
    printf("%d E\n", N);
    for (int i = 1; i <= N; i ++) {
        int x = (rand() << 15 | rand()) % (X + X + 1) - X;
        int y = (rand() << 15 | rand()) % (X + X + 1) - X;
        if (i == 1 || rand() & 2) {
            n ++;
            printf("A %d %d\n", x, y);
        } else {
            int l = (rand() << 15 | rand()) % n + 1;
            int r = (rand() << 15 | rand()) % n + 1;
            if (l > r) swap(l, r);
            printf("Q %d %d %d %d\n", x, y, l, r);
        }
    }
    return 0;
}
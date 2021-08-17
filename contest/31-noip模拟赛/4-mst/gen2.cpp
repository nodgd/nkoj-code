#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50000 + 5;

int N, x[MAX_N], y[MAX_N], z[MAX_N];

void gen3(int l, int r, int xl, int xr, int yl, int yr, int zl, int zr) {
    for (int i = l; i <= r; i ++) {
        x[i] = (rand() << 15 | rand()) % (xr - xl + 1) + xl;
        y[i] = (rand() << 15 | rand()) % (yr - yl + 1) + yl;
        z[i] = (rand() << 15 | rand()) % (zr - zl + 1) + zl;
    }
}
void gen2(int l, int r, int xl, int xr, int yl, int yr, int zl, int zr) {
    int n = (r - l + 1) / 40;
    int d = (xr - xl) / 100;
    for (int i = 0; i < 40; i ++) {
        int xi = (rand() << 15 | rand()) % (xr - xl - d + 1) + xl;
        int yi = (rand() << 15 | rand()) % (yr - yl - d + 1) + yl;
        int zi = (rand() << 15 | rand()) % (zr - zl - d + 1) + zl;
        gen3(l + n * i, l + n * (i + 1) - 1, xi, xi + d, yi, yi + d, zi, zi + d);
    }
}
void gen1(int l, int r, int xl, int xr, int yl, int yr, int zl, int zr) {
    int n = (r - l + 1) / 25;
    int d = (xr - xl) / 100;
    for (int i = 0; i < 25; i ++) {
        int xi = (rand() << 15 | rand()) % (xr - xl - d + 1) + xl;
        int yi = (rand() << 15 | rand()) % (yr - yl - d + 1) + yl;
        int zi = (rand() << 15 | rand()) % (zr - zl - d + 1) + zl;
        gen2(l + n * i, l + n * (i + 1) - 1, xi, xi + d, yi, yi + d, zi, zi + d);
    }
}

int main() {
    if (1) {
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

    freopen("data/10.in", "w", stdout);
    N = 50000;
    int X = 1e8;
    gen1(1, N, -X, X, -X, X, -X, X);
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        // z[i] = 0;
        printf("%d %d %d\n", x[i], y[i], z[i]);
    }
    return 0;
}
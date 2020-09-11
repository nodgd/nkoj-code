#include <bits/stdc++.h>

using namespace std;

const int N = 2000;

char f[N + 5][N + 5];

int main() {
    for (int i = 500000 - 1; ; i --) {
        bool ok = true;
        for (int j = 2; j * j <= i; j ++) {
            if (i % j == 0) {
                ok = false;
                break;
            }
        }
        if (ok) {
            printf("::%d\n", i);
            return 0;
        }
    }
    for (int x = 1; x <= N; x ++) {
        f[x][0] = f[0][x] = f[x][x] = 1;
    }
    double t = sqrt(1.25) + 0.5;
    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y < x; y ++) {
            char ok = 0;
            for (int t = 1; t <= x && !ok; t ++) {
                ok |= !f[x - t][y];
            }
            for (int t = 1; t <= y && !ok; t ++) {
                ok |= !f[x][y - t];
                ok |= !f[x - t][y - t];
            }
            f[x][y] = f[y][x] = ok;
            if (!ok) {
                printf("x=%d y=%d y*t=%.3lf\n", x, y, y * t);
                assert(x == (int) ceil(y * t));
            }
        }
    }
    return 0;
}
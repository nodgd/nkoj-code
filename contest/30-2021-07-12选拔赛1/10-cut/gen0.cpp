#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(12345);
    for (int i = 1; i < 1e9; i += rand());

    for (int P = 0; P <= 0; P ++) {
        int N, M, S, T;
        N = 50, M = 200;
        S = 1, T = N;

        char fn[100];
        sprintf(fn, "data/sample.in");
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d %d %d %d\n", N, M, S, T);
        for (int i = 1; i <= M; i ++) {
            int x, y, z;
            if (i < N) x = i, y = i + 1;
            else do x = rand() % N + 1, y = rand() % N + 1; while (x == y);
            z = rand() << 17 ^ rand() ^ 11 ^ rand(), z &= 0xfffff;
            fprintf(f, "%d %d %d\n", x, y, z);
        }
        fclose(f);

        sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", P, P);
        system(fn);
    }
    return 0;
}
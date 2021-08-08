#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(12345);
    for (int i = 1; i < 1e9; i += rand());

    for (int P = 1; P <= 10; P ++) {
        int N, M, S, T;
        if (P == 1) N = 10, M = 16;
        else if (P == 2) N = 12, M = 22;
        else N = 100, M = 5000;
        S = 1, T = N;

        char fn[100];
        sprintf(fn, "data/%d.in", P);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d %d %d %d\n", N, M, S, T);
        for (int i = 1; i <= M; i ++) {
            int x, y, z;
            if (i < N) x = i, y = i + 1;
            else do x = rand() % N + 1, y = rand() % N + 1; while (x == y);
            z = rand() << 17 ^ rand() ^ 11 ^ rand(), z &= 0x7fffffff;
            if (P <= 2) z &= 0xffff;
            else if (P <= 5) z &= 0xfff;
            else if (P <= 7) z &= 0xfffff;
            fprintf(f, "%d %d %d\n", x, y, z);
        }
        fclose(f);

        sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", P, P);
        system(fn);
    }
    return 0;
}
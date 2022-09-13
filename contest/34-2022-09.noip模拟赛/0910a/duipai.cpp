#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, a[MAX_N];

int main() {
    system("g++ my-1.cpp -o my-1.exe -O2");
    system("g++ my-baoli.cpp -o my-baoli.exe -O2");
    for (N = 2; N <= 8; N ++) {
        for (int i = 1; i <= N; i ++) a[i] = i;
        int P = 0;
        do {
            fprintf(stderr, "N=%d, P=%d\n", N, ++ P);
            FILE *f = fopen("datax.in", "w");
            fprintf(f, "%d\n", N);
            for (int i = 1; i <= N; i ++) {
                fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
            }
            fclose(f);
            system("my-1.exe < datax.in > my-1.out");
            system("my-baoli.exe < datax.in > my-baoli.out");
            if (system("fc my-1.out my-baoli.out")) {
                exit(0);
            }
        } while (next_permutation(a + 1, a + 1 + N));
    }
    return 0;
}
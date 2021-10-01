#include <bits/stdc++.h>

using namespace std;


int main() {
    srand(time(0));
    for (int I = 1; I <= 4; I ++) {
        int N = 20 * pow(10, I);
        int T = 400000 / N;
        T = min(T, 10 - 1);
        int X = 1e6;
        static char fn[100];
        sprintf(fn, "%d.in", I);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d\n", T + 1);
        for (int i = 1; i <= T + 1; i ++) {
            int n = (rand() << 15 | rand()) % N;
            if (i % T == 1) n = N >> 1;
            if (i == T) n = N;
            fprintf(f, "%d\n", n);
            for (int j = 1; j <= n; j ++) {
                int x = (rand() << 15 | rand()) % (X * 2 + 1) - X;
                fprintf(f, "%d%c", x, j < n ? ' ' : '\n');
            }
        }
        fclose(f);

        sprintf(fn, "my-1.exe < %d.in > %d.out", I, I);
        system(fn);
    }
    return 0;
}
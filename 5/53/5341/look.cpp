#include <bits/stdc++.h>

using namespace std;

int main() {
    static char fn[100];
    for (int T = 1; T <= 100; T ++) {
        sprintf(fn, "data/%02d.in", T);
        FILE *f = fopen(fn, "r");
        if (f) {
            int x = 0;
            fscanf(f, "%d", &x);
            printf("T=%2d, x=%10d\n", T, x);
            fclose(f);

            sprintf(fn, "std.exe data/%02d.in data/%02d.out", T, T);
            system(fn);
        }
    }
    return 0;
}
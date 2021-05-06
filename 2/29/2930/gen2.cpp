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
    int T, N, A, C, Mx, My, Sx, Sy;
    char Ty;

    N = 7;
    T = 1000;
    A = (rand() << 30 ^ rand() << 15 | rand()) & 0x7fffffff;
    C = (rand() << 30 ^ rand() << 15 | rand()) & 0x7fffffff;
    Mx = (rand() << 30 ^ rand() << 15 | rand()) & 0x7fffffff;
    My = (rand() << 30 ^ rand() << 15 | rand()) & 0x7fffffff;
    
    Mx = My = 10;

    Mx %= 65537, My %= 65537;
    Sx = (rand() << 30 ^ rand() << 15 | rand()) & 0x7fffffff;
    Sy = (rand() << 30 ^ rand() << 15 | rand()) & 0x7fffffff;
    Ty = 'A';
    
    FILE *f = fopen("datax.in", "w");
    fprintf(f, "%d %d\n", T, N);
    fprintf(f, "%d %d %d %d %d %d %c\n", A, C, Mx, My, Sx, Sy, Ty);
    fclose(f);
    return 0;
}
#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(12345);
    for (int i = 1; i <= 1e9; i += rand());
    for (int P = 1; P <= 20; P ++) {
        int T, N, A, C, Mx, My, Sx, Sy;
        char Ty;
        N = 1 <= P && P <= 2 ? 5 :
            8 <= P && P <= 9 ? 6 :
            14 <= P && P <= 16 ? 6 :
            7;
        T = 1 <= P && P <= 2 ? 5 :
            P == 3 ? 1 :
            4 <= P && P <= 5 ? 20 :
            8 <= P && P <= 9 ? 1000 :
            1000000;
        A = (rand() << 30 ^ rand() << 15 | rand()) & 0x7fffffff;
        C = (rand() << 30 ^ rand() << 15 | rand()) & 0x7fffffff;
        Mx = (rand() << 30 ^ rand() << 15 | rand()) & 0x7fffffff;
        My = (rand() << 30 ^ rand() << 15 | rand()) & 0x7fffffff;
        Mx %= 65537, My %= 65537;
        Sx = (rand() << 30 ^ rand() << 15 | rand()) & 0x7fffffff;
        Sy = (rand() << 30 ^ rand() << 15 | rand()) & 0x7fffffff;
        Ty = 8 <= P && P <= 13 ? 'B' : 'A';
        
        static char fn[100];
        sprintf(fn, "data/data%d.in", P);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d %d\n", T, N);
        fprintf(f, "%d %d %d %d %d %d %c\n", A, C, Mx, My, Sx, Sy, Ty);
        fclose(f);
    }
    return 0;
}
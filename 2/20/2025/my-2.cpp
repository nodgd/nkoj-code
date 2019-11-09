#include <bits/stdc++.h>

int K, F[16][16][16][16][16];

int main() {
    scanf("%d", &K);
    for (int a = 0; a < 16; a ++)
    for (int b = 0; b < 16; b ++)
    for (int c = 0; c < 16; c ++)
    for (int d = 0; d < 16; d ++) 
    for (int e = 0; e < 16; e ++) 
    for (int f = 0; f < 16; f ++)
    for (int g = 0; g < 16; g ++) {
        if (F[a][b][c][d][e] & 1 << 0 ||
            F[a][b][c][d][f] & 1 << 1 ||
            F[a][b][c][d][g] & 1 << 2 ||
            F[a][b][c][e][f] & 1 << 3 ||
            F[a][b][c][e][g] & 1 << 4 ||
            F[a][b][c][f][g] & 1 << 5 ||
            F[a][b][d][e][f] & 1 << 6 ||
            F[a][b][d][e][g] & 1 << 7 ||
            F[a][b][d][f][g] & 1 << 8 ||
            F[a][b][e][f][g] & 1 << 9 ||
            F[a][c][d][e][f] & 1 << 10 ||
            F[a][c][d][e][g] & 1 << 11 ||
            F[a][c][d][f][g] & 1 << 12 ||
            F[a][c][e][f][g] & 1 << 13 ||
            F[a][d][e][f][g] & 1 << 14 ||
            F[b][c][d][e][f] & 1 << 15 ||
            F[b][c][d][e][g] & 1 << 16 ||
            F[b][c][d][f][g] & 1 << 17 ||
            F[b][c][e][f][g] & 1 << 18 ||
            F[b][d][e][f][g] & 1 << 19 ||
            F[c][d][e][f][g] & 1 << 20
        ) continue;
        if (-- K == 0) {
            printf("%x%x%x%x%x%x%x\n", a, b, c, d, e, f, g);
            return 0;
        }
        F[a][b][c][d][e] |= 1 << 0;
        F[a][b][c][d][f] |= 1 << 1;
        F[a][b][c][d][g] |= 1 << 2;
        F[a][b][c][e][f] |= 1 << 3;
        F[a][b][c][e][g] |= 1 << 4;
        F[a][b][c][f][g] |= 1 << 5;
        F[a][b][d][e][f] |= 1 << 6;
        F[a][b][d][e][g] |= 1 << 7;
        F[a][b][d][f][g] |= 1 << 8;
        F[a][b][e][f][g] |= 1 << 9;
        F[a][c][d][e][f] |= 1 << 10;
        F[a][c][d][e][g] |= 1 << 11;
        F[a][c][d][f][g] |= 1 << 12;
        F[a][c][e][f][g] |= 1 << 13;
        F[a][d][e][f][g] |= 1 << 14;
        F[b][c][d][e][f] |= 1 << 15;
        F[b][c][d][e][g] |= 1 << 16;
        F[b][c][d][f][g] |= 1 << 17;
        F[b][c][e][f][g] |= 1 << 18;
        F[b][d][e][f][g] |= 1 << 19;
        F[c][d][e][f][g] |= 1 << 20;
    }
    return 0;
}
#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(9620);
int pid;
char fn[100];

int T, P;
int F, X, Y, Z;

int main() {
    FILE *f = fopen("1.in", "w");
    T = 20;
    fprintf(f, "%d\n", T);
    P = 998244353;
    for (int tid = 1; tid <= T; tid ++) {
        X = Rand() % (P - 4) + 2;
        Y = Rand() % (P - 4) + 2;
        Z = Rand() % (P - 4) + 2;
        F = Rand() % P;
        fprintf(f, "%d %d %d %d\n", F, X, Y, Z);
    }
    fclose(f);
    return 0;
}
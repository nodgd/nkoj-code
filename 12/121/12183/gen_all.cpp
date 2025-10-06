#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0xCF1797F);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5;

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    int Q = N;
    int W = 1e9;
    fprintf(fin, "%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        int e = Rand() % W + 1;
        fprintf(fin, "%d%c", e, i < N ? ' ' : '\n');
    }
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.25) j = i - 1;
        if (i > N * 0.50) j = i - 1 - Rand() % 10;
        if (i > N * 0.75) j = Rand() % (i - 1) + 1;
        int c = Rand() % W + 1;
        int t = Rand() % W + 1;
        fprintf(fin, "%d %d %d %d\n", i, j, c, t);
    }
    for (int i = 1; i <= Q; i ++) {
        int v = Rand() % W + 1;
        int x = Rand() % N + 1;
        fprintf(fin, "%d %d\n", v, x);
    }
    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(2e5);
    return 0;
}
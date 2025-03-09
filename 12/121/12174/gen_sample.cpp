#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x121b);
int pid;
char fn[1000];

void gen_one(int N, int M) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    fprintf(fin, "%d %d\n", N, M);
    int W = 1e9;
    for (int i = 2; i <= N; i ++) {
        int u, v, w;
        u = Rand() % (i - 1) + 1;
        v = i;
        w = Rand() % W + 1;
        fprintf(fin, "%d %d %d\n", u, v, w);
    }
    static int a[100000 + 5];
    for (int i = 1; i <= M; i ++) {
        a[i] = Rand() % N + 1;
        if (i > 1 && Rand() % 100 == 0) {
            a[i] = a[Rand() % (i - 1) + 1];
        }
        fprintf(fin, "%d%c", a[i], i < M ? ' ' : '\n');
    }
    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(100, 100);
    gen_one(1e5, 1e5);
}
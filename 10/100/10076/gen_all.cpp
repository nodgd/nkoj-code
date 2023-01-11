#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x100b);
int pid;
char fn[1000];

const int MAX_N = 500000 + 5;

int N, M;
int a[MAX_N], b[MAX_N];

void gen(int N_, int A = 0) {
    N = M = N_;
    if (++ pid & 1) {
        (Rand() & 1 ? N : M) -= Rand() % (N / 10);
    }
    if (!A) A = N_;
    sprintf(fn, "data/%d.in", pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int x = Rand() % A + 1;
        fprintf(f, "%d%c", x, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int x = Rand() % A + 1;
        fprintf(f, "%d%c", x, i < M ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen(20);
    gen(20);

    gen(100);
    gen(100);

    gen(5000);
    gen(5000);

    gen(500000, 20);
    gen(500000, 20);

    gen(500000);
    gen(500000);

    return 0;
}
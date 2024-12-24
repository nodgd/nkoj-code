#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11877);
int pid;
char fn[1000];

const int MAX_N = 2000 + 5;

void gen_one(int N, int M, double R) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static int a[MAX_N];
    if (N == 2000) for (; N > 2 && Rand() % 3; N --);
    if (M == 2000) for (; M > 1 && Rand() % 3; M --);

    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % M + 1;
    }
    for (int i = 1, j; i <= N * R; i ++) {
        do {
            j = Rand() % N + 1;
        } while (a[j] == -1);
        a[j] = -1;
    }

    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(2, 1, 0.5);
    gen_one(2, 1, 1.0);
    gen_one(2, 2000, 0.5);
    gen_one(2, 2000, 1.0);
    gen_one(2000, 1, 0.5);
    gen_one(2000, 1, 0.99);
    gen_one(2000, 2000, 0.01);
    gen_one(2000, 2000, 0.30);
    gen_one(2000, 2000, 0.70);
    gen_one(2000, 2000, 0.99);
    return 0;
}
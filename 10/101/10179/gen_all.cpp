#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10179);
int pid;
char fn[100];

const int MAX_N = 100000 + 5;

int N, a[MAX_N];

void gen_one(int N_, int A) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_;
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % A + 1;
    }
    if (A = 5e5) {
        for (int i = 1; i <= 5; i ++) {
            int j = Rand() % N + 1;
            a[j] = 0;
        }
    }
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10, 10);
    gen_one(1000, 1e5);
    gen_one(1000, 1e5);
    gen_one(1000, 1e5);

    gen_one(1e5, 1e5);
    gen_one(1e5, 1e5);
    gen_one(1e5, 1e5);
    gen_one(1e5, 1e5);
    gen_one(1e5, 1e5);

    gen_one(1e5, 5e5);
}
#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11619);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static int a[MAX_N];
    int n = N;
    if (pid >= 2) n = N / (pid * pid - 3);
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % n + 1;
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
    gen_one(1e5);
    gen_one(2e5);
    gen_one(2e5);
    gen_one(2e5);
    gen_one(2e5);
}
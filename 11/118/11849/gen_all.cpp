#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11849);
int pid;
char fn[1000];

void gen_one(int N, int M) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N -= Rand() % (N / 10);
    if (M == 1e9) M -= Rand() % (M / 3);
    fprintf(f, "%d %d\n", N, M);
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}
int main() {
    gen_one(50, 0);
    gen_one(50, 1);
    gen_one(50, 1e9);
    gen_one(1e3, 1e9);
    gen_one(1e4, 1e9);

    gen_one(1e5, 1e9);
    gen_one(1e6, 1e9);
    gen_one(1e7, 1e9);
    gen_one(1e9, 1 << 29);
    gen_one(1e9, (1 << 29) - 1);
    return 0;
}
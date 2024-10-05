#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11648);
int pid;
char fn[1000];

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    if (N > 1e2) {
        N -= Rand() % (N / 10);
    }
    fprintf(f, "%d\n", N);
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1);
    gen_one(2);
    gen_one(3);
    gen_one(1e2);
    gen_one(1e3);

    gen_one(1e4);
    gen_one(1e5);
    gen_one(1e7);
    gen_one(1e8);
    gen_one(1e9);
}
#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11600);
int pid;
char fn[1000];

void gen_one(int N, int Ty = 0) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int M = 998244353;
    if (Ty) N -= Rand() % max(1, N / 20);
    fprintf(f, "%d %d\n", N, M);
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    pid = 100;
    gen_one(1);
    gen_one(2);
    gen_one(100);
    gen_one(100000, 1);

    pid = 0;
    gen_one(100, 1);
    gen_one(1000, 1);
    gen_one(10000, 1);
    gen_one(60000, 1);
    gen_one(100000, 1);
    gen_one(100000);
}

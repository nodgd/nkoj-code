#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12136);
int pid;
char fn[1000];

void gen_one(int N, double P) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int x = Rand() >> 1;
        fprintf(f, "%d", x <= INT_MAX * P);
    }
    fclose(f);
    
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1e6, 0.00);
    gen_one(1e6, 0.01);
    gen_one(1e6, 0.10);
    gen_one(1e6, 0.50);
    gen_one(1e6, 0.90);
    gen_one(1e6, 0.99);
    gen_one(1e6, 1.00);
}
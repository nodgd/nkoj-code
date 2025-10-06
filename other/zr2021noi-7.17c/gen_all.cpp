#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x717b);
int pid;
char fn[1000];

void gen_one(int N, int Ty = 0) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    fprintf(f, "%d\n", N);
    int P = 998244353;
    for (int i = 1; i <= N; i ++) {
        int x = Rand() % P;
        if (Ty == 1) x = 1;
        fprintf(f, "%d%c", x, i < N ? ' ' : '\n');
    }

    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10);
    gen_one(1e3);
    gen_one(1e3);
    gen_one(5e3);
    gen_one(5e3);

    gen_one(2e5, 1);
    gen_one(2e5, 1);
    gen_one(2e5);
    gen_one(2e5);
    gen_one(2e5);
}
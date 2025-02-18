#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12021);
int pid;
char fn[1000];

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int a, b;
    do {
        a = Rand() % N + 1;
        b = Rand() % N + 1;
        if (pid == 5) b = 1;
        if (pid == 4) a = b = 1;
    } while (b > a || a + b > N);
    fprintf(f, "%d %d %d\n", N, a, b);
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(2);
    gen_one(100);
    gen_one(100);
    gen_one(100);
    gen_one(100);

    gen_one(10e6);
    gen_one(12e6);
    gen_one(14e6);
    gen_one(17e6);
    gen_one(20e6);
}
#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11642);
int pid;
char fn[1000];

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    fprintf(f, "%d\n", N);
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(3);
    gen_one(4);
    gen_one(5);
    gen_one(6);
    gen_one(7);
    gen_one(10);
    gen_one(31);
    gen_one(100);
    gen_one(199);
    gen_one(500);
}
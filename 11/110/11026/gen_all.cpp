#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(11026);
int pid;
char fn[1000];

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    fprintf(f, "%d\n", N);
    int A = 1e9;
    for (int i = 1; i <= N; i ++) {
        int a = Rand() % (A + 1);
        int b = Rand() % (A + 1);
        fprintf(f, "%d %d\n", a, b);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(2);
    gen_one(3);
    gen_one(4);
    gen_one(10);
    gen_one(100);
    gen_one(1e3);
    gen_one(1e5);
    return 0;
}
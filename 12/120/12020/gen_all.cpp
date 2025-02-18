#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12020);
int pid;
char fn[1000];

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    fprintf(f, "%d\n", N);
    for (int i = 2; i <= N; i ++) {
        int j = Rand() % (i - 1) + 1;
        if (pid >= 3 && (~pid & 1)) {
            j = i - 1 - Rand() % 5;
            j = max(j, 1);
        }
        fprintf(f, "%d%c", j, i < N ? ' ' : '\n');
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10);
    gen_one(10);
    gen_one(100);
    gen_one(100);
    gen_one(1000);

    gen_one(1000);
    gen_one(1e4);
    gen_one(1e4);
    gen_one(1e5);
    gen_one(1e5);
}
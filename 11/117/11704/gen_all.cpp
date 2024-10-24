#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11704);
int pid;
char fn[1000];

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int M = 1e9;
    fprintf(f, "%d %d\n", N, M);
    set<int> sa;
    for (int i = 1; i <= N; i ++) {
        int a;
        do {
            a = Rand() % M + 1;
        } while (sa.count(a));
        sa.insert(a);
        fprintf(f, "%d%c", a, i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(20);
    gen_one(200);
    gen_one(2000);
    gen_one(20000);
    gen_one(200000);
    return 0;
}
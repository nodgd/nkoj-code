#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11708);
int pid;
char fn[1000];

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int M = N;
    if (pid == 1) N -= Rand() % 5 + 1;
    if (pid == 2) M -= Rand() % 5 + 1;
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int l = Rand() % M + 1;
        int r = Rand() % M + 1;
        if (Rand() % 100) {
            int ty = Rand() % 5 + 1;
            if (ty <= 3) l = -1;
            if (ty >= 3) r = -1;
        }
        if (l >= 1 && r >= 1 && l > r) swap(l, r);
        fprintf(f, "%d %d\n", l, r);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(100);
    gen_one(1000);
    gen_one(10000);
    gen_one(30000);
}
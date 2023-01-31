#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x231118b);
int pid;
char fn[100];


void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int T = 10;
    int n[20] = {};
    for (int i = 1; i <= T; i ++) {
        n[i] = Rand() % N + 1;
    }
    n[1] = N;
    n[2] = sqrt(N), n[2] = n[2] * n[2];
    n[3] = n[2] - 1;
    shuffle(n + 1, n + 1 + T, Rand);

    fprintf(f, "%d\n", T);
    for (int i = 1; i <= T; i ++) {
        fprintf(f, "%d\n", n[i]);
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1e5);
    gen_one(1e5);
    gen_one(1e5);
    gen_one(1e7);
    gen_one(1e7);
    gen_one(1e9);
    gen_one(1e9);
    gen_one(1e9);
    gen_one(1e9);
    gen_one(1e9);
    return 0;
}
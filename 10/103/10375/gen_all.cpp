#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x103cc);
int pid;
char fn[1000];

void gen_one(int N, int A, int B) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int a = Rand() % A + 1;
        fprintf(f, "%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        int b = Rand() % B + 1;
        fprintf(f, "%d%c", b, i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}


int main() {
    gen_one(18, 1e9, 1e9);
    gen_one(18, 1e9, 1e9);
    gen_one(1000, 1e9, 1e9);

    gen_one(1e5, 30, 1e9);
    gen_one(1e5, 30, 1e9);
    gen_one(1e5, 1e9, 30);
    gen_one(1e5, 1e9, 30);

    gen_one(1e5, 1e9, 1e9);
    // gen_one(1e5, 1e9, 1e9);
    // gen_one(1e5, 1e9, 1e9);
    return 0;
}
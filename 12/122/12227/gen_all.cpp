#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(12227);
int pid;
char fn[1000];
typedef long long i64;

void gen_one(int N, int A) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    fprintf(fin, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        i64 x = Rand() & (1ll << A) - 1;
        fprintf(fin, "%lld%c", x, i < N ? ' ' : '\n');
    }
    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1, 40);
    gen_one(10, 40);
    gen_one(100, 40);
    gen_one(500, 40);
    gen_one(500, 1);
    return 0;
}
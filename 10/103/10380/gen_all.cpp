#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x10380);
int pid;
char fn[1000];

const int P = 998244353;

void gen_one(int N, int K) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    if (K == 1e9) K -= Rand() % (K / 10);
    int p = Rand() % P;
    if (pid == 5) p = 499122177;
    int x = Rand() % (1 << N);
    fprintf(f, "%d %d %d %d\n", N, p, K, x);
    for (int i = 0; i < 1 << N; i ++) {
        int c = Rand() % P;
        if (pid == 6) c = 1;
        fprintf(f, "%d%c", c, i + 1 < 1 << N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}


int main() {
    gen_one(17, 20);
    gen_one(17, 1000);
    gen_one(1, 1e9);
    gen_one(8, 1e9);
    gen_one(17, 1e9);
    gen_one(17, 1e9);
    gen_one(17, 1e9);
    return 0;
}
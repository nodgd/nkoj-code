#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(11599);
int pid;
char fn[1000];

typedef long long i64;

void gen_one(i64 N, i64 M, int Ty = 1) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    set<pair<i64,i64>> ds;
    if (!Ty) {
        N = Rand() % N + 1;
        M = Rand() % M + 1;
    }
    
    if (Ty) N -= Rand() % max(1, (int)(N / 20));
    fprintf(f, "%llu %llu\n", N, M);
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1, 1);
    gen_one(4, 8);
    gen_one(8, 8);
    gen_one(20, 24);
    gen_one(28, 4);
    gen_one(28, 8);
    for (int i = 1; i <= 9; i ++) {
        i64 m = pow(10, i * 2);
        m -= Rand() % (m / 100) * 4;
        i64 n = max((Rand() % 7 + 1) * 4, (Rand() % 7 + 1) * 4);
        gen_one(n, m);
    }
    for (int i = 1; i <= 5; i ++) {
        gen_one(30, 1e18, 0);
    }
    return 0;
}

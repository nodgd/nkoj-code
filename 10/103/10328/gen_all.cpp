#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(10328);
int pid;
char fn[1000];

typedef long long i64;
const int MAX_N = 100 + 5;
i64 N, s[MAX_N];
int M;

void gen_one(i64 N_, int M_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, M = M_;
    fprintf(f, "%lld %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        s[i] = Rand() % N + 1;
        fprintf(f, "%lld%c", s[i], i < M ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1e9, 100);
    gen_one(1e9, 100);
    gen_one(1e18, 10);
    gen_one(1e18, 10);
    gen_one(1e18, 30);
    gen_one(1e18, 30);
    gen_one(1e18, 50);
    gen_one(1e18, 50);
    gen_one(1e18, 100);
    gen_one(1e18, 100);
}
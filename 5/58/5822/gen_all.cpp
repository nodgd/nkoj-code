#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(5822);
int pid;
char fn[1000];

typedef long long i64;

void gen_one(int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int N = pid == 1 || pid == 3 ? 100 : 233;
    i64 M = 1e18;
    M -= Rand() % (M / 10 * 9);
    fprintf(f, "%d %lld\n", N, M);

    int K = 1e5;
    if (Ty == 2) K = 0;
    else K -= Rand() % (K / 10 * 9);
    fprintf(f, "%d\n", K);
    set<i64> s;
    for (int i = 1; i <= K; i ++) {
        i64 x = Rand() % (M + 1);
        if (Ty == 0 && i == 1) x = 0;
        s.insert(x); 
        fprintf(f, "%lld%c", x, i < K ? ' ' : '\n');
    }
    fclose(f);

    sprintf(fn, "sthing.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(0);
    gen_one(0);
    gen_one(1);
    gen_one(1);
    gen_one(2);
    return 0;
}
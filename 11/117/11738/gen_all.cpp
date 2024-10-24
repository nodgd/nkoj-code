#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11738);
int pid;
char fn[1000];

void gen_one(int N, int M) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static set<pair<int,int>> ds;
    if (ds.count(make_pair(N, M))) {
        int n, m;
        do {
            n = N - Rand() % (N / 10);
            M = M - Rand() % (M / 10);
        } while (ds.count(make_pair(n, m)));
        N = n, M = m;
    }
    fprintf(f, "%d %d\n", N, M);
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1, 1);
    gen_one(10, 10);
    gen_one(100, 100);
    gen_one(1000, 1000);
    gen_one(10000, 10000);

    gen_one(100000, 100000);
    gen_one(100000, 100000);
    gen_one(100000, 100000);
    gen_one(100000, 100000);
    gen_one(100000, 100000);
    return 0;
}
#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x10502);
int sid, pid;
char fn[1000];

set<pair<int,int>> ds;

void gen_one(int N_) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    int N, M;
    N = N_;
    if (pid >= 15) {
        N -= Rand() % (N / 2);
    }
    M = Rand() % max(1, N / 18);
    M = N * pid / 18 - M;
    if (pid == 1) M = 1;
    if (pid == 14) M = N;
    
    fprintf(f, "%d %d\n", N, M);
    fclose(f);
    fprintf(stderr, "sid=%d,pid=%d,  N=%d,M=%d\n", sid, pid, N, M);

    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(20);
    gen_one(20);
    gen_one(20);
    gen_one(20);
    gen_one(20);
    gen_one(20);
    gen_one(20);
    gen_one(20);
    gen_one(20);
    gen_one(20);
    gen_one(20);
    gen_one(20);
    gen_one(20);
    gen_one(20);
    gen_one(20);
    gen_one(20);

    sid = 2, pid = 0;
    gen_one(50);
    gen_one(50);
    gen_one(50);
    gen_one(50);
    gen_one(50);
    gen_one(50);
    gen_one(50);
    gen_one(50);
    gen_one(50);
    gen_one(50);
    gen_one(50);
    gen_one(50);
    gen_one(50);
    gen_one(50);
    gen_one(50);
    gen_one(50);

    sid = 3, pid = 0;
    gen_one(150);
    gen_one(150);
    gen_one(150);
    gen_one(150);
    gen_one(150);
    gen_one(150);
    gen_one(150);
    gen_one(150);
    gen_one(150);
    gen_one(150);
    gen_one(150);
    gen_one(150);
    gen_one(150);
    gen_one(150);
    gen_one(150);
    gen_one(150);
    gen_one(150);
    gen_one(150);
}
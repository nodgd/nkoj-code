#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1019aa);
int sid, pid;
char fn[1000];

const int MAX_N = 200 + 5;

int N, M;
int a[MAX_N];

void gen_one(int N_, int M_, int Al, int Ar) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, M = M_;
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N + M; i ++) {
        a[i] = Rand() % (Ar - Al + 1) + Al;
        fprintf(f, "%d%c", a[i], i < N + M ? ' ' : '\n');
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

void gen_sample(string fname, int N_, int M_, int Al, int Ar) {
    sprintf(fn, "sample/%s.in", fname.c_str());
    FILE *f = fopen(fn, "w");

    N = N_, M = M_;
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N + M; i ++) {
        a[i] = Rand() % (Ar - Al + 1) + Al;
        fprintf(f, "%d%c", a[i], i < N + M ? ' ' : '\n');
    }
    fclose(f);

    sprintf(fn, "std.exe < sample/%s.in > sample/%s.out", fname.c_str(), fname.c_str());
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(1, 1, 1, 1);
    gen_one(1, 1, 100, 100);
    gen_one(1, 2, 1, 100);
    gen_one(1, 100, 1, 100);
    gen_one(1, 100, 90, 100);

    sid = 2, pid = 0;
    gen_one(1, 3, 1, 1);
    gen_one(3, 2, 1, 1);
    gen_one(95, 100, 1, 1);
    gen_one(100, 97, 1, 1);
    gen_one(100, 100, 1, 1);

    sid = 3, pid = 0;
    gen_one(1, 10, 1, 100);
    gen_one(8, 10, 1, 100);
    gen_one(10, 1, 1, 100);
    gen_one(10, 9, 1, 100);
    gen_one(10, 10, 1, 100);
    gen_one(10, 10, 90, 100);
    
    sid = 4, pid = 0;
    gen_one(1, 20, 1, 100);
    gen_one(16, 20, 1, 100);
    gen_one(20, 1, 1, 100);
    gen_one(20, 18, 1, 100);
    gen_one(20, 20, 1, 100);
    gen_one(20, 20, 90, 100);

    sid = 5, pid = 0;
    gen_one(1, 50, 1, 10);
    gen_one(10, 50, 1, 10);
    gen_one(45, 50, 1, 10);
    gen_one(50, 1, 1, 10);
    gen_one(50, 10, 1, 10);
    gen_one(50, 49, 1, 10);
    gen_one(50, 50, 1, 10);
    gen_one(50, 50, 8, 10);
    gen_one(50, 50, 10, 10);

    sid = 6, pid = 0;
    gen_one(1, 100, 1, 100);
    gen_one(11, 100, 1, 100);
    gen_one(92, 100, 1, 100);
    gen_one(100, 1, 1, 100);
    gen_one(100, 11, 1, 100);
    gen_one(100, 92, 1, 100);
    gen_one(100, 100, 1, 100);
    gen_one(100, 100, 90, 100);
    gen_one(100, 100, 100, 100);

    Rand.seed(0);
    gen_sample("luogu4", 20, 20, 1, 100);
    gen_sample("luogu5", 100, 100, 1, 100);
    return 0;
}
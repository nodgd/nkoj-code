#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10423);
int sid, pid;
char fn[1000];

const int MAX_N = 2000 + 5;

int N, M;

void gen_one(int N_, int M_) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_;
    if (M_ == 0) {
        N -= Rand() % (N / 10);
        M = Rand() % N + 1;
    } else {
        M = M_;
    }
    fprintf(f, "%d %d\n", N, M);
    fclose(f);

    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(5, 1);
    gen_one(7, 1);
    gen_one(8, 1);
    gen_one(9, 1);

    sid = 2, pid = 0;
    gen_one(12, 1);
    gen_one(16, 1);
    gen_one(18, 1);

    sid = 3, pid = 0;
    gen_one(50, 1);
    gen_one(66, 1);
    gen_one(70, 1);

    sid = 4, pid = 0;
    gen_one(70, 0);
    gen_one(70, 0);
    gen_one(70, 0);
    gen_one(70, 0);
    gen_one(70, 0);

    sid = 5, pid = 0;
    gen_one(300, 1);
    gen_one(300, 0);
    gen_one(300, 0);
    gen_one(300, 0);
    gen_one(300, 0);

    sid = 6, pid = 0;
    gen_one(2000, 1);
    gen_one(2000, 0);
    gen_one(2000, 0);
    gen_one(2000, 0);
    gen_one(2000, 0);

    return 0;
}
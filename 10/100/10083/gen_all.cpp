#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10083);
int pid;
char fn[100];

typedef long long i64;
const int MAX_N = 50 + 5;

int N;
i64 e[MAX_N];

void gen(int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_;
    int p = max(max(Rand(), Rand()), Rand());
    int M = 0;
    for (int i = 0; i < N; i ++) {
        e[i] = 0;
        for (int j = i + 1; j < N; j ++) {
            if (Rand() <= p) {
                e[i] |= 1ll << j;
                e[j] |= 1ll << i;
                M ++;
            }
        }
    }
    fprintf(f, "%d %d\n", N, M);
    for (int i = 0; i < N; i ++) {
        for (int j = i + 1; j < N; j ++) {
            if (e[i] >> j & 1) {
                fprintf(f, "%d %d\n", i + 1, j + 1);
            }
        }
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen(20);

    gen(24);
    gen(25);

    gen(37);
    gen(39);
    gen(40);

    gen(45);
    gen(46);
    gen(46);
    gen(46);
    return 0;
}
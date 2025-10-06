#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12220);
int pid;
char fn[1000];

const int MAX_N = 1000 + 5;

void gen_one(int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    static int p[MAX_N];
    int T = 10000 / N_;
    fprintf(fin, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int N = N_;
        for (; N > 5 && Rand() % 3; N --);
        fprintf(fin, "%d\n", N);
        for (int i = 1; i <= N; i ++) p[i] = i;
        if (N_ == 1000 && tid == 1) {
        } else {
            shuffle(p + 1, p + 1 + N, Rand);
        }
        for (int i = 1; i <= N; i ++) {
            fprintf(fin, "%d%c", p[i], i < N ? ' ' : '\n');
        }
    }
    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10);
    gen_one(100);
    gen_one(1000);
}
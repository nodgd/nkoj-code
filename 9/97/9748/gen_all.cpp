#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9748);
int pid;
char fn[100];

const int MAX_N = 80 + 5;

int N;
pair<int,int> e[MAX_N];

void gen(int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_;
    fprintf(f, "%d\n", N);
    for (int i = 2; i <= N; i ++) {
        int j = Rand() % (i - 1) + 1;
        fprintf(f, "%d %d\n", i, j);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.ans", pid, pid);
    system(fn);
}

int main() {my-
    for (int i = 1; i <= 100; i ++) {
        gen(min(i, 80));
    }
    return 0;
}
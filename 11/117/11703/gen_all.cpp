#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11703);
int pid;
char fn[1000];

void gen_one(int N, int Q, int M) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    if (pid == 2) N -= Rand() % 5 + 1;
    if (pid == 3) Q -= Rand() % 5 + 1;
    fprintf(f, "%d %d %d\n", N, M, Q);
    for (int i = 1; i <= N; i ++) {
        int a = Rand() % M + 1;
        fprintf(f, "%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= Q; i ++) {
        int x = Rand() % N + 1;
        int y = Rand() % M + 1;
        fprintf(f, "%d %d\n", x, y);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(20, 20, 5);
    gen_one(300, 300, 10);
    gen_one(2000, 2000, 10);
    gen_one(10000, 10000, 15);
    gen_one(30000, 30000, 15);
    return 0;
}
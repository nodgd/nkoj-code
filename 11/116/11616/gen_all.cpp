#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11616);
int pid;
char fn[1000];

const int MAX_N = 22 + 5;

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int W = 5e7;
    static int w[MAX_N], c[MAX_N];
    for (int i = 1; i <= N; i ++) {
        int k = Rand() % 3 + 2;
        w[i] = Rand() % (W / k) + 1;
        c[i] = Rand() % W + 1;
        if (pid == 8 || pid == 10) {
            w[i] = (pid == 10 ? W / 2 : W / 3) - Rand() % (W / 100);
            c[i] = c[1] - (Rand() % 10 == 0);
        }
    }

    fprintf(f, "%d %d\n", N, W);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d %d\n", w[i], c[i]);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(2);
    gen_one(10);
    gen_one(16);
    gen_one(18);
    gen_one(19);

    gen_one(20);
    gen_one(21);
    gen_one(21);
    gen_one(22);
    gen_one(22);
}
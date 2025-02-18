#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12021);
int pid;
char fn[1000];

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int K = 0;
    if (pid == 1) {
        K = 1;
    } else if (pid == 2) {
        K = 50;
    } else {
        if (N > 1000 && pid != 10) {
            N -= Rand() % (N / 20);
        }
        for (int i = 1; i <= 8; i ++) {
            int k = Rand() % 50 + 1;
            K = max(K, k);
        }
    }
    fprintf(f, "%d %d\n", N, K);
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1);
    gen_one(1);
    gen_one(10);
    gen_one(100);
    gen_one(1000);

    gen_one(3e4);
    gen_one(6e4);
    gen_one(1.3e5);
    gen_one(1.3e5);
    gen_one(1.3e5);
}
#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1022b);
int pid;
char fn[1000];

void gen_one(int T, int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int P = 1000000;
    fprintf(f, "%d\n", T);
    for (int i = 1; i <= T; i ++) {
        int n, p, q;
        do {
            n = Rand() % N + 1;
        } while (n < 3);
        if (i <= 3) n = N;
        else if (i == T) n = 3;
        do {
            p = Rand() % P + 1;
            q = Rand() % P + 1;
        } while (p >= q);
        fprintf(f, "%d %d %d\n", n, p, q);
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10, 7);
    gen_one(10, 18);
    gen_one(222, 222);
    gen_one(1e6, 1e6);
    return 0;
}
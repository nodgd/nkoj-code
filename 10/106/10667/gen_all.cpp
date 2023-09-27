#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x106c);
int pid;
char fn[1000];

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static set<int> sn;
    int n = 0;
    do {
        n = N - Rand() % min(N / 10, 1000000);
        if (N <= 100) n = N - Rand() % (N * 2 / 3);
    } while (sn.count(n));
    sn.insert(n);
    printf("pid=%d, n=%d\n", pid, n);

    fprintf(f, "%d\n", n);
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    const double n[] = {
        100, 100, 100, 100,
        2000, 2000, 2000, 2000, 2000,
        1e5, 1e5, 1e5, 1e5, 1e5, 1e5, 1e5,
        1e6, 1e6,
        1e7, 1e7, 1e7,
        1e8, 1e8,
        1e9, 1e9,
    };

    for (int i = 0; i < 25; i ++) {
        gen_one((int)n[i]);
    }
    return 0;
}
#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11099);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static int a[MAX_N];
    for (int i = 1; i <= N * 2; i ++) {
        a[i] = i;
    }
    shuffle(a + 1, a + 1 + N + N, Rand);
    shuffle(a + 1, a + 1 + N + N, Rand);

    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N * 2; i ++) {
        fprintf(f, "%d%c", a[i], i & 1 ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}


int main() {
    gen_one(20);
    gen_one(500);
    gen_one(5000);
    gen_one(1e5);
    return 0;
}
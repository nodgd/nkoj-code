#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11739);
int pid;
char fn[1000];

const int MAX_A = 100000 + 5;

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int A = 1e5;
    static int g[MAX_A];
    if (!g[1]) {
        for (int i = 1; i <= A; i ++) {
            for (int j = i; j <= A; j += i) {
                g[j] ++;
            }
        }
    }

    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int x = 0, t = 0;
        for (int j = 1; j <= 5; j ++) {
            int y = Rand() % A + 1;
            if (t < g[y]) x = y, t = g[y];
        }
        fprintf(f, "%d%c", x, i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1);
    gen_one(10);
    gen_one(1000);
    gen_one(100000);
    gen_one(500000);
}
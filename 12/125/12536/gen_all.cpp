#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(12536);
int pid;
char fn[1000];

const int MAX_N = 4000 + 5;

void gen_one(int N, int M) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");
    fprintf(fin, "%d %d\n", N, M);
    static int a[MAX_N];
    set<int> sa;
    for (int i = 1; i <= N; i ++) {
        int a;
        do {
            a = Rand() % (INT_MAX - 1) + 1;
        } while (sa.count(a));
        sa.insert(a);
        fprintf(fin, "%d%c", a, i < N ? ' ' : '\n');
    }
    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}


int main() {
    gen_one(1, 1);
    gen_one(100, 1);
    gen_one(100, 10);
    gen_one(100, 50);
    gen_one(100, 90);
    gen_one(100, 100);
    gen_one(4000, 1);
    gen_one(4000, 10);
    gen_one(4000, 100);
    gen_one(4000, 2000);
    gen_one(4000, 3900);
    gen_one(4000, 3990);
    gen_one(4000, 4000);
    return 0;
}
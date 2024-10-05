#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11593);
int pid;
char fn[1000];

void gen_one(int N, int M, int K) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    fprintf(f, "%d %d %d\n", N, M, K);

    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10, 4, 5);
    gen_one(10, 4, 50);
    gen_one(100, 20, 40);
    gen_one(100, 20, 1e9);
    gen_one(1000, 1000, 1000);
    gen_one(1000, 1000, 1e9);
    gen_one(1e5, 1000, 1000);
    gen_one(1e5, 1000, 1e9);
    gen_one(1e6, 2000, 2333);
    gen_one(1e6, 2000, 1e9);
    return 0;
}
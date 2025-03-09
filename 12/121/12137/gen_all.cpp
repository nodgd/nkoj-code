#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12136);
int pid;
char fn[1000];

void gen_one(int H, int W, int C) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    if (pid > 4) (pid % 2 ? H : W) -= Rand() % 10;
    if (pid > 2) C -= Rand() % (C / 10);
    fprintf(f, "%d %d %d\n", H, W, C);
    fclose(f);
    
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(400, 400, 1e9);
    gen_one(400, 400, 1);
    gen_one(1, 400, 1e9);
    gen_one(400, 1, 1e9);
    gen_one(400, 400, 1e9);
    gen_one(400, 400, 1e9);
}
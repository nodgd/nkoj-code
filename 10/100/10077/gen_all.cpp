#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x100c);
int pid;
char fn[100];

const int MAX_N = 16 + 5;

int N;
int a[MAX_N], b[MAX_N];

void gen(int N_, int A = 0) { 
    if (!A) A = 5e7;
    int B = 6 - Rand() % 5;
    N = N_;

    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % A + 1;
        for (b[i] = 1; Rand() % B == 0; b[i] ++);
        fprintf(f, "%d %d\n", a[i], b[i]);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}


int main() {
    gen(4, 20);
    gen(4, 20);
    gen(8);
    gen(8);
    gen(8);

    gen(10);
    gen(10);
    gen(10);
    gen(12);
    gen(12);

    gen(12);
    gen(12);
    gen(14);
    gen(14);
    gen(16);

    gen(16);
    gen(16);
    gen(16);
    gen(16);
    gen(16);
    
    return 0;
}
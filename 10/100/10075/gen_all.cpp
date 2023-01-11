#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x100a);
int pid;
char fn[1000];

const int MAX_N = 300000 + 5;

int N, w[MAX_N];
char s[MAX_N];

void gen(int N_, int W = 0) {
    if (!W) W = 1e9;
    N = N_;
    for (int i = 1; i <= N; i ++) {
        s[i] = Rand() & 1 ? 'W' : 'B';
        w[i] = Rand() % W + 1;
    }
    
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    s[N + 1] = 0;
    fprintf(f, "%s\n", s + 1);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", w[i], i < N ? ' ' : '\n');
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen(8);
    gen(8);
    gen(20);
    gen(20);
    gen(20);

    gen(100);
    gen(100);
    gen(100);
    gen(100);
    gen(1000);

    gen(1000);
    gen(1000);
    gen(300000, 1);
    gen(300000, 1);
    gen(300000, 1);

    gen(300000);
    gen(300000);
    gen(300000);
    gen(300000);
    gen(300000);
    return 0;
}
